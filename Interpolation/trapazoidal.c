#include <stdio.h>
#include <math.h>

// Define the function
double f(double x) {
    return pow(x, 6) - 9 * pow(x, 5) - 29 * pow(x, 4) + 405 * pow(x, 3) - 404 * pow(x, 2) - 2988 * x + 5040;
}

// Bisection method
void bisection(double a, double b, double eps) {
    if (f(a) * f(b) >= 0) {
        printf("Bisection method not applicable in [%.4lf, %.4lf]. f(a) * f(b) >= 0\n", a, b);
        return;
    }

    double c = a;
    int iteration = 0;

    printf("Iter\ta\t\tb\t\tc\t\tf(c)\n");
    while ((b - a) >= eps) {
        // Find middle point
        c = (a + b) / 2;

        // Output iteration info
        printf("%d\t%.6lf\t%.6lf\t%.6lf\t%.6lf\n", iteration++, a, b, c, f(c));

        // Check if middle point is root
        if (fabs(f(c)) < eps)
            break;

        // Decide the side to repeat the steps
        if (f(c) * f(a) < 0)
            b = c;
        else
            a = c;
    }

    printf("Root: %.6lf\n", c);
}

int main() {
    double a, b, eps;

    printf("Enter interval [a, b]: ");
    scanf("%lf %lf", &a, &b);

    printf("Enter tolerance (epsilon): ");
    scanf("%lf", &eps);

    bisection(a, b, eps);

    return 0;
}
