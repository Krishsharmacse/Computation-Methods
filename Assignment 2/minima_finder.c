#include<stdio.h>
#include<stdlib.h>
#include "minima_finder.h"
/*
Name - Krish Sharma
Enrollment Number =60416403224
course - B.Tech 
Branch - Computer Science and engineering
Subject - Computational Methods
*/
double fabs(double x) {
    return (x < 0) ? -x : x;
}
void Swap(double* a, double* b) {
    double temp = *a;
    *a = *b;
    *b = temp;
}

fnData VarStepMin(double (*A)(double), double a, double b) {
    fnData result;
    result.iterations = 0;
    result.status = 0;
    
    double FACTOR = 2.0;
    double EPSILON = 1e-6;
    double STEPSIZE = (b - a) / FACTOR;
    double x = a;
    double y = x + STEPSIZE;
    double fa = A(x);
    double fb = A(y);
    result.iterations++;

    while (result.iterations < MAXITER) {
        if (fb < fa) {
            x = y;
            fa = fb;
        }

        STEPSIZE /= FACTOR;
        y = x + STEPSIZE;
        fb = A(y);

        if (STEPSIZE < TOL || fabs(fb - fa) < EPSILON) {
            break;
        }

        result.iterations++;
    }

    if (STEPSIZE < TOL) {
        result.min = x;
        result.value = fa;
    } else {
        result.status = 1;
        result.min = x;
        result.value = fa;
        printf("NOT CONVERGED\n");
    }

    return result;
}


Point BracketMin(double (*A)(double), double a, double b) {
    Point result;
    result.iterations = 0;
    double FACTOR = 2.0;
    double DELTA = 1.0;
    double x1, x2, x3, f1, f2, f3;

    x2 = a + DELTA;
    f2 = A(x2);
    result.iterations++;

    while (1) {
        x1 = a;
        f1 = A(x1);
        result.iterations++;

        if (f2 < f1) {
            Swap(&f1, &f2);
            Swap(&x1, &x2);
            DELTA = -DELTA;
        }

        DELTA *= FACTOR;
        x3 = x2 + DELTA;
        f3 = A(x3);
        result.iterations++;

        if (f3 > f2) {
            break;
        }

        f1 = f2;
        f2 = f3;
        x1 = x2;
        x2 = x3;
    }

    result.lower = x1;
    result.upper = x3;
    if (result.lower > result.upper) {
        Swap(&result.lower, &result.upper);
    }

    return result;
}

fnData GoldenMin(double (*A)(double), double a, double b) {
    fnData result;
    result.iterations = 0;
    result.status = 0;

    const double phi = 1.618033;
    double resphi = 2 - phi;

    double x1 = b - resphi * (b - a);
    double x2 = a + resphi * (b - a);

    result.iterations += 2;

    while (fabs(b - a) > TOL) {
        if (A(x1) < A(x2)) {
            b = x2;
            x2 = x1;
            x1 = b - resphi * (b - a);
        } else {
            a = x1;
            x1 = x2;
            x2 = a + resphi * (b - a);
        }
        result.iterations++;
    }

    result.min = (a + b) / 2.0;
    result.value = A(result.min);
    result.status = 1;
    return result;
}

int Fibonacci(int n) {
    if (n <= 1) {
        return n;
    } else {
        return Fibonacci(n - 1) + Fibonacci(n - 2);
    }
}

fnData FibonacciMin(double (*A)(double), double a, double b) {
    fnData result;
    result.iterations = 0;
    result.status = 0;
    double d, x1, x2;
    int N = 1, k;

    while (Fibonacci(N) <= (b - a) / TOL) {
        N++;
    }

    for (k = 1; k <= N; k++) {
        d = (Fibonacci(N - k) * 1.0) / Fibonacci(N - k + 1) * (b - a);

        x1 = b - d;
        x2 = a + d;

        result.iterations += 2;

        if (A(x1) < A(x2)) {
            b = x2;
        } else {
            a = x1;
        }
    }

    result.min = (a + b) / 2.0;
    result.value = A(result.min);
    result.status = 1;
    return result;
}

fnData NewtonMin(double (*fl)(double), double (*f2)(double), double a) {
    fnData result;
    result.iterations = 0;
    result.status = 0;

    double x = a;
    double x_new;
    const int max_iter = 100;

    for (int i = 0; i < max_iter; i++) {
        double f_prime = (*fl)(x);
        double f_double_prime = (*f2)(x);

        if (fabs(f_double_prime) < TOL) {
            result.status = 0;
            return result;
        }

        x_new = x - f_prime / f_double_prime;
        result.iterations++;

        if (fabs(x_new - x) < TOL) {
            result.min = x_new;
            result.value = (*fl)(x_new);
            result.status = 1;
            return result;
        }

        x = x_new;
    }

    result.status = 0;
    return result;
}

fnData BinaryMin(double (*A)(double), double a, double b) {
    fnData result;
    result.iterations = 0;
    result.status = 0;
    double epsilon = TOL * 1e6;

    double fa = A(a);
    double fb = A(b);
    double fc, c;

    result.iterations += 2;

    while ((b - a) > epsilon) {
        c = (a + b) / 2.0;
        fc = A(c);
        result.iterations++;

        if (A((a + c) / 2.0) < fc) {
            b = c;
            fb = fc;
        } else {
            a = c;
            fa = fc;
        }

        result.iterations++;
    }

    result.min = (a + b) / 2.0;
    result.value = A(result.min);
    result.status = 1;
    return result;
}

fnData LinMin(double (*A)(double), double a, double b) {
    fnData result;
    result.iterations = 0;
    result.status = 1;
    double step = (b - a) / 100.0;
    double min_val = A(a);
    result.min = a;
    
    for (double x = a; x <= b; x += step) {
        double val = A(x);
        result.iterations++;
        if (val < min_val) {
            min_val = val;
            result.min = x;
        }
    }
    result.value = min_val;
    return result;
}
