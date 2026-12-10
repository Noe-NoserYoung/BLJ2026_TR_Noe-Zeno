#include "animation.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>
#include <windows.h>

#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

#define PI 3.14159265358979323846f
#define TARGET_FPS 60
#define MAX_NODES 24
#define MAX_PACKETS 18

typedef struct {
    unsigned char r, g, b;
} Color;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float lat, lon;
    bool active;
    float pulse;
} NetNode;

typedef struct {
    int src_idx;
    int dst_idx;
    float progress;
    float speed;
    Color col;
} DataPacket;

// Internal state (static so it doesn't collide with other files)
static int term_w = 120;
static int term_h = 40;
static int pix_w = 120;
static int pix_h = 80;

static Color* pixel_buf = NULL;
static float* z_buf = NULL;
static char* out_buf = NULL;
static size_t out_buf_cap = 0;

static NetNode nodes[MAX_NODES];
static DataPacket packets[MAX_PACKETS];

// --- Terminal & Timing Setup ---

static void init_terminal(void) {
    SetConsoleOutputCP(CP_UTF8);

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);

    printf("\x1b[?1049h\x1b[?25l");
    fflush(stdout);
}

static void cleanup_terminal(void) {
    printf("\x1b[0m\x1b[?25h\x1b[?1049l");
    fflush(stdout);
}

static void update_dimensions(void) {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    int w = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    int h = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;

    if (w < 40) w = 40;
    if (h < 20) h = 20;

    if (w != term_w || h != term_h || pixel_buf == NULL) {
        term_w = w;
        term_h = h;
        pix_w = term_w;
        pix_h = term_h * 2;

        free(pixel_buf);
        free(z_buf);
        pixel_buf = (Color*)malloc(sizeof(Color) * pix_w * pix_h);
        z_buf = (float*)malloc(sizeof(float) * pix_w * pix_h);

        size_t req_cap = (size_t)term_w * (size_t)term_h * 48 + 4096;
        if (req_cap > out_buf_cap) {
            free(out_buf);
            out_buf = (char*)malloc(req_cap);
            out_buf_cap = req_cap;
        }
    }
}

// --- Math & Graphics Helpers ---

static inline Color lerp_color(Color a, Color b, float t) {
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    Color c;
    c.r = (unsigned char)(a.r + (b.r - a.r) * t);
    c.g = (unsigned char)(a.g + (b.g - a.g) * t);
    c.b = (unsigned char)(a.b + (b.b - a.b) * t);
    return c;
}

static inline Color add_color(Color a, Color b) {
    int r = a.r + b.r;
    int g = a.g + b.g;
    int bl = a.b + b.b;
    Color c = {
        (unsigned char)(r > 255 ? 255 : r),
        (unsigned char)(g > 255 ? 255 : g),
        (unsigned char)(bl > 255 ? 255 : bl)
    };
    return c;
}

static inline Vec3 spherical_to_cartesian(float lat, float lon, float radius) {
    Vec3 v;
    float clat = cosf(lat);
    v.x = radius * clat * cosf(lon);
    v.y = radius * sinf(lat);
    v.z = radius * clat * sinf(lon);
    return v;
}

static inline Vec3 rotate_xyz(Vec3 v, float ax, float ay, float az) {
    float cy = cosf(ay), sy = sinf(ay);
    float x1 = v.x * cy - v.z * sy;
    float z1 = v.x * sy + v.z * cy;

    float cx = cosf(ax), sx = sinf(ax);
    float y2 = v.y * cx - z1 * sx;
    float z2 = v.y * sx + z1 * cx;

    float cz = cosf(az), sz = sinf(az);
    Vec3 out;
    out.x = x1 * cz - y2 * sz;
    out.y = x1 * sz + y2 * cz;
    out.z = z2;
    return out;
}

static void put_pixel_z(int x, int y, float z, Color col, bool additive) {
    if (x < 0 || x >= pix_w || y < 0 || y >= pix_h) return;
    int idx = y * pix_w + x;
    if (z >= z_buf[idx] - 0.05f) {
        if (additive) {
            pixel_buf[idx] = add_color(pixel_buf[idx], col);
        } else {
            pixel_buf[idx] = col;
            if (z > z_buf[idx]) z_buf[idx] = z;
        }
    }
}

static void draw_glow_point(float fx, float fy, float z, Color col, float radius) {
    int x0 = (int)(fx - radius - 1.0f);
    int x1 = (int)(fx + radius + 1.0f);
    int y0 = (int)(fy - radius - 1.0f);
    int y1 = (int)(fy + radius + 1.0f);

    for (int y = y0; y <= y1; y++) {
        for (int x = x0; x <= x1; x++) {
            float dx = (float)x - fx;
            float dy = (float)y - fy;
            float dist = sqrtf(dx * dx + dy * dy);
            if (dist <= radius) {
                float intensity = powf(1.0f - (dist / radius), 1.8f);
                Color c = {
                    (unsigned char)(col.r * intensity),
                    (unsigned char)(col.g * intensity),
                    (unsigned char)(col.b * intensity)
                };
                put_pixel_z(x, y, z, c, true);
            }
        }
    }
}

// --- OpSec Simulation Init ---

static void init_simulation(void) {
    srand(1337);
    for (int i = 0; i < MAX_NODES; i++) {
        nodes[i].lat = ((float)rand() / RAND_MAX - 0.5f) * PI * 0.85f;
        nodes[i].lon = ((float)rand() / RAND_MAX) * 2.0f * PI;
        nodes[i].active = (i % 3 == 0);
        nodes[i].pulse = (float)rand() / RAND_MAX * 2.0f * PI;
    }

    Color palette[4] = {
        {0, 255, 170},   // Cyber Mint
        {0, 190, 255},   // Electric Cyan
        {255, 45, 95},   // Alert Crimson
        {190, 75, 255}   // Tor Violet
    };

    for (int i = 0; i < MAX_PACKETS; i++) {
        packets[i].src_idx = rand() % MAX_NODES;
        packets[i].dst_idx = (packets[i].src_idx + 1 + rand() % (MAX_NODES - 1)) % MAX_NODES;
        packets[i].progress = (float)rand() / RAND_MAX;
        packets[i].speed = 0.35f + ((float)rand() / RAND_MAX) * 0.55f;
        packets[i].col = palette[i % 4];
    }
}

// --- Frame Rendering ---

static void render_frame(float t, float fps) {
    for (int y = 0; y < pix_h; y++) {
        for (int x = 0; x < pix_w; x++) {
            int idx = y * pix_w + x;
            z_buf[idx] = -1000.0f;

            Color bg = {4, 7, 13};
            if (x % 4 == 0) {
                float stream_speed = 18.0f + (float)((x * 7) % 19);
                float head = fmodf(t * stream_speed + (float)((x * 13) % 97), (float)pix_h + 25.0f);
                float dist = head - (float)y;
                if (dist >= 0.0f && dist < 22.0f) {
                    float fade = (1.0f - dist / 22.0f);
                    fade *= fade;
                    bg.r += (unsigned char)(4 * fade);
                    bg.g += (unsigned char)(38 * fade);
                    bg.b += (unsigned char)(32 * fade);
                }
            }

            if (y % 2 == 1) {
                bg.r = (unsigned char)(bg.r * 0.85f);
                bg.g = (unsigned char)(bg.g * 0.85f);
                bg.b = (unsigned char)(bg.b * 0.85f);
            }
            pixel_buf[idx] = bg;
        }
    }

    float cx = pix_w * 0.5f;
    float cy = pix_h * 0.5f;
    float min_dim = (float)(pix_w < pix_h ? pix_w : pix_h);
    float globe_r = min_dim * 0.37f;

    float rot_y = t * 0.45f;
    float rot_x = 0.28f + sinf(t * 0.3f) * 0.12f;
    float rot_z = -0.15f;
    float sweep_lon = fmodf(t * 1.8f, 2.0f * PI);

    int lat_lines = 10;
    int lon_lines = 18;
    int segs = 90;

    for (int i = 1; i < lat_lines; i++) {
        float lat = -PI * 0.5f + (PI * i) / lat_lines;
        for (int s = 0; s < segs; s++) {
            float lon = (2.0f * PI * s) / segs;
            Vec3 p = spherical_to_cartesian(lat, lon, globe_r);
            p = rotate_xyz(p, rot_x, rot_y, rot_z);

            float depth = (p.z / globe_r + 1.0f) * 0.5f;
            if (depth > 0.15f) {
                Color col = lerp_color((Color){8, 35, 55}, (Color){0, 210, 175}, powf(depth, 1.4f));
                put_pixel_z((int)(cx + p.x), (int)(cy + p.y), p.z, col, false);
            }
        }
    }

    for (int i = 0; i < lon_lines; i++) {
        float lon = (2.0f * PI * i) / lon_lines;
        float diff = fabsf(atan2f(sinf(lon - sweep_lon), cosf(lon - sweep_lon)));
        float sweep_boost = (diff < 0.35f) ? (1.0f - diff / 0.35f) : 0.0f;

        for (int s = 0; s < segs; s++) {
            float lat = -PI * 0.5f + (PI * s) / segs;
            Vec3 p = spherical_to_cartesian(lat, lon, globe_r);
            p = rotate_xyz(p, rot_x, rot_y, rot_z);

            float depth = (p.z / globe_r + 1.0f) * 0.5f;
            if (depth > 0.15f) {
                Color base = lerp_color((Color){8, 35, 55}, (Color){0, 180, 230}, powf(depth, 1.4f));
                if (sweep_boost > 0.0f && depth > 0.45f) {
                    base = lerp_color(base, (Color){120, 255, 220}, sweep_boost * 0.8f);
                }
                put_pixel_z((int)(cx + p.x), (int)(cy + p.y), p.z, base, false);
            }
        }
    }

    int ring_segs = 140;
    for (int s = 0; s < ring_segs; s++) {
        float a = (2.0f * PI * s) / ring_segs;
        Vec3 r1 = {cosf(a) * globe_r * 1.28f, sinf(a) * globe_r * 0.25f, sinf(a) * globe_r * 1.28f};
        r1 = rotate_xyz(r1, 0.35f, t * 0.7f, 0.25f);
        float d1 = (r1.z / (globe_r * 1.3f) + 1.0f) * 0.5f;
        Color c1 = lerp_color((Color){10, 30, 60}, (Color){0, 220, 255}, d1);
        if (s % 2 == 0) put_pixel_z((int)(cx + r1.x), (int)(cy + r1.y), r1.z, c1, false);

        Vec3 r2 = {cosf(a) * globe_r * 1.40f, 0.0f, sinf(a) * globe_r * 1.40f};
        r2 = rotate_xyz(r2, -0.55f, -t * 0.5f, -0.35f);
        float d2 = (r2.z / (globe_r * 1.4f) + 1.0f) * 0.5f;
        Color c2 = lerp_color((Color){45, 10, 25}, (Color){255, 45, 95}, d2);
        if (s % 4 == 0) put_pixel_z((int)(cx + r2.x), (int)(cy + r2.y), r2.z, c2, false);
    }

    for (int i = 0; i < MAX_NODES; i++) {
        Vec3 p = spherical_to_cartesian(nodes[i].lat, nodes[i].lon, globe_r * 1.01f);
        p = rotate_xyz(p, rot_x, rot_y, rot_z);

        if (p.z > -globe_r * 0.1f) {
            float pulse = 0.65f + 0.35f * sinf(t * 5.0f + nodes[i].pulse);
            Color ncol = nodes[i].active ? (Color){255, 60, 100} : (Color){0, 255, 180};
            draw_glow_point(cx + p.x, cy + p.y, p.z + 2.0f, ncol, 2.3f * pulse);
        }
    }

    for (int i = 0; i < MAX_PACKETS; i++) {
        packets[i].progress += packets[i].speed * (1.0f / TARGET_FPS);
        if (packets[i].progress >= 1.0f) {
            packets[i].progress = 0.0f;
            packets[i].src_idx = packets[i].dst_idx;
            packets[i].dst_idx = (packets[i].src_idx + 1 + rand() % (MAX_NODES - 1)) % MAX_NODES;
        }

        NetNode n1 = nodes[packets[i].src_idx];
        NetNode n2 = nodes[packets[i].dst_idx];

        int arc_steps = 28;
        for (int s = 0; s <= arc_steps; s++) {
            float f = (float)s / arc_steps;
            float lat = n1.lat + (n2.lat - n1.lat) * f;
            float lon = n1.lon + (n2.lon - n1.lon) * f;
            float alt = globe_r * (1.01f + 0.24f * sinf(f * PI));

            Vec3 p = spherical_to_cartesian(lat, lon, alt);
            p = rotate_xyz(p, rot_x, rot_y, rot_z);

            if (p.z > -globe_r * 0.15f) {
                float dist_to_head = fabsf(f - packets[i].progress);
                if (dist_to_head < 0.04f) {
                    draw_glow_point(cx + p.x, cy + p.y, p.z + 3.0f, (Color){255, 255, 255}, 2.4f);
                    draw_glow_point(cx + p.x, cy + p.y, p.z + 2.5f, packets[i].col, 3.6f);
                } else if (f < packets[i].progress && (packets[i].progress - f) < 0.35f) {
                    float trail = 1.0f - (packets[i].progress - f) / 0.35f;
                    Color tc = {
                        (unsigned char)(packets[i].col.r * trail * 0.75f),
                        (unsigned char)(packets[i].col.g * trail * 0.75f),
                        (unsigned char)(packets[i].col.b * trail * 0.75f)
                    };
                    put_pixel_z((int)(cx + p.x), (int)(cy + p.y), p.z + 1.0f, tc, true);
                }
            }
        }
    }

    Color hud_col = {0, 220, 170};
    int margin_x = 3;
    int margin_y = 4;
    int bracket_len = 8;
    for (int i = 0; i < bracket_len; i++) {
        put_pixel_z(margin_x + i, margin_y, 999.0f, hud_col, false);
        put_pixel_z(margin_x, margin_y + i, 999.0f, hud_col, false);
        put_pixel_z(pix_w - 1 - margin_x - i, margin_y, 999.0f, hud_col, false);
        put_pixel_z(pix_w - 1 - margin_x, margin_y + i, 999.0f, hud_col, false);
        put_pixel_z(margin_x + i, pix_h - 1 - margin_y, 999.0f, hud_col, false);
        put_pixel_z(margin_x, pix_h - 1 - margin_y - i, 999.0f, hud_col, false);
        put_pixel_z(pix_w - 1 - margin_x - i, pix_h - 1 - margin_y, 999.0f, hud_col, false);
        put_pixel_z(pix_w - 1 - margin_x, pix_h - 1 - margin_y - i, 999.0f, hud_col, false);
    }

    char* ptr = out_buf;
    memcpy(ptr, "\x1b[H", 3);
    ptr += 3;

    int prev_fr = -1, prev_fg = -1, prev_fb = -1;
    int prev_br = -1, prev_bg = -1, prev_bb = -1;

    for (int ty = 0; ty < term_h; ty++) {
        int top_row = (ty * 2) * pix_w;
        int bot_row = (ty * 2 + 1) * pix_w;

        for (int tx = 0; tx < term_w; tx++) {
            Color top = pixel_buf[top_row + tx];
            Color bot = pixel_buf[bot_row + tx];

            if (top.r != prev_fr || top.g != prev_fg || top.b != prev_fb) {
                ptr += sprintf(ptr, "\x1b[38;2;%d;%d;%dm", top.r, top.g, top.b);
                prev_fr = top.r; prev_fg = top.g; prev_fb = top.b;
            }
            if (bot.r != prev_br || bot.g != prev_bg || bot.b != prev_bb) {
                ptr += sprintf(ptr, "\x1b[48;2;%d;%d;%dm", bot.r, bot.g, bot.b);
                prev_br = bot.r; prev_bg = bot.g; prev_bb = bot.b;
            }
            *ptr++ = '\xE2';
            *ptr++ = '\x96';
            *ptr++ = '\x80';
        }
    }

    const char* hex_samples[] = {
        "0x7F8A..E19C [TOR-CIRCUIT: OK]",
        "0x3B10..994A [AES-256-GCM: LOCKED]",
        "0x9C44..102F [NOISE-IK: VERIFIED]",
        "0x1A08..77D2 [MAC-SPOOF: ACTIVE]"
    };
    const char* active_hex = hex_samples[((int)(t * 1.5f)) % 4];

    ptr += sprintf(ptr, "\x1b[2;5H\x1b[48;2;4;7;13m\x1b[38;2;0;255;180m[ OPSEC // GLOBAL THREAT & RELAY TELEMETRY ]");
    ptr += sprintf(ptr, "\x1b[3;5H\x1b[38;2;120;160;180mSTREAM: %s", active_hex);
    ptr += sprintf(ptr, "\x1b[%d;5H\x1b[38;2;0;220;255mRES: %dx%d PX (HALF-BLOCK) | %.1f FPS | PRESS [ESC] TO EXIT",
                   term_h - 1, pix_w, pix_h, fps);
    ptr += sprintf(ptr, "\x1b[%d;%dH\x1b[38;2;255;55;95mDEFCON 2 // ENCRYPTED",
                   2, term_w - 24 > 5 ? term_w - 24 : 5);

    fwrite(out_buf, 1, (size_t)(ptr - out_buf), stdout);
    fflush(stdout);
}

// --- Entry Point called from your main() ---

void animation(void) {
    init_terminal();
    init_simulation();

    LARGE_INTEGER freq, t_start, t_now, t_prev;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&t_start);
    t_prev = t_start;

    const double target_frame_time = 1.0 / TARGET_FPS;
    float smoothed_fps = 60.0f;

    while (true) {
        if ((GetAsyncKeyState(VK_ESCAPE) & 0x8000) || (GetAsyncKeyState('Q') & 0x8000)) {
            break;
        }

        QueryPerformanceCounter(&t_now);
        double elapsed = (double)(t_now.QuadPart - t_start.QuadPart) / freq.QuadPart;
        double dt = (double)(t_now.QuadPart - t_prev.QuadPart) / freq.QuadPart;

        if (dt >= target_frame_time) {
            float inst_fps = (dt > 0.0) ? (float)(1.0 / dt) : 60.0f;
            if (inst_fps > 60.0f) inst_fps = 60.0f;
            smoothed_fps = smoothed_fps * 0.9f + inst_fps * 0.1f;
            t_prev = t_now;

            update_dimensions();
            render_frame((float)elapsed, smoothed_fps);
        } else {
            double remaining_ms = (target_frame_time - dt) * 1000.0;
            if (remaining_ms > 2.0) {
                Sleep((DWORD)(remaining_ms - 1.5));
            }
        }
    }

    free(pixel_buf);
    free(z_buf);
    free(out_buf);
    pixel_buf = NULL;
    z_buf = NULL;
    out_buf = NULL;
    out_buf_cap = 0;

    cleanup_terminal();
}