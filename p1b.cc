#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TRIALS 50000
#define STEPS 7
#define MAX_VAL 150 // Increased slightly for safety

int main() {
    srand(time(NULL));

    // Arrays to store frequencies of final counts
    int x1_final[MAX_VAL] = {0};
    int x2_final[MAX_VAL] = {0};
    int x3_final[MAX_VAL] = {0};

    for(int i = 0; i < TRIALS; i++) {
        int x1 = 9;
        int x2 = 8;
        int x3 = 7;

        for(int j = 0; j < STEPS; j++) {
            // Calculate Propensities (a_i = k_i * combinations)
            double a1 = 0.5 * x1 * (x1 - 1) * x2; // R1: k1=1, 2X1 + X2
            double a2 = 1.0 * x1 * x3 * (x3 - 1); // R2: k2=2, X1 + 2X3 (2 * 0.5 * x3*(x3-1))
            double a3 = 3.0 * x2 * x3;             // R3: k3=3, X2 + X3

            double denom = a1 + a2 + a3;

            // Safety check: if no reactants are left, stop the steps
            if (denom <= 0) break;

            double p1 = a1 / denom;
            double p2 = a2 / denom;
            // p3 is implicitly 1 - (p1 + p2)

            double r = (double)rand() / RAND_MAX;

            if (r < p1) {
                x1 -= 2; x2 -= 1; x3 += 4;
            } else if (r < p1 + p2) {
                x1 -= 1; x2 += 3; x3 -= 2;
            } else {
                x1 += 2; x2 -= 1; x3 -= 1;
            }
        }

        // Store result (with bounds check)
        if(x1 >= 0 && x1 < MAX_VAL) x1_final[x1]++;
        if(x2 >= 0 && x2 < MAX_VAL) x2_final[x2]++;
        if(x3 >= 0 && x3 < MAX_VAL) x3_final[x3]++;
    }

    // --- Statistics Calculation ---
    double mean[3] = {0, 0, 0};
    double variance[3] = {0, 0, 0};

    // Calculate Means
    for(int i = 0; i < MAX_VAL; i++) {
        mean[0] += (double)i * (x1_final[i] / (double)TRIALS);
        mean[1] += (double)i * (x2_final[i] / (double)TRIALS);
        mean[2] += (double)i * (x3_final[i] / (double)TRIALS);
    }

    // Calculate Variances
    for(int i = 0; i < MAX_VAL; i++) {
        variance[0] += ((double)i - mean[0]) * ((double)i - mean[0]) * (x1_final[i] / (double)TRIALS);
        variance[1] += ((double)i - mean[1]) * ((double)i - mean[1]) * (x2_final[i] / (double)TRIALS);
        variance[2] += ((double)i - mean[2]) * ((double)i - mean[2]) * (x3_final[i] / (double)TRIALS);
    }

    printf("Results after %d trials and %d steps:\n", TRIALS, STEPS);
    printf("X1: Mean = %.4f, Variance = %.4f\n", mean[0], variance[0]);
    printf("X2: Mean = %.4f, Variance = %.4f\n", mean[1], variance[1]);
    printf("X3: Mean = %.4f, Variance = %.4f\n", mean[2], variance[2]);

    return 0;
}