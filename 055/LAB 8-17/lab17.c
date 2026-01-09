#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define STEPSIZE_INIT 0.2
#define MAXITER 10000
#define TOL 5e-11
#define SIGN(x) (((x) >= 0) ? (1) : (-1))

// Function 1: f(x) = -3x - sin(x) + e^x
double f1(double x){ return -3 * x - sin(x) + exp(x); }
// Derivative of Function 1: f'(x) = -3 - cos(x) + e^x
double df1(double x){ return -3 - cos(x) + exp(x); }

// Function 2: f(x) = x^3 - 2sin(x)
double f2(double x){ return pow(x, 3) - 2 * sin(x); }
// Derivative of Function 2: f'(x) = 3x^2 - 2cos(x)
double df2(double x){ return 3 * pow(x, 2) - 2 * cos(x);}

// Function 3: f(x) = sin(x) * cosh(x) / (sinh(x) * cos(x) + 2)
double f3(double x) { return (sin(x) * cosh(x)) / (sinh(x) * cos(x) + 2);}
// Derivative of Function 3 (calculated using the quotient rule)
double df3(double x) {
    double num = cos(x) * cosh(x) + sin(x) * sinh(x);
    double denom = sinh(x) * cos(x) + 2;
    double denom2 = denom * denom;
    
    return (num * denom - (sin(x) * cosh(x)) * (cosh(x) * cos(x) - sinh(x) * sin(x))) / denom2;
}



// Steepest descent method
double steepest_descent(double (*f)(double), double (*df)(double), double x_init, double stepsize_init, double tol, int max_iter) {
    double x = x_init;
    double delta = -df(x) * stepsize_init;
    double stepsize = stepsize_init;
    int count = 0;

    while (fabs(delta) >= tol && count < max_iter) {
        x += delta;
        delta = -df(x) * stepsize;

        // If the direction changes, reduce the step size
        if (SIGN(delta) * SIGN(-df(x) * stepsize) < 0) {
            stepsize /= 2;
            delta /= 2;
        }

        count++;
    }

    return x;
}

int main() {
    srand(time(NULL));

    // Function 1: f(x) = -3x - sin(x) + e^x (on interval [0, 3])
    double x_init1 = 0 + (3 - 0) * ((double)rand() / RAND_MAX);
    double result1 = steepest_descent(f1, df1, x_init1, STEPSIZE_INIT, TOL, MAXITER);
    printf("Function 1 result:\n");
    printf("x = %.15f\n", result1);
    printf("f(x) = %.15f\n", f1(result1));
    printf("f'(x) = %.15f\n\n", df1(result1));

    // Function 2: f(x) = x^3 - 2sin(x) (on interval [0.5, 2])
    double x_init2 = 0.5 + (2 - 0.5) * ((double)rand() / RAND_MAX);
    double result2 = steepest_descent(f2, df2, x_init2, STEPSIZE_INIT, TOL, MAXITER);
    printf("Function 2 result:\n");
    printf("x = %.15f\n", result2);
    printf("f(x) = %.15f\n", f2(result2));
    printf("f'(x) = %.15f\n\n", df2(result2));

    // Function 3: f(x) = sin(x) * cosh(x) / (sinh(x) * cos(x) + 2) (on interval [-4, 1])
    double x_init3 = -4 + (1 - (-4)) * ((double)rand() / RAND_MAX);
    double result3 = steepest_descent(f3, df3, x_init3, STEPSIZE_INIT, TOL, MAXITER);
    printf("Function 3 result:\n");
    printf("x = %.15f\n", result3);
    printf("f(x) = %.15f\n", f3(result3));
    printf("f'(x) = %.15f\n\n", df3(result3));

    return 0;
}
