#define __USE_MINGW_ANSI_STDIO 1   // ganz oben, vor allen Includes
#include <stdio.h>
#include "sopt.h"

double potenz(double basis, int exponent) {
    double ergebnis = 1.0;
    int n = exponent;

    if (n < 0) {
        n = -n;
    }

    for (int i = 0; i < n; i++) {
        ergebnis *= basis;
    }

    if (exponent < 0) {
        return 1.0 / ergebnis;
    }
    return ergebnis;


}

double wurzel(double x) {
    if (x < 0) {
        return -1.0;
    }
    if (x == 0) {
        return 0.0;
    }

    double schaetzung = x;
    for (int i = 0; i < 100; i++) {
        schaetzung = (schaetzung + x / schaetzung) / 2.0;
    }
    return schaetzung;
}

// ---------- Hilfsfunktionen fuer Kommazahlen (ohne math.h) ----------

static double meine_exp(double x) {
    double s = 1, t = 1;
    int k = 0;
    while (x > 0.5 || x < -0.5) { x /= 2; k++; }
    for (int i = 1; i < 25; i++) { t *= x / i; s += t; }
    while (k--) s *= s;
    return s;
}

static double mein_ln(double x) {
    int k = 0;
    while (x >= 2) { x /= 2; k++; }
    while (x < 1)  { x *= 2; k--; }
    double z = (x - 1) / (x + 1), z2 = z * z, t = z, s = 0;
    for (int i = 1; i < 60; i += 2) { s += t / i; t *= z2; }
    return k * 0.693147180559945 + 2 * s;
}

// ---------- Fakultaet: ganze Zahlen und Kommazahlen, plus und minus ----------

void fakultaet(double x) {
    if (x > 1754 || x < -1754) {
        printf("Fehler: Zahl ausserhalb des Bereichs (-1754 bis 1754)\n");
        return;
    }

    int ist_ganz = (x == (long long)x);

    // ganze Zahlen, auch negative: (-n)! = -(n!)
    if (ist_ganz) {
        int original = (int)x;
        int n = original;
        const char *vorzeichen = "";

        if (n < 0) {
            n = -n;
            vorzeichen = "-";
        }

        if (n <= 20) {
            long long ergebnis = 1;
            for (int i = 2; i <= n; i++) {
                ergebnis *= i;
            }
            printf("%d! = %s%lld\n", original, vorzeichen, ergebnis);
        }
        else if (n <= 170) {
            double ergebnis = 1.0;
            for (int i = 2; i <= n; i++) {
                ergebnis *= i;
            }
            printf("%d! = %s%.14e (gerundet)\n", original, vorzeichen, ergebnis);
        }
        else {
            long double ergebnis = 1.0L;
            for (int i = 2; i <= n; i++) {
                ergebnis *= i;
            }
            printf("%d! = %s%.17Le (gerundet)\n", original, vorzeichen, ergebnis);
        }
        return;
    }

    // Kommazahlen (positiv und negativ) ueber die Gamma-Funktion
    if (x > 170) {
        printf("Fehler: Kommazahlen maximal bis 170\n");
        return;
    }

    double t = x + 1, nenner = 1;          // x! = Gamma(x+1)
    while (t < 20) { nenner *= t; t++; }   // Gamma(t) = Gamma(t+1) / t

    double lg = (t - 0.5) * mein_ln(t) - t + 0.918938533204673
              + 1 / (12 * t) - 1 / (360 * t * t * t);   // Stirling
    printf("%g! = %.8g\n", x, meine_exp(lg) / nenner);
}