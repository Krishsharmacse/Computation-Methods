#ifndef POLYNOMIAL_H
#define POLYNOMIAL_H

#include <math.h>

// f1(x) = 3x + sin(x) - exp(x)
double f1(double x) {
    return 3 * x + sin(x) - exp(x);
}
double f1_prime(double x) {
    return 3 + cos(x) - exp(x);
}

// f2(x) = x^3 - 2sin(x)
double f2(double x) {
    return x * x * x - 2 * sin(x);
}
double f2_prime(double x) {
    return 3 * x * x - 2 * cos(x);
}

// f3(x) = x + 10 - x * cosh(50/x)
double f3(double x) {
    return x + 10 - x * cosh(50 / x);
}
double f3_prime(double x) {
    double c = cosh(50 / x);
    double s = sinh(50 / x);
    return 1 - c + (50 * s) / x;
}

#endif
