#include <stdio.h>
#include <windows.h>
#include <conio.h>

// Custom header files for Rock-Paper-Scissors, standard math, and special math operations
#include "rps.h"
#include "nopt.h"
#include "sopt.h"

// Standard ANSI escape codes for text formatting and basic bright colors
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define CYAN    "\033[96m"
#define YELLOW  "\033[93m"
#define RED     "\033[91m"
#define GREEN   "\033[92m"
#define BLUE    "\033[94m"
#define MAGENTA "\033[95m"
#define WHITE   "\033[97m"

// 256-color ANSI codes (38;5;N = foreground color, 48;5;N = background color)
#define SILVER  "\033[38;5;250m"                 // Calculator casing
#define STEEL   "\033[38;5;244m"                 // Screen bezel
#define KEY     "\033[38;5;240m"                 // Button borders
#define ORANGE  "\033[38;5;208m"                 // Arithmetic operators
#define TIRED   "\033[38;5;160m"                 // Texas Instruments logo
#define LCD     "\033[38;5;46m\033[48;5;22m"     // Active LCD screen (bright green on dark green)
#define LCDDIM  "\033[38;5;34m\033[48;5;22m"     // Dimmed LCD divider lines

// Color gradient for "Enter to" ASCII banner (Fire: red -> yellow)
#define F1 "\033[38;5;196m"
#define F2 "\033[38;5;202m"
#define F3 "\033[38;5;208m"
#define F4 "\033[38;5;214m"
#define F5 "\033[38;5;220m"
#define F6 "\033[38;5;226m"
#define F7 "\033[38;5;227m"
#define F8 "\033[38;5;229m"

// Color gradient for "continue" ASCII banner (Neon: cyan -> blue -> pink)
#define N1 "\033[38;5;51m"
#define N2 "\033[38;5;45m"
#define N3 "\033[38;5;39m"
#define N4 "\033[38;5;33m"
#define N5 "\033[38;5;63m"
#define N6 "\033[38;5;93m"
#define N7 "\033[38;5;129m"
#define N8 "\033[38;5;201m"

// Reusable macros for the top and bottom borders of a 5-button calculator row
#define KEYTOP SILVER "|  " KEY ".-----, .-----, .-----, .-----, .-----," SILVER "  |\n"
#define KEYBOT SILVER "|  " KEY "`-----' `-----' `-----' `-----' `-----'" SILVER "  |\n"

// Enables ANSI escape sequence processing in the Windows console
void enableColors() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);          //Handle = Art zugriffsschlüssel --- holt sich zugriff auf die standartausgabe (konsole)
    DWORD dwMode = 0;                                       //DWARD = win datentyp = unsigned long
    GetConsoleMode(hOut, &dwMode);                          //Liest die aktuell aktiven Einstellungen
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;           //bitweise ODER-Zuweisung
    SetConsoleMode(hOut, dwMode);
}

// Resizes the terminal window using ANSI escape sequences (rows x columns)
void setConsoleSize(int cols, int rows) {
    printf("\x1b[8;%d;%dt", rows, cols);
    fflush(stdout);                                         //leert den Ausgabe-Zwischenspeicher sofort
}

int main(void) {
    // Initialize terminal settings: enable ANSI colors, set UTF-8 encoding, and resize window
    enableColors();
    SetConsoleOutputCP(CP_UTF8);
    setConsoleSize(150, 50);

    // Render the splash screen: ASCII TI-86 calculator on the left, "Enter to continue" banner on the right
    printf( SILVER " .------------------------------------------,\n"
            SILVER "| " STEEL ".---------------------------------------," SILVER " |\n"
            SILVER "| " STEEL "| " TIRED BOLD "_~_" RESET STEEL "                                   |" SILVER " |\n"
            SILVER "| " STEEL "| " TIRED BOLD " \\/" RESET "  " WHITE BOLD "Texas Instruments" RESET "     " ORANGE BOLD "T I - 8 6" RESET "  " STEEL "|" SILVER " |" F1 BOLD "      /$$$$$$$$             /$$                                 /$$" RESET "\n"
            SILVER "| " STEEL "| " WHITE ".-----------------------------------," STEEL " |" SILVER " |" F2 BOLD "     | $$_____/            | $$                                | $$" RESET "\n"
            SILVER "| " STEEL "| " WHITE "|" LCD "                                   " RESET WHITE "|" STEEL " |" SILVER " |" F3 BOLD "     | $$       /$$$$$$$  /$$$$$$    /$$$$$$   /$$$$$$        /$$$$$$    /$$$$$$" RESET "\n"
            SILVER "| " STEEL "| " WHITE "|" LCDDIM "=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=" RESET WHITE "|" STEEL " |" SILVER " |" F4 BOLD "     | $$$$$   | $$__  $$|_  $$_/   /$$__  $$ /$$__  $$      |_  $$_/   /$$__  $$" RESET "\n"
            SILVER "| " STEEL "| " WHITE "|" LCD BOLD "Willkommen zu SuperCalc ProMax     " RESET WHITE "|" STEEL " |" SILVER " |" F5 BOLD "     | $$__/   | $$  \\ $$  | $$    | $$$$$$$$| $$  \\__/        | $$    | $$  \\ $$" RESET "\n"
            SILVER "| " STEEL "| " WHITE "|" LCD "(Calc is short for Calculator)     " RESET WHITE "|" STEEL " |" SILVER " |" F6 BOLD "     | $$      | $$  | $$  | $$ /$$| $$_____/| $$              | $$ /$$| $$  | $$" RESET "\n"
            SILVER "| " STEEL "| " WHITE "|" LCDDIM "=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=" RESET WHITE "|" STEEL " |" SILVER " |" F7 BOLD "     | $$$$$$$$| $$  | $$  |  $$$$/|  $$$$$$$| $$              |  $$$$/|  $$$$$$/" RESET "\n"
            SILVER "| " STEEL "| " WHITE "|" LCD "                                   " RESET WHITE "|" STEEL " |" SILVER " |" F8 BOLD "     |________/|__/  |__/   \\___/   \\_______/|__/               \\___/   \\______/ " RESET "\n"
            SILVER "| " STEEL "| " WHITE "`-----------------------------------'" STEEL " |" SILVER " |\n"
            SILVER "| " STEEL "|                                       |" SILVER " |\n"
            SILVER "| " STEEL "`---------------------------------------'" SILVER " |\n"
            SILVER "|                                           |" N1 BOLD "                                      /$$     /$$" RESET "\n"
            SILVER "|                              " CYAN "_,-._" SILVER "        |" N2 BOLD "                                     | $$    |__/" RESET "\n"
            SILVER "|  " KEY ".-----, .-----, .-----,  " CYAN "/\\ \\_" WHITE BOLD "^" RESET CYAN "_/ /\\" SILVER "     |" N3 BOLD "       /$$$$$$$  /$$$$$$  /$$$$$$$  /$$$$$$   /$$ /$$$$$$$  /$$   /$$  /$$$$$$   " RESET "\n"
            SILVER "|  " KEY "|" RED BOLD " A C " RESET KEY "| |" CYAN " EXIT" KEY "| |" CYAN " MORE" KEY "| " CYAN "/ /   |   \\ \\" SILVER "    |" N4 BOLD "      /$$_____/ /$$__  $$| $$__  $$|_  $$_/  | $$| $$__  $$| $$  | $$ /$$__  $$  " RESET "\n"
            SILVER "|  " KEY "`-----' `-----' `-----' " CYAN "|" WHITE BOLD "<" RESET CYAN "|   " MAGENTA BOLD "O" RESET CYAN "   |" WHITE BOLD ">" RESET CYAN "|" SILVER "    |" N5 BOLD "     | $$      | $$  \\ $$| $$  \\ $$  | $$    | $$| $$  \\ $$| $$  | $$| $$$$$$$$  " RESET "\n"
            SILVER "|                          " CYAN "\\ \\  _|_  / /" SILVER "    |" N6 BOLD "     | $$      | $$  | $$| $$  | $$  | $$ /$$| $$| $$  | $$| $$  | $$| $$_____/  " RESET "\n"
            SILVER "|  " KEY ".-----, .-----, .-----,  " CYAN "\\/ / " WHITE BOLD "v" RESET CYAN " \\ \\/" SILVER "     |" N7 BOLD "     |  $$$$$$$|  $$$$$$/| $$  | $$  |  $$$$/| $$| $$  | $$|  $$$$$$/|  $$$$$$$  " RESET "\n"
            SILVER "|  " KEY "|" BLUE BOLD "ALPHA" RESET KEY "| |" WHITE "x-VAR" KEY "| |" RED BOLD " DEL " RESET KEY "|     " CYAN "-._,-" SILVER "        |" N8 BOLD "      \\_______/ \\______/ |__/  |__/   \\___/  |__/|__/  |__/ \\______/  \\_______/" RESET "\n"
            SILVER "|  " KEY "`-----' `-----' `-----'" SILVER "                  |\n"
            KEYTOP
            SILVER "|  " KEY "|" YELLOW " X2  " KEY "| |" WHITE BOLD "  7  " RESET KEY "| |" WHITE BOLD "  8  " RESET KEY "| |" WHITE BOLD "  9  " RESET KEY "| |" ORANGE BOLD "  x  " RESET KEY "|" SILVER "  |\n"
            KEYBOT
            KEYTOP
            SILVER "|  " KEY "|" YELLOW "  ,  " KEY "| |" WHITE BOLD "  4  " RESET KEY "| |" WHITE BOLD "  5  " RESET KEY "| |" WHITE BOLD "  6  " RESET KEY "| |" ORANGE BOLD "  -  " RESET KEY "|" SILVER "  |\n"
            KEYBOT
            KEYTOP
            SILVER "|  " KEY "|" YELLOW " STO>" KEY "| |" WHITE BOLD "  1  " RESET KEY "| |" WHITE BOLD "  2  " RESET KEY "| |" WHITE BOLD "  3  " RESET KEY "| |" ORANGE BOLD "  +  " RESET KEY "|" SILVER "  |\n"
            KEYBOT
            KEYTOP
            SILVER "|  " KEY "|" GREEN BOLD " ON  " RESET KEY "| |" WHITE BOLD "  0  " RESET KEY "| |" WHITE BOLD "  .  " RESET KEY "| |" WHITE BOLD " (-) " RESET KEY "| |" GREEN BOLD "ENTER" RESET KEY "|" SILVER "  |\n"
            KEYBOT
            SILVER "|  " KEY "-------" SILVER "                                  |\n"
            SILVER "`\\                                         /'\n"
            SILVER "  `-._                                 _.-'\n"
            SILVER "      `--.__                    ___.--'\n"
            SILVER "            ``----.._____,,----'" RESET "\n");

    // Wait for any key press before proceeding
    char enterkey = _getch();
    system("cls");

    // Display a 1.2-second loading animation
    printf("loading");
    for (int i = 0; i < 12; i++) {
        printf(".");
        Sleep(100);
    }

    system("cls");

    // Main menu: select between Calculator mode and Rock-Paper-Scissors
    char asw1;
    printf("\n\nWähle den Modus:\n"
           "[1] Mathematik\n"
           "[2] Schere-Stein-Papier\n"
           "Auswahl: ");
    scanf(" %c", &asw1);

    system("cls");

    // Branch 1: Mathematics mode
    if (asw1 == '1') {
        char asw2;
        printf(CYAN "\n\n%c) Mathematik\n\n" RESET, asw1);
        printf(RED"Wähle:\n"RESET);
        printf("[1] Standart Operationen\n");
        printf("[2] Spezial Operationen\n"
               "Auswahl: ");
        scanf(" %c", &asw2);

        system("cls");

        // Sub-branch 1.1: Standard operations (handled externally in nopt.h)
        if (asw2 == '1') {
            runNopt();
        }
        // Sub-branch 1.2: Special operations (power, square root, factorial)
        else if (asw2 == '2') {
            char asw3;
            printf("Spezial Operationen:\n");
            printf("[1] Potenz\n");
            printf("[2] Wurzel\n");
            printf("[3] Fakultät\n"
                   "Auswahl: ");
            scanf(" %c", &asw3);

            system("cls");

            // Power calculation: base^exponent
            if (asw3 == '1') {
                double basis;
                int exponent;
                printf("Basis eingeben: ");
                scanf("%lf", &basis);
                printf("Exponent eingeben: ");
                scanf("%d", &exponent);
                printf("Ergebnis: %.2lf\n", potenz(basis, exponent));
            }
            // Square root calculation (returns -1.0 on invalid/negative input)
            else if (asw3 == '2') {
                double x;
                printf("Zahl eingeben: ");
                scanf("%lf", &x);

                double ergebnis = wurzel(x);

                if (ergebnis != -1.0) {
                    printf("Ergebnis: %.2lf\n", ergebnis);
                }
            }
            // Factorial calculation
            else if (asw3 == '3') {
                double x;
                printf("Zahl eingeben: ");
                scanf("%lf", &x);
                fakultaet(x);
            }
            else {
                printf("Error: ungültige eingabe\n");
            }
        }
        else {
            printf("Error: ungültige eingabe\n");
        }
    }
    // Branch 2: Rock-Paper-Scissors game mode (handled externally in rps.h)
    else if (asw1 == '2') {
        printf("\n\n%c) Schere-Stein-Papier\n\n", asw1);
        schere_stein_papier();
    }
    else {
        printf("Error: ungültige eingabe\n");
    }

    // Pause before clearing screen and restarting the program recursively
    printf("\nDrücke eine beliebige Taste zum Beenden...\n");
    _getch();
    system("cls");
    main();
    return 0;
}