#include <stdio.h>
#include <stdlib.h>

double newtonForwardDifference(const double* x, const double* y, int n, double xi) {
    double result = y[0];
    double h = x[1] - x[0]; // Assuming equally spaced points
    double p = (xi - x[0]) / h;
    double factorial = 1.0;
    double term = 1.0;
    double forwardDiff[n][n];

    // Initialize the forward difference table
    for (int i = 0; i < n; i++) {
        forwardDiff[i][0] = y[i];
    }

    // Calculate the forward difference table
    for (int j = 1; j < n; j++) {
        for (int i = 0; i < n - j; i++) {
            forwardDiff[i][j] = forwardDiff[i + 1][j - 1] - forwardDiff[i][j - 1];
        }
    }

    // Apply Newton's Forward Difference formula
    for (int i = 1; i < n; i++) {
        term *= (p - (i - 1)) / i;
        result += term * forwardDiff[0][i];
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

    // Check if the x-values are equally spaced (required for Newton's Forward Difference)
    double h = x[1] - x[0];
    for (int i = 2; i < n; i++) {
        if (abs((x[i] - x[i - 1]) - h) > 1e-9) {
            fprintf(stderr, "Error: Newton's Forward Difference requires equally spaced x-values.\n");
            return 1;
        }
    }

    double result = newtonForwardDifference(x, y, n, xi);
    printf("Interpolated value at x = %lf is: %lf\n", xi, result);

    return 0;
}