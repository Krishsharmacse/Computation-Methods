#include <stdio.h>
#include <math.h>

#define EPSILON 1e-9
#define MAX_ITER 1000000

// f1(x) = 3x + sin(x) - exp(x)
double f1(double x)
{
    return 3 * x + sin(x) - exp(x);
}
double f1_prime(double x)
{
    return 3 + cos(x) - exp(x);
}

// f2(x) = x^3 - 2sin(x)
double f2(double x)
{
    return x * x * x - 2 * sin(x);
}
double f2_prime(double x)
{
    return 3 * x * x - 2 * cos(x);
}

// f3(x) = x + 10 - x * cosh(50/x)
double f3(double x)
{
    return x + 10 - x * cosh(50 / x);
}
double f3_prime(double x)
{
    double c = cosh(50 / x);
    double s = sinh(50 / x);
    return 1 - c + (50 * s) / x;
}
double f4(double x)
{
    return pow(x, 6) - 9 * pow(x, 5) - 29 * pow(x, 4) + 405 * pow(x, 3) - 404 * pow(x, 2) - 2988 * x + 5040;
}

double LinSearchRootFn(double (*f)(double), double a, double b, int *iter_count)
{
    double step = 1e-4;
    *iter_count = 0;
    for (double x = a; x < b; x = x + step)
    {
        (*iter_count)++;
        if (f(x) * f(x + step) < 0)
        {
            return (x + x + step) / 2; // Midpoint for better accuracy
        }
    }
    return -1;
}

double VarStepRootFn(double (*f)(double), double a, double b, int *iter_count)
{
    double x = a;
    double step = (b - a) / 1000.0;
    *iter_count = 0;
    for (int i = 0; i < MAX_ITER; i++)
    {
        (*iter_count)++;
        if (x + step > b)
            break;
        if (f(x) * f(x + step) < 0)
        {
            return (x + x + step) / 2;
        }
        x += step;
        if (x > b)
        {
            x = a;
            step /= 10;
        }
    }
    return -1;
}

double BisectionRootFn(double (*f)(double), double a, double b, int *iter_count)
{
    double fa = f(a), fb = f(b);
    double mid;
    *iter_count = 0;
    for (int i = 0; i < MAX_ITER; i++)
    {
        (*iter_count)++;
        mid = (a + b) / 2.0;
        double fmid = f(mid);
        if (fabs(fmid) <= EPSILON || fabs(b - a) < EPSILON)
            return mid;
        if (f(a) * fmid < 0)
            b = mid;
        else
            a = mid;
    }
    return mid;
}

double RegulaFalsiRootFn(double (*f)(double), double a, double b, int *iter_count)
{
    if (f(a) * f(b) >= 0)
        return -999;
    double c;
    *iter_count = 0;
    for (int i = 0; i < MAX_ITER; i++)
    {
        (*iter_count)++;
        c = (a * f(b) - b * f(a)) / (f(b) - f(a));
        if (fabs(f(c)) <= EPSILON)
            return c;
        if (f(c) * f(a) < 0)
            b = c;
        else
            a = c;
    }
    return c;
}

double NewtonRootFn(double (*f)(double), double (*f1)(double), double initial_guess, int *iter_count)
{
    double x = initial_guess;
    *iter_count = 0;
    for (int i = 0; i < MAX_ITER; i++)
    {
        (*iter_count)++;
        double fx = f(x), fpx = f1(x);
        if (fabs(fpx) < EPSILON)
            break;
        double x1 = x - fx / fpx;
        if (fabs(x1 - x) < EPSILON)
            return x1;
        x = x1;
    }
    return x;
}

// Secant Method
double SecantRootFn(double (*f)(double), double a, double b, int *iter_count)
{
    double fa = f(a), fb = f(b);
    *iter_count = 0;
    for (int i = 0; i < MAX_ITER; i++)
    {
        (*iter_count)++;
        if (fabs(fb - fa) < EPSILON)
            break;
        double c = b - fb * (b - a) / (fb - fa);
        if (fabs(c - b) < EPSILON)
            return c;
        a = b;
        fa = fb;
        b = c;
        fb = f(b);
    }
    return b;
}

int main()
{
    int iter_count;

    printf("Function f1 on [0,3]:\n");
    printf("Linear Search: %.10f, Iterations: %d\n", LinSearchRootFn(f1, 0, 3, &iter_count), iter_count);
    printf("VarStep Method: %.10f, Iterations: %d\n", VarStepRootFn(f1, 0, 3, &iter_count), iter_count);
    if (f1(0) * f1(3) < 0)
    {
        printf("Bisection Method: %.10f, Iterations: %d\n", BisectionRootFn(f1, 0, 3, &iter_count), iter_count);
        printf("Regula Falsi: %.10f, Iterations: %d\n", RegulaFalsiRootFn(f1, 0, 3, &iter_count), iter_count);
    }
    else
    {
        printf("Bisection Method: Not applicable\n");
        printf("Regula Falsi: Not applicable\n");
    }
    printf("Newton-Raphson: %.10f, Iterations: %d\n", NewtonRootFn(f1, f1_prime, 0.361, &iter_count), iter_count);
    printf("Secant Method: %.10f, Iterations: %d\n\n", SecantRootFn(f1, 0.0, 3.0, &iter_count), iter_count);

    printf("Function f2 on [0.5,2]:\n");
    printf("Linear Search: %.10f, Iterations: %d\n", LinSearchRootFn(f2, 0.5, 2, &iter_count), iter_count);
    printf("VarStep Method: %.10f, Iterations: %d\n", VarStepRootFn(f2, 0.5, 2, &iter_count), iter_count);
    printf("Bisection Method: %.10f, Iterations: %d\n", BisectionRootFn(f2, 0.5, 2, &iter_count), iter_count);
    printf("Regula Falsi: %.10f, Iterations: %d\n", RegulaFalsiRootFn(f2, 0.5, 2, &iter_count), iter_count);
    printf("Newton-Raphson: %.10f, Iterations: %d\n", NewtonRootFn(f2, f2_prime, 1.2, &iter_count), iter_count);
    printf("Secant Method: %.10f, Iterations: %d\n\n", SecantRootFn(f2, 0.5, 2.0, &iter_count), iter_count);

    printf("Function f3 on [120,130]:\n");
    printf("Linear Search: %.10f, Iterations: %d\n", LinSearchRootFn(f3, 120, 130, &iter_count), iter_count);
    printf("VarStep Method: %.10f, Iterations: %d\n", VarStepRootFn(f3, 120, 130, &iter_count), iter_count);
    printf("Bisection Method: %.10f, Iterations: %d\n", BisectionRootFn(f3, 120, 130, &iter_count), iter_count);
    printf("Regula Falsi: %.10f, Iterations: %d\n", RegulaFalsiRootFn(f3, 120, 130, &iter_count), iter_count);
    printf("Newton-Raphson: %.10f, Iterations: %d\n", NewtonRootFn(f3, f3_prime, 125.0, &iter_count), iter_count);
    printf("Secant Method: %.10f, Iterations: %d\n", SecantRootFn(f3, 120.0, 130.0, &iter_count), iter_count);

    return 0;
}
