#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include "rps.h"

#define TASTE_ESC 27

// Gibt zu einer Zahl das passende Wort aus
void zeige_wahl(int wahl) {
    if (wahl == 1) {
        printf("Schere");
    }
    else if (wahl == 2) {
        printf("Stein");
    }
    else if ( wahl == 3) {
        printf("Papier");
    }
}

// Wartet auf einen einzelnen Tastendruck (ohne Enter).
// Rueckgabe: 1-3 = Wahl, 0 = ESC (zurueck), -1 = ungueltige Taste
int lese_wahl(void) {
    int taste = _getch();

    // Sondertasten (Pfeile, F-Tasten) senden zwei Zeichen: das zweite verwerfen
    if (taste == 0 || taste == 224) {   //sorgt dafür das tasten wie zb pfeiltasten und f1-24 ins del home end pgu pgd
        _getch(); //liest taste
        return -1;
    }

    if (taste == TASTE_ESC) {
        return 0;
    }
    if (taste >= '1' && taste <= '3') {
        return taste - '0';
    }
    return -1;
}

void schere_stein_papier(void) {
    int spieler;
    int computer;

    // Zufallsgenerator starten
    srand(time(NULL));33;

    // Startbildschirm anzeigen und erste Eingabe lesen
    system("cls");
    printf("=== Schere, Stein, Papier ===\n");
    printf("1 = Schere, 2 = Stein, 3 = Papier, ESC = Zurueck\n");
    printf("Deine Wahl: ");
    spieler = lese_wahl();

    // Wiederholen, bis der Spieler ESC drueckt
    while (spieler != 0) {

        // Alte Runde loeschen
        system("cls");
        printf("=== Schere, Stein, Papier ===\n");

        // Ungueltige Taste: Fehlermeldung, keine Runde
        if (spieler < 1 || spieler > 3) {
            printf("Fehler: Bitte 1, 2, 3 oder ESC druecken!\n");
        }
        else {
            // Computer waehlt zufaellig
            computer = rand() % 3 + 1;

            // Beide Wahlen als Wort anzeigen
            printf("Du: ");
            zeige_wahl(spieler);
            printf(" | Computer: ");
            zeige_wahl(computer);
            printf("\n");

            // Gewinner ermitteln
            if (spieler == computer) {
                printf("Unentschieden!\n");
            }
            else if (spieler == 1 && computer == 3) {   // Schere schlaegt Papier
                printf("Du gewinnst!\n");
            }
            else if (spieler == 2 && computer == 1) {   // Stein schlaegt Schere
                printf("Du gewinnst!\n");
            }
            else if (spieler == 3 && computer == 2) {   // Papier schlaegt Stein
                printf("Du gewinnst!\n");
            }
            else {
                printf("Computer gewinnt!\n");
            }
        }

        // Menue erneut anzeigen und naechste Eingabe lesen
        printf("\n1 = Schere, 2 = Stein, 3 = Papier, ESC = Zurueck\n");
        printf("Deine Wahl: ");
        spieler = lese_wahl();
    }
}