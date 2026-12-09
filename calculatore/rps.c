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

void schere_stein_papier(void) {
    static int gestartet = 0;
    static int sieg = 0, niederlage = 0, unentschieden = 0;   // bleiben erhalten

    if (!gestartet) {
        srand((unsigned)time(NULL));   // Zufall nur einmal initialisieren
        gestartet = 1;
    }

    int spieler;

    printf("\n=== Schere, Stein, Papier ===\n");
    printf("Bisher gespielt: %d Spiele\n", sieg + niederlage + unentschieden);

    do {
        printf("\n1 = Schere, 2 = Stein, 3 = Papier, 0 = Zurueck\n");
        printf("Deine Wahl: ");
        scanf("%d", &spieler);

        if (spieler == 0) {
            break;
        }
        if (spieler < 1 || spieler > 3) {
            printf("Ungueltige Eingabe\n");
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