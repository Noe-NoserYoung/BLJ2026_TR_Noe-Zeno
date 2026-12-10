#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "rps.h"

#ifdef _WIN32
#include <windows.h>
#endif

static int ansi_ok = 1;   // 1 = schnelles Leeren per Escape-Code moeglich

// 1 = Schere, 2 = Stein, 3 = Papier
static const char *name(int wahl) {
    if (wahl == 1) return "Schere";
    if (wahl == 2) return "Stein";
    return "Papier";
}

// einmalig: unter Windows Escape-Codes aktivieren
static void konsole_init(void) {
#ifdef _WIN32
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD modus = 0;
    if (h == INVALID_HANDLE_VALUE || !GetConsoleMode(h, &modus) ||
        !SetConsoleMode(h, modus | 0x0004)) {   // ENABLE_VIRTUAL_TERMINAL_PROCESSING
        ansi_ok = 0;                            // Fallback auf cls
    }
#endif
}

// Konsole sofort leeren, ohne neuen Prozess zu starten
static void konsole_leeren(void) {
    if (ansi_ok) {
        fputs("\033[H\033[2J\033[3J", stdout);
    } else {
        system("cls");
    }
}

// liest eine Zahl: 1 = ok, 0 = keine gueltige Zahl, -1 = Eingabe zu Ende
static int lese_zahl(int *wert) {
    char zeile[64];
    char *ende;

    if (fgets(zeile, sizeof(zeile), stdin) == NULL) {
        return -1;
    }

    long v = strtol(zeile, &ende, 10);
    int hat_zahl = (ende != zeile);

    while (*ende == ' ' || *ende == '\t') {
        ende++;
    }
    if (!hat_zahl || (*ende != '\n' && *ende != '\0')) {
        return 0;
    }

    *wert = (int)v;
    return 1;
}

void schere_stein_papier(void) {
    static int gestartet = 0;
    static int sieg = 0, niederlage = 0, unentschieden = 0;   // bleiben erhalten

    if (!gestartet) {
        srand((unsigned)time(NULL));   // Zufall nur einmal initialisieren
        konsole_init();
        gestartet = 1;
    }

    char meldung[160] = "";   // Ergebnis der letzten Runde bzw. Fehlermeldung
    int spieler = -1;

    do {
        konsole_leeren();

        printf("=== Schere, Stein, Papier ===\n");
        printf("Spiele: %d (%d Siege, %d Niederlagen, %d Unentschieden)\n",
               sieg + niederlage + unentschieden, sieg, niederlage, unentschieden);

        if (meldung[0] != '\0') {
            printf("\n%s\n", meldung);
        }

        printf("\n1 = Schere, 2 = Stein, 3 = Papier, 0 = Zurueck\n");
        printf("Deine Wahl: ");
        fflush(stdout);

        int ergebnis = lese_zahl(&spieler);
        if (ergebnis == -1) {
            break;                                  // keine Eingabe mehr
        }
        if (ergebnis == 0) {
            snprintf(meldung, sizeof(meldung),
                     "Fehler: Bitte eine Zahl eingeben (keine Buchstaben)");
            continue;
        }

        if (spieler == 0) {
            break;
        }
        if (spieler < 1 || spieler > 3) {
            snprintf(meldung, sizeof(meldung),
                     "Fehler: Nur 0, 1, 2 oder 3 ist erlaubt");
            continue;
        }

        int computer = rand() % 3 + 1;
        const char *text;

        if (spieler == computer) {
            text = "Unentschieden!";
            unentschieden++;
        }
        else if ((spieler == 1 && computer == 3) ||   // Schere schlaegt Papier
                 (spieler == 2 && computer == 1) ||   // Stein schlaegt Schere
                 (spieler == 3 && computer == 2)) {   // Papier schlaegt Stein
            text = "Du gewinnst!";
            sieg++;
        }
        else {
            text = "Computer gewinnt!";
            niederlage++;
        }

        snprintf(meldung, sizeof(meldung), "Du: %s | Computer: %s\n%s",
                 name(spieler), name(computer), text);

    } while (1);

    konsole_leeren();   // beim Verlassen aufraeumen
}