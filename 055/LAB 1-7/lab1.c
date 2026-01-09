#include <stdio.h>
#include <math.h>

#define TERMS 15
#define PI 3.14159265358979323846

// Factorial function
double factorial(int n) {
    double result = 1.0;
    for (int i = 2; i <= n; i++)
        result *= i;
    return result;
}

// Taylor series for sine
double taylor_sin(double x) {
    double result = 0.0;
    for (int n = 0; n < TERMS; n++) {
        double term = pow(-1, n) * pow(x, 2*n + 1) / factorial(2*n + 1);
        result += term;
    }
    return result;
}

// Taylor series for cosine
double taylor_cos(double x) {
    double result = 0.0;
    for (int n = 0; n < TERMS; n++) {
        double term = pow(-1, n) * pow(x, 2*n) / factorial(2*n);
        result += term;
    }
    return result;
}

// Taylor series for exponential
double taylor_exp(double x) {
    double result = 0.0;
    for (int n = 0; n < TERMS; n++) {
        result += pow(x, n) / factorial(n);
    }
    return result;
}

// Taylor series for sinh
double taylor_sinh(double x) {
    double result = 0.0;
    for (int n = 0; n < TERMS; n++) {
        result += pow(x, 2*n + 1) / factorial(2*n + 1);
    }
    return result;
}

// Taylor series for cosh
double taylor_cosh(double x) {
    double result = 0.0;
    for (int n = 0; n < TERMS; n++) {
        result += pow(x, 2*n) / factorial(2*n);
    }
    return result;
}

int main() {
    printf("x\t sin(x)\t taylor_sin(x)\t cos(x)\t taylor_cos(x)\t exp(x)\t taylor_exp(x)\t sinh(x)\t taylor_sinh(x)\t cosh(x)\t taylor_cosh(x)\n");

    for (int i = 0; i < 10; i++) {
        double x = -PI + i * (2 * PI / 9); // 10 points from -π to π

        printf("%.2f\t %.6f\t %.6f\t %.6f\t %.6f\t %.6f\t %.6f\t %.6f\t %.6f\t %.6f\t %.6f\n",
            x,
            sin(x), taylor_sin(x),
            cos(x), taylor_cos(x),
            exp(x), taylor_exp(x),
            sinh(x), taylor_sinh(x),
            cosh(x), taylor_cosh(x));
    }

    return 0;
}