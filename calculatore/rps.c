#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "rps.h"

int siege = 0;
int niederlagen = 0;
int unentschieden = 0;

// hier wird der Name zur Zahl ausgegeben
void zeige_wahl(int wahl) {
    if (wahl == 1) {
        printf("Schere");
    }
    if (wahl == 2) {
        printf("Stein");
    }
    if (wahl == 3) {
        printf("Papier");
    }
}

void schere_stein_papier(void) {
    int spieler;
    int computer;
    int eingabe_ok;
    char zeichen;

    // hier wird der Zufallsgenerator gestartet
    srand(time(NULL));

    while (1) {

        // hier wird der Bildschirm mit Menue und Punktestand angezeigt
        system("cls");
        printf("=== Schere, Stein, Papier ===\n");
        printf("Siege: %d, Niederlagen: %d, Unentschieden: %d\n\n",
               siege, niederlagen, unentschieden);
        printf("1 = Schere, 2 = Stein, 3 = Papier, 0 = Zurueck\n");
        printf("Deine Wahl: ");

        // hier wird die Eingabe des Spielers gelesen
        eingabe_ok = scanf("%d", &spieler);

        // hier wird geschaut, ob Buchstaben eingegeben wurden
        if (eingabe_ok != 1) {
            zeichen = getchar();
            while (zeichen != '\n') {       // Rest der Zeile verwerfen
                zeichen = getchar();
            }
            spieler = -1;
        }

        // hier wird geschaut, ob der Spieler zurueck will
        if (spieler == 0) {
            break;
        }

        // hier wird geschaut, ob die Zahl gueltig ist
        if (spieler < 1) {
            continue;
        }
        if (spieler > 3) {
            continue;
        }

        // hier waehlt der Computer zufaellig
        computer = rand() % 3 + 1;

        // hier werden die Wahlen angezeigt
        printf("\nDu: ");
        zeige_wahl(spieler);
        printf(" | Computer: ");
        zeige_wahl(computer);
        printf("\n");

        // hier wird geschaut, wer gewinnt
        if (spieler == computer) {
            printf("Unentschieden!\n");
            unentschieden++;
        }
        else if (spieler == 1 && computer == 3) {   // Schere schlaegt Papier
            printf("Du gewinnst!\n");
            siege++;
        }
        else if (spieler == 2 && computer == 1) {   // Stein schlaegt Schere
            printf("Du gewinnst!\n");
            siege++;
        }
        else if (spieler == 3 && computer == 2) {   // Papier schlaegt Stein
            printf("Du gewinnst!\n");
            siege++;
        }
        else {
            printf("Computer gewinnt!\n");
            niederlagen++;
        }

        // hier wird gewartet, damit man das Ergebnis lesen kann
        system("pause");
    }

    // hier wird der Bildschirm beim Verlassen geleert
    system("cls");
}