#include <stdio.h>
#include <stdlib.h>
#include <math.h> // For fabs

double newtonBackwardDifference(const double* x, const double* y, int n, double xi) {
    double result = y[n - 1];
    double h = x[1] - x[0]; // Assuming equally spaced points
    double p = (xi - x[n - 1]) / h;
    double term = 1.0;
    double backwardDiff[n][n];

    // Initialize the backward difference table
    for (int i = 0; i < n; i++) {
        backwardDiff[i][0] = y[i];
    }

    // Calculate the backward difference table
    for (int j = 1; j < n; j++) {
        for (int i = j; i < n; i++) {
            backwardDiff[i][j] = backwardDiff[i][j - 1] - backwardDiff[i - 1][j - 1];
        }
    }

    // Apply Newton's Backward Difference formula
    for (int i = 1; i < n; i++) {
        term *= (p + (i - 1)) / i;
        result += term * backwardDiff[n - 1][i];
    }

    return result;
}

int main() {
    FILE* infile = fopen("DATA001.dat", "r");
    if (!infile) {
        fprintf(stderr, "Error opening file.\n");
        return 1;
    }

    int n;
    if (fscanf(infile, "%d", &n) != 1) {
        fprintf(stderr, "Error reading number of points from file.\n");
        fclose(infile);
        return 1;
    }

    // Allocate memory for arrays x and y
    double x[n];
    double y[n];

    for (int i = 0; i < n; i++) {
        if (fscanf(infile, "%lf %lf", &x[i], &y[i]) != 2) {
            fprintf(stderr, "Error reading data points from file.\n");
            fclose(infile);
            return 1;
        }
    }

    fclose(infile);

    double xi;
    printf("Enter the value to interpolate at: ");
    if (scanf("%lf", &xi) != 1) {
        printf("Invalid input.\n");
        return 1;
    }

    // Check if the x-values are equally spaced (required for Newton's Backward Difference)
    double h = x[1] - x[0];
    for (int i = 2; i < n; i++) {
        if (fabs((x[i] - x[i - 1]) - h) > 1e-9) {
            fprintf(stderr, "Error: Newton's Backward Difference requires equally spaced x-values.\n");
            return 1;
        }
    }

    double result = newtonBackwardDifference(x, y, n, xi);
    printf("Interpolated value at x = %lf is: %lf\n", xi, result);

    return 0;
}