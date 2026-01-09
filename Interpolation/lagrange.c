#include <stdio.h>
#include <stdlib.h>

double lagrangeInterpolation(const double* x, const double* y, int n, double xi) {
    double result = 0.0;
    for (int i = 0; i < n; i++) {
        double term = y[i];
        for (int j = 0; j < n; j++) {
            if (j != i) {
                term *= (xi - x[j]) / (x[i] - x[j]);
            }
        }
        result += term;
    }
    return result;
}

void printPolynomial(const double* x, const double* y, int n) {
    printf("\nLagrange Polynomial L(x):\nL(x) = ");
    for (int i = 0; i < n; i++) {
        printf("(%0.3lf)", y[i]);
        for (int j = 0; j < n; j++) {
            if (j != i) {
                printf(" * ((x - %0.3lf)/(%0.3lf - %0.3lf))", x[j], x[i], x[j]);
            }
        }
        if (i != n - 1) {
            printf(" +\n       ");
        }
    }
    printf("\n");
}

int main() {
    FILE* infile = fopen("DATA002.dat", "r");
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

    // Print the symbolic polynomial
    printPolynomial(x, y, n);

    double xi;
    printf("\nEnter the value to interpolate at: ");
    if (scanf("%lf", &xi) != 1) {
        printf("Invalid input.\n");
        return 1;
    }

    double result = lagrangeInterpolation(x, y, n, xi);
    printf("Interpolated value at x = %lf is: %lf\n", xi, result);

    return 0;
}
