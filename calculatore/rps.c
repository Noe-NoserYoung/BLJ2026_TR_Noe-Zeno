#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "rps.h"

// 1 = Schere, 2 = Stein, 3 = Papier
static const char *name(int wahl) {
    if (wahl == 1) return "Schere";
    if (wahl == 2) return "Stein";
    return "Papier";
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
        gestartet = 1;
    }

    int spieler = -1;

    printf("\n=== Schere, Stein, Papier ===\n");
    printf("Bisher gespielt: %d Spiele\n", sieg + niederlage + unentschieden);

    do {
        printf("\n1 = Schere, 2 = Stein, 3 = Papier, 0 = Zurueck\n");
        printf("Deine Wahl: ");

        int ergebnis = lese_zahl(&spieler);
        if (ergebnis == -1) {
            break;                                  // keine Eingabe mehr
        }
        if (ergebnis == 0) {
            printf("Fehler: Bitte eine Zahl eingeben (keine Buchstaben)\n");
            continue;
        }

        if (spieler == 0) {
            break;
        }
        if (spieler < 1 || spieler > 3) {
            printf("Fehler: Nur 0, 1, 2 oder 3 ist erlaubt\n");
            continue;
        }

        int computer = rand() % 3 + 1;
        printf("Du: %s | Computer: %s\n", name(spieler), name(computer));

        if (spieler == computer) {
            printf("Unentschieden!\n");
            unentschieden++;
        }
        else if ((spieler == 1 && computer == 3) ||   // Schere schlaegt Papier
                 (spieler == 2 && computer == 1) ||   // Stein schlaegt Schere
                 (spieler == 3 && computer == 2)) {   // Papier schlaegt Stein
            printf("Du gewinnst!\n");
            sieg++;
        }
        else {
            printf("Computer gewinnt!\n");
            niederlage++;
        }

        printf("Spiele gespielt: %d (%d Siege, %d Niederlagen, %d Unentschieden)\n",
               sieg + niederlage + unentschieden, sieg, niederlage, unentschieden);

    } while (1);
}