#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "cf.h"
/*
Name - Krish Sharma
Enrollment Number =60416403224
course - B.Tech 
Branch - Computer Science and engineering
Subject - Computational Methods
*/

/* Swap function */
void Swap(void *x, void *y, unsigned s) {
    void *z = malloc(s);
    if (!z) {
        fprintf(stderr, "Swap failed. Abort!!!\n");
        exit(EXIT_FAILURE);
    }
    memcpy(z, x, s);
    memcpy(x, y, s);
    memcpy(y, z, s);
    free(z);
}

long double myNaN() {
    return 0.0L / 0.0L;
}

long double minusInf() {
    return -1.0L / 0.0L;
}

long double plusInf() {
    return 1.0L / 0.0L;
}

long double fabsl_custom(long double x) {
    return (x < 0) ? -x : x;
}

long double Sqrt(long double x) {
    if (x < 0) {
        return 0.0L / 0.0L;
    }
    if (x < 2) {
        return x;
    }
    long double y = x;
    long double z = (y + (x / y)) / 2;
    while (fabsl_custom(y - z) >= 0.00001L) {
        y = z;
        z = (y + (x / y)) / 2;
    }
    return z;
}

long double iPower(long double x, long long n) {
    if (n == 0) return 1.0L;
    if (n < 0) return 1.0L / iPower(x, -n);
    long double result = 1.0L;
    while (n) {
        if (n % 2) result *= x;
        x *= x;
        n /= 2;
    }
    return result;
}

long double Ln(long double x) {
    if (x <= 0) return myNaN();
    long double y = (x - 1) / (x + 1);
    long double y2 = y * y, term = y, sum = 0;
    for (int n = 1; term > TOL || -term > TOL; n += 2) {
        sum += term / n;
        term *= y2;
    }
    return 2 * sum;
}

long double rPower(long double x, long double y) {
    if (x <= 0) return myNaN();
    return Exp(y * Ln(x));
}

long double Exp(long double x) {
    long double term = 1, sum = 1;
    for (int n = 1; term > TOL || -term > TOL; n++) {
        term *= x / n;
        sum += term;
    }
    return sum;
}

long double Sine(long double x) {
    x = x - ((long long)(x / (2 * MY_PI))) * (2 * MY_PI);
    long double First_term = x, sum = x, x2 = x * x;
    for (int i = 3, sign = -1; First_term > TOL || -First_term > TOL; i += 2, sign = -sign) {
        First_term *= x2 / ((i - 1) * i);
        sum += sign * First_term;
    }
    return sum;
}

long double Cosine(long double x) {
    x = x - ((long long)(x / (2 * MY_PI))) * (2 * MY_PI);
    long double First_term = 1, sum = 1, x2 = x * x;
    for (int i = 2, sign = -1; First_term > TOL || -First_term > TOL; i += 2, sign = -sign) {
        First_term *= x2 / ((i - 1) * i);
        sum += sign * First_term;
    }
    return sum;
}

long double Tangent(long double x) {
    return Sine(x) / Cosine(x);
}

long double Cotangent(long double x) {
    return Cosine(x) / Sine(x);
}

long double Secant(long double x) {
    return 1.0L / Cosine(x);
}

long double Cosecant(long double x) {
    return 1.0L / Sine(x);
}

long double arcSine(long double x) {
    if (x < -1 || x > 1) return myNaN();
    long double First_term = x, sum_start_with = x, x2 = x * x;
    for (int i = 1; First_term > TOL || -First_term > TOL; i++) {
        First_term *= (x2 * (2 * i - 1)) / (2 * i);
        sum_start_with += First_term / (2 * i + 1);
    }
    return sum_start_with;
}

long double arcCosine(long double x) {
    if (x < -1 || x > 1) return myNaN();
    return MY_PI_BY_2 - arcSine(x);
}

long double arcTangent(long double x) {
    long double First_term = x, sum_start_With = x, x2 = x * x;
    for (int i = 3, sign = -1; First_term > TOL || -First_term > TOL; i += 2, sign = -sign) {
        First_term *= x2;
        sum_start_With += sign * First_term / i;
    }
    return sum_start_With;
}

long double arcCotangent(long double x) {
    return MY_PI_BY_2 - arcTangent(x);
}

long double arcSecant(long double x) {
    if (x < 1 && x > -1) return myNaN();
    return arcCosine(1 / x);
}

long double arcCosecant(long double x) {
    if (x < 1 && x > -1) return myNaN();
    return arcSine(1 / x);
}

long double Sinh(long double x) {
    return (Exp(x) - Exp(-x)) / 2;
}

long double Cosh(long double x) {
    return (Exp(x) + Exp(-x)) / 2;
}

long double Tanh(long double x) {
    return Sinh(x) / Cosh(x);
}

long double Csch(long double x) {
    return 1 / Sinh(x);
}

long double Sech(long double x) {
    return 1 / Cosh(x);
}

long double Coth(long double x) {
    return Cosh(x) / Sinh(x);
}

long double arcSinh(long double x) {
    return Ln(x + Sqrt(x * x + 1));
}

long double arcCosh(long double x) {
    if (x < 1) return myNaN();
    return Ln(x + Sqrt(x * x - 1));
}

long double arcTanh(long double x) {
    return 0.5 * Ln((1 + x) / (1 - x));
}

long double arcCsch(long double x) {
    return Ln(1 / x + Sqrt(1 / (x * x) + 1));
}

long double arcSech(long double x) {
    if (x <= 0 || x > 1) return myNaN();
    return Ln(1 / x + Sqrt(1 / (x * x) - 1));
}

long double arcCoth(long double x) {
    return 0.5 * Ln((x + 1) / (x - 1));
}

long double Log(long double x) {
    return Ln(x) / Ln(10);
}

long double Lg(long double x) {
    return Ln(x) / Ln(2);
}
