/* Simplified simulation of impedance-based nano-sensing
   Circuit: Rs in series with (Rct parallel to C)
   Z = Rs + Rct / (1 + i*w*Rct*C),  w = 2*pi*f            */
#include <stdio.h>
#include <math.h>
#include <complex.h>

#define PI 3.14159265358979
#define N 6                 /* number of test frequencies */

/* Complex impedance of the circuit at frequency f (Hz) */
double complex impedance(double Rs, double Rct, double C, double f)
{
    double w = 2 * PI * f;
    return Rs + Rct / (1 + I * w * Rct * C);
}

/* Print one row of the result table */
void printRow(const char name[], double complex Z)
{
    printf("  %-7s %10.1f %10.1f %10.1f %9.1f\n",
           name, creal(Z), cimag(Z), cabs(Z), carg(Z) * 180 / PI);
}

int main(void)
{
    double freq[N] = {1, 10, 100, 1000, 10000, 100000};
    double Rs, Rct1, Rct2, C, limit;
    double change, maxChange = 0, bestFreq = freq[0];
    int i;

    printf("Solution resistance Rs (ohm): ");
    if (scanf("%lf", &Rs) != 1 || Rs < 0) { printf("Invalid input\n"); return 1; }
    printf("Rct BEFORE binding (ohm): ");
    if (scanf("%lf", &Rct1) != 1 || Rct1 <= 0) { printf("Invalid input\n"); return 1; }
    printf("Rct AFTER binding (ohm): ");
    if (scanf("%lf", &Rct2) != 1 || Rct2 <= 0) { printf("Invalid input\n"); return 1; }
    printf("Capacitance C (microfarad): ");
    if (scanf("%lf", &C) != 1 || C <= 0) { printf("Invalid input\n"); return 1; }
    printf("Detection threshold (%% change in |Z|): ");
    if (scanf("%lf", &limit) != 1 || limit <= 0) { printf("Invalid input\n"); return 1; }

    C = C * 1e-6;           /* microfarad to farad */

    for (i = 0; i < N; i++) {
        double complex before = impedance(Rs, Rct1, C, freq[i]);
        double complex after  = impedance(Rs, Rct2, C, freq[i]);

        change = fabs(cabs(after) - cabs(before)) / cabs(before) * 100;

        printf("\nFrequency = %.0f Hz\n", freq[i]);
        printf("  %-7s %10s %10s %10s %9s\n", "Case", "Z real", "Z imag", "|Z|", "Phase");
        printRow("Before", before);
        printRow("After", after);
        printf("  Change in |Z| = %.1f %%\n", change);

        if (change > maxChange) {
            maxChange = change;
            bestFreq = freq[i];
        }
    }

    printf("\nLargest change: %.1f %% at %.0f Hz\n", maxChange, bestFreq);
    if (maxChange >= limit)
        printf("Result: TARGET DETECTED\n");
    else
        printf("Result: NOT DETECTED\n");

    return 0;
}
