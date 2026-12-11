#define __USE_MINGW_ANSI_STDIO 1   // ganz oben, vor allen Includes
#include <stdio.h>
#include "sopt.h"

// hier wird basis hoch exponent gerechnet (auch negative Exponenten)
double potenz(double basis, int exponent) {
    double ergebnis = 1.0;
    int n = exponent;

    // hier wird ein negativer Exponent positiv gemacht
    if (n < 0) {
        n = -n;
    }

    // hier wird n-mal mit der Basis multipliziert
    for (int i = 0; i < n; i++) {
        ergebnis = ergebnis * basis;
    }

    // hier wird bei negativem Exponenten der Kehrwert genommen
    if (exponent < 0) {
        return 1.0 / ergebnis;
    }
    return ergebnis;
}

// hier wird die Wurzel berechnet (Heron-Verfahren)
double wurzel(double x) {
    // hier werden die Sonderfaelle geprueft
    if (x < 0) {
        printf("Zahl muss 1 oder höher sein");
        return -1;
    }
    if (x == 0) {
        printf("Zahl muss 1 oder höher sein");
        return -1;
    }

    // hier wird die Schaetzung 100-mal verbessert
    double schaetzung = x;
    for (int i = 0; i < 100; i++) {
        schaetzung = (schaetzung + x / schaetzung) / 2.0;
    }
    return schaetzung;
}

// hier wird die Fakultaet berechnet (nur ganze Zahlen ab 0)
void fakultaet(double x) {
    int n;

    // hier wird geschaut, ob die Zahl negativ ist
    if (x < 0) {
        printf("Fehler: Keine negativen Zahlen moeglich\n");
        return;
    }

    // hier wird geschaut, ob die Zahl zu gross ist
    if (x > 1754) {
        printf("Fehler: Zahl ausserhalb des Bereichs (0 bis 1754)\n");
        return;
    }

    // hier wird geschaut, ob die Zahl ganz ist
    if (x != (long long)x) {
        printf("Fehler: Nur ganze Zahlen moeglich\n");
        return;
    }

    n = (int)x;
    printf("%d! = ", n);

    // hier wird bis 20 exakt gerechnet (passt in long long)
    if (n <= 20) {
        long long ergebnis = 1;
        for (int i = 2; i <= n; i++) {
            ergebnis = ergebnis * i;
        }
        printf("%lld\n", ergebnis);
    }
    // hier wird bis 170 mit double gerechnet (gerundet)
    else if (n <= 170) {
        double ergebnis = 1.0;
        for (int i = 2; i <= n; i++) {
            ergebnis = ergebnis * i;
        }
        printf("%.14e (gerundet)\n", ergebnis);
    }
    // hier wird ab 171 mit long double gerechnet (gerundet)
    else {
        long double ergebnis = 1.0L;
        for (int i = 2; i <= n; i++) {
            ergebnis = ergebnis * i;
        }
        printf("%.17Le (gerundet)\n", ergebnis);
    }
}