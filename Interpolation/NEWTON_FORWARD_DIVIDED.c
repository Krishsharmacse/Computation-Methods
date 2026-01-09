#include <stdio.h>
#include <stdlib.h>

double dividedDifference(const double* x, const double* y, int i, int j) {
    if (i == j) {
        return y[i];
    } else if (j == i + 1) {
        return (y[j] - y[i]) / (x[j] - x[i]);
    } else {
        return (dividedDifference(x, y, i + 1, j) - dividedDifference(x, y, i, j - 1)) / (x[j] - x[i]);
    }
}

double newtonForwardDividedDifference(const double* x, const double* y, int n, double xi) {
    double result = y[0];
    double term = 1.0;
    double diff[n][n];

    // Initialize the first column of the divided difference table
    for (int i = 0; i < n; i++) {
        diff[i][0] = y[i];
    }

    // Calculate the divided difference table
    for (int j = 1; j < n; j++) {
        for (int i = 0; i < n - j; i++) {
            diff[i][j] = (diff[i + 1][j - 1] - diff[i][j - 1]) / (x[i + j] - x[i]);
        }
    }

    // Apply Newton's Forward Divided Difference formula
    for (int i = 1; i < n; i++) {
        term *= (xi - x[i - 1]);
        result += term * diff[0][i];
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

    double result = newtonForwardDividedDifference(x, y, n, xi);
    printf("Interpolated value at x = %lf is: %lf\n", xi, result);

    return 0;
}