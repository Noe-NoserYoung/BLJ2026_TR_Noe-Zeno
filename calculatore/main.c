#include <stdio.h>
#include <windows.h>
#include <conio.h>

#include "animation.h"
#include "rps.h"
#include "nopt.h"
#include "sopt.h"

#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define CYAN    "\033[96m"
#define YELLOW  "\033[93m"
#define RED     "\033[91m"

void enableColors() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
}

int main(void) {
    enableColors();
    SetConsoleOutputCP(CP_UTF8);

    printf("\n"
               CYAN   " +-------------------------+\n"
                      " | +---------------------+ |\n"
                      " | |" RED BOLD "                0.00 " CYAN "| |    " BOLD "Willkommen zu SuperCalc Pro Max!" RESET "\n"
               CYAN   " | +---------------------+ |    "RESET "================================\n"CYAN
                      " |                         |\n"
                      " | " YELLOW "[ AC ] [ +/- ] [%%] [/]" CYAN "  |\n"
                      " |                         |    " RESET "Drücke Enter-Taste\n"
               CYAN   " |  " YELLOW "[ 7 ] [ 8 ] [ 9 ] [*] " CYAN " |    " RESET "um fortzufahren...\n"
               CYAN   " |                         |\n"
                      " | " YELLOW " [ 4 ] [ 5 ] [ 6 ] [-] " CYAN " |\n"
                      " |                         |\n"
                      " | " YELLOW " [ 1 ] [ 2 ] [ 3 ] [+] " CYAN " |\n"
                      " |                         |\n"
                      " | " YELLOW "[    0    ] [  .  ] [=]" CYAN " |\n"
                      " +-------------------------+" RESET "\n");
    getchar();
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
           "[3] Cool Animation\n"
           "Auswahl: ");
    scanf(" %c", &asw1);

    system("cls");

    if (asw1 == '1') {
        char asw2;
        printf("\n\n%c) Mathematik\n\n", asw1);
        printf("Wähle:\n");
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
                printf("Ergebnis: %.2lf\n", wurzel(x));
            }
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
    else if (asw1 == '3') {
        animation();
    }
    else {
        printf("Error: ungültige eingabe\n");
    }

    printf("\nDrücke eine beliebige Taste zum Beenden...");
    _getch();
    main();
    return 0;
}