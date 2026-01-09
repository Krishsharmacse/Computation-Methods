#include <stdio.h>
#include <math.h>

// Function 1: f(x) = x^5 - 5x^3 - 20x + 5
double f1(double x) {
    return pow(x, 5) - 5 * pow(x, 3) - 20 * x + 5;
}

// Function 2: f(x) = x^3 / 16 - 27x^4
double f2(double x) {
    return (pow(x, 3) / 16.0) - (27 * pow(x, 4));
}

// Function 3: f(x) = x^4 - 14x^3 + 60x^2 - 70x
double f3(double x) {
    return pow(x, 4) - 14 * pow(x, 3) + 60 * pow(x, 2) - 70 * x;
}

// Function 4: f(x) = -2sin(x) + x^2 / 10
double f4(double x) {
    return -2 * sin(x) + (pow(x, 2) / 10.0);
}

// Function 5: f(x) = e^x - 5x
double f5(double x) {
    return exp(x) - 5 * x;
}

double binaryMin(double (*func)(double), double a, double b, double TOL, int *count) {
    double c, fc, fa = func(a), fb = func(b);
    *count = 2;

    while ((b - a) > TOL) {
        c = (a + b) / 2.0;
        fc = func(c);
        (*count)++;

        double delta = TOL / 10;
        double c1 = c - delta;
        double c2 = c + delta;
        double fc1 = func(c1);
        double fc2 = func(c2);
        (*count) += 2;

        if (fc1 < fc) {
            b = c;
            fb = fc;
        } else if (fc2 < fc) {
            a = c;
            fa = fc;
        } else {
            a = c1;
            b = c2;
            fa = fc1;
            fb = fc2;
        }
    }

    return (a + b) / 2.0;
}

void evaluateFunction(double (*func)(double), double a, double b, const char *desc) {
    int evals;
    double TOL = 1e-9;
    double xmin = binaryMin(func, a, b, TOL, &evals);
    double fmin = func(xmin);

    printf("Function: %s\n", desc);
    printf("Minimum at x = %.10lf\n", xmin);
    printf("f(x) = %.10lf\n", fmin);
    printf("Function evaluations = %d\n\n", evals);
}

int main() {
    evaluateFunction(f1, -1, 3, "f(x) = x^5 - 5x^3 - 20x + 5 on [-1, 3]");
    evaluateFunction(f2, -5, 10, "f(x) = x^3 / 16 - 27x^4 on [-5, 10]");
    evaluateFunction(f3, 0, 2, "f(x) = x^4 - 14x^3 + 60x^2 - 70x on [0, 2]");
    evaluateFunction(f4, 0, 4, "f(x) = -2sin(x) + x^2 / 10 on [0, 4]");
    evaluateFunction(f5, -1.5, 3.5, "f(x) = e^x - 5x on [-1.5, 3.5]");
    return 0;
}
