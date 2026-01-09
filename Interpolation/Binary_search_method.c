#include <stdio.h>
#include <math.h>

#define EPS 1e-9

int eval_count = 0;

double f1(double x)
{
    eval_count++;
    return pow(x, 5) - 5 * pow(x, 3) - 20 * x + 5;
}

double f2(double x)
{
    eval_count++;
    return pow(x, 3) / 16.0 - 27 * pow(x, 4);
}

double f3(double x)
{
    eval_count++;
    return pow(x, 4) - 14 * pow(x, 3) + 60 * pow(x, 2) - 70 * x;
}

double f4(double x)
{
    eval_count++;
    return -2 * sin(x) + pow(x, 2) / 10.0;
}

double f5(double x)
{
    eval_count++;
    return exp(x) - 5 * x;
}

// Binary (Ternary style) Search for Minimum
double binary_min(double (*func)(double), double left, double right, double *min_f)
{
    while (right - left > EPS)
    {
        double mid1 = left + (right - left) / 3.0;
        double mid2 = right - (right - left) / 3.0;
        double f_mid1 = func(mid1);
        double f_mid2 = func(mid2);

        if (f_mid1 < f_mid2)
            right = mid2;
        else
            left = mid1;
    }

    double min_x = (left + right) / 2.0;
    *min_f = func(min_x);
    return min_x;
}

int main()
{
    double min_f, x;

    printf("Function 1: f(x) = x^5 - 5x^3 - 20x + 5 on [-1, 3]\n");
    eval_count = 0;
    x = binary_min(f1, -1, 3, &min_f);
    printf("Minimum at x = %.10lf, f(x) = %.10lf, evaluations = %d\n\n", x, min_f, eval_count);

    printf("Function 2: f(x) = x^3/16 - 27x^4 on [-5, 10]\n");
    eval_count = 0;
    x = binary_min(f2, -5, 10, &min_f);
    printf("Minimum at x = %.10lf, f(x) = %.10lf, evaluations = %d\n\n", x, min_f, eval_count);

    printf("Function 3: f(x) = x^4 -14x^3 +60x^2 -70x on [0, 2]\n");
    eval_count = 0;
    x = binary_min(f3, 0, 2, &min_f);
    printf("Minimum at x = %.10lf, f(x) = %.10lf, evaluations = %d\n\n", x, min_f, eval_count);

    printf("Function 4: f(x) = -2sin(x) + x^2/10 on [0, 4]\n");
    eval_count = 0;
    x = binary_min(f4, 0, 4, &min_f);
    printf("Minimum at x = %.10lf, f(x) = %.10lf, evaluations = %d\n\n", x, min_f, eval_count);

    printf("Function 5: f(x) = exp(x) - 5x on [-1.5, 3.5]\n");
    eval_count = 0;
    x = binary_min(f5, -1.5, 3.5, &min_f);
    printf("Minimum at x = %.10lf, f(x) = %.10lf, evaluations = %d\n\n", x, min_f, eval_count);

    return 0;
}
