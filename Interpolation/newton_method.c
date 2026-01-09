#include <stdio.h>
#include <math.h>
#include <float.h> // For DBL_EPSILON

#define TOL 1e-9

// ========== Method Definitions ==========
double binaryMin(double (*func)(double), double a, double b, double tolerance, int *count)
{
    double c, fc, fa = func(a), fb = func(b);
    *count = 2;

    while ((b - a) > tolerance)
    {
        c = (a + b) / 2.0;
        fc = func(c);
        (*count)++;

        double delta = tolerance / 10.0;
        double c1 = c - delta;
        double c2 = c + delta;
        double fc1 = func(c1);
        double fc2 = func(c2);
        (*count) += 2;

        if (fc1 < fc)
        {
            b = c;
            fb = fc;
        }
        else if (fc2 < fc)
        {
            a = c;
            fa = fc;
        }
        else
        {
            a = c1;
            b = c2;
            fa = fc1;
            fb = fc2;
        }
    }

    return (a + b) / 2.0;
}

double newtonsMethod(double (*func)(double), double (*f_prime)(double), double (*f_double_prime)(double), double x0, double tolerance, int *count)
{
    double x1 = x0, x2;
    *count = 0;
    int max_iterations = 1000; 

    for (int i = 0; i < max_iterations; i++)
    {
        double fx_prime = f_prime(x1);
        double fx_double_prime = f_double_prime(x1);

        if (fabs(fx_double_prime) < 1e-12)
        { // Avoid division by zero or near-zero
            printf("  Newton's method fails (2nd derivative near zero).\n");
            return x1;
        }

        x2 = x1 - fx_prime / fx_double_prime;
        (*count)++;

        if (fabs(x2 - x1) < tolerance)
            break;

        x1 = x2;
    }

    if (fabs(f_prime(x1)) > sqrt(tolerance))
    {
        printf("  Newton's method did not converge to a critical point within tolerance.\n");
    }

    return x1;
}

// ========== Function Definitions ==========
// Function 1
double f1(double x) { return pow(x, 5) - 5 * pow(x, 3) - 20 * x + 5; }
double f1_d1(double x) { return 5 * pow(x, 4) - 15 * pow(x, 2) - 20; }
double f1_d2(double x) { return 20 * pow(x, 3) - 30 * x; }

// Function 2
double f2(double x) { return (pow(x, 3) / 16.0) - (27.0 * x / 4.0); }    // Corrected f2
double f2_d1(double x) { return (3 * pow(x, 2) / 16.0) - (27.0 / 4.0); } // Corrected f2_d1
double f2_d2(double x) { return (6 * x / 16.0); }                        // Corrected f2_d2

// Function 3
double f3(double x) { return pow(x, 4) - 14 * pow(x, 3) + 60 * pow(x, 2) - 70 * x; }
double f3_d1(double x) { return 4 * pow(x, 3) - 42 * pow(x, 2) + 120 * x - 70; }
double f3_d2(double x) { return 12 * pow(x, 2) - 84 * x + 120; }

// Function 4
double f4(double x) { return -2 * sin(x) + (pow(x, 2) / 10.0); }
double f4_d1(double x) { return -2 * cos(x) + (2 * x / 10.0); }
double f4_d2(double x) { return 2 * sin(x) + 0.2; }

// Function 5
double f5(double x) { return exp(x) - 5 * x; }
double f5_d1(double x) { return exp(x) - 5; }
double f5_d2(double x) { return exp(x); }

void analyze(const char *name, double (*f)(double), double (*d1)(double), double (*d2)(double), double a, double b)
{
    int evals_binary;
    int evals_newton = 0;
    double binary_TOL = 1e-3; // Adjusted binary search tolerance

    printf("\nAnalyzing %s:\n", name);

    double x0 = binaryMin(f, a, b, binary_TOL, &evals_binary);
    printf("  Binary search initial guess: %.10lf (Evaluations: %d)\n", x0, evals_binary);

    double xmin = newtonsMethod(f, d1, d2, x0, TOL, &evals_newton);
    double fmin = f(xmin);

    printf("  Minimum at x = %.10lf\n", xmin);
    printf("  f(x) = %.10lf\n", fmin);
    printf("  Total Evaluations = %d (Binary: %d, Newton: %d)\n", evals_binary + evals_newton, evals_binary, evals_newton);

    printf("  f'(x) at minimum = %.10lf\n", d1(xmin));
    printf("  f''(x) at minimum = %.10lf\n", d2(xmin));
}

// ========== Main ==========
int main()
{
    analyze("f1(x) = x^5 - 5x^3 - 20x + 5", f1, f1_d1, f1_d2, -1, 3);
    analyze("f2(x) = x^3/16 - 27x/4", f2, f2_d1, f2_d2, -5, 10); // Corrected function call
    analyze("f3(x) = x^4 - 14x^3 + 60x^2 - 70x", f3, f3_d1, f3_d2, 0, 2);
    analyze("f4(x) = -2sin(x) + x^2/10", f4, f4_d1, f4_d2, 0, 4);
    analyze("f5(x) = e^x - 5x", f5, f5_d1, f5_d2, -1.5, 3.5);

    return 0;
}