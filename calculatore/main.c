#include <stdio.h>
#include <windows.h>
#include <conio.h>

#include "rps.h"
#include "nopt.h"
#include "sopt.h"

#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define CYAN    "\033[96m"
#define YELLOW  "\033[93m"
#define RED     "\033[91m"
#define GREEN   "\033[92m"
#define BLUE    "\033[94m"
#define MAGENTA "\033[95m"
#define WHITE   "\033[97m"

// 256-Farben (38;5;N = Textfarbe, 48;5;N = Hintergrund)
#define SILVER  "\033[38;5;250m"                 // Gehäuse
#define STEEL   "\033[38;5;244m"                 // Display-Rahmen
#define KEY     "\033[38;5;240m"                 // Tasten-Umrandung
#define ORANGE  "\033[38;5;208m"                 // Rechen-Operatoren
#define TIRED   "\033[38;5;160m"                 // TI-Logo
#define LCD     "\033[38;5;46m\033[48;5;22m"     // LCD: hellgrün auf dunkelgrün
#define LCDDIM  "\033[38;5;34m\033[48;5;22m"

// Farbverlauf "Enter to" (Feuer: rot -> gelb)
#define F1 "\033[38;5;196m"
#define F2 "\033[38;5;202m"
#define F3 "\033[38;5;208m"
#define F4 "\033[38;5;214m"
#define F5 "\033[38;5;220m"
#define F6 "\033[38;5;226m"
#define F7 "\033[38;5;227m"
#define F8 "\033[38;5;229m"

// Farbverlauf "continue" (Neon: cyan -> blau -> pink)
#define N1 "\033[38;5;51m"
#define N2 "\033[38;5;45m"
#define N3 "\033[38;5;39m"
#define N4 "\033[38;5;33m"
#define N5 "\033[38;5;63m"
#define N6 "\033[38;5;93m"
#define N7 "\033[38;5;129m"
#define N8 "\033[38;5;201m"

// Tastenreihen oben/unten
#define KEYTOP SILVER "|  " KEY ".-----, .-----, .-----, .-----, .-----," SILVER "  |\n"
#define KEYBOT SILVER "|  " KEY "`-----' `-----' `-----' `-----' `-----'" SILVER "  |\n"

void enableColors() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
}

void setConsoleSize(int cols, int rows) {
    // 1. ANSI-Support für Windows-Konsole aktivieren (wichtig für ältere/klassische Konsolen)
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);

    // 2. Fenstergröße per ANSI-Sequenz setzen: ESC [ 8 ; Zeilen ; Spalten t
    printf("\x1b[8;%d;%dt", rows, cols);
    fflush(stdout);
}

int main(void) {
    enableColors();
    SetConsoleOutputCP(CP_UTF8);
    setConsoleSize(150, 50);


    // Taschenrechner-Gehäuse (silber), Display (grünes LCD), Tasten nach Funktion eingefärbt,
    // rechts "Enter to continue" mit Farbverlauf (Feuer -> Neon)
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


    char enterkey = _getch();
    system("cls");

    printf("loading");
    for (int i = 0; i < 12; i++) {
        printf(".");
        Sleep(100);
    }

    system("cls");

    char asw1;
    printf("\n\nWähle den Modus:\n"
           "[1] Mathematik\n"
           "[2] Schere-Stein-Papier\n"
           "Auswahl: ");
    scanf(" %c", &asw1);

    system("cls");

    if (asw1 == '1') {
        char asw2;
        printf(CYAN "\n\n%c) Mathematik\n\n" RESET, asw1);
        printf(RED"Wähle:\n"RESET);
        printf("[1] Standart Operationen\n");
        printf("[2] Spezial Operationen\n"
               "Auswahl: ");
        scanf(" %c", &asw2);

        system("cls");

        if (asw2 == '1') {
            runNopt();
        }
        else if (asw2 == '2') {
            char asw3;
            printf("Spezial Operationen:\n");
            printf("[1] Potenz\n");
            printf("[2] Wurzel\n");
            printf("[3] Fakultät\n"
                   "Auswahl: ");
            scanf(" %c", &asw3);

            system("cls");

            if (asw3 == '1') {
                double basis;
                int exponent;
                printf("Basis eingeben: ");
                scanf("%lf", &basis);
                printf("Exponent eingeben: ");
                scanf("%d", &exponent);
                printf("Ergebnis: %.2lf\n", potenz(basis, exponent));
            }


            else if (asw3 == '2') {
                double x;
                printf("Zahl eingeben: ");
                scanf("%lf", &x);

                double ergebnis = wurzel(x);

                if (ergebnis != -1.0) {
                    printf("Ergebnis: %.2lf\n", ergebnis);
                }
            }

            /*
             else if (asw3 == '2') {
            double x;
            printf("Zahl eingeben: ");
            scanf("%lf", &x);
            printf("Ergebnis: %.2lf\n", wurzel(x));
            }
            */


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
    else if (asw1 == '2') {
        printf("\n\n%c) Schere-Stein-Papier\n\n", asw1);
        schere_stein_papier();
    }
    else {
        printf("Error: ungültige eingabe\n");
    }

    printf("\nDrücke eine beliebige Taste zum Beenden...\n");
    _getch();
    system("cls");
    main();
    return 0;
}