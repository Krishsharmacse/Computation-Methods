#include "root_finder.h"
#include "polynomial.c"
/*
Name - Krish Sharma
Enrollment Number =60416403224
course - B.Tech 
Branch - Computer Science and engineering
Subject - Computational Methods
*/

fnData LinSearchRootPoly(Poly *P, double a, double b) {
    fnData result = {0, 0, 0};
    double x = a;
    double step = (b - a) / 1000.0;  

    for (int i = 0; i < MAXITERATION; i++) {
        double f_x = EvalPoly(P, x);
        if (ABS(f_x) < TOL) {
            result.root = x;
            result.steps = i + 1;
            result.isFound = 1;
            return result;
        }
        x += step;
        if (x > b) break;
    }
    
    result.isFound = 0;
    return result;
}

fnData BisectionRootPoly(Poly *P, double a, double b) {
    fnData result = {0, 0, 0};
    double fa = EvalPoly(P, a);
    double fb = EvalPoly(P, b);

    if (SIGN(fa) == SIGN(fb)) {
        result.isFound = 0;
        return result;
    }

    for (int i = 0; i < MAXITERATION; i++) {
        double mid = (a + b) / 2.0;
        double fmid = EvalPoly(P, mid);

        if (ABS(fmid) < TOL) {
            result.root = mid;
            result.steps = i + 1;
            result.isFound = 1;
            return result;
        }

        if (SIGN(fmid) == SIGN(fa)) {
            a = mid;
            fa = fmid;
        } else {
            b = mid;
        }
    }

    result.isFound = 0;
    return result;
}

fnData RegulaFalsiRootPoly(Poly *P, double a, double b) {
    fnData result = {0, 0, 0};
    double fa = EvalPoly(P, a);
    double fb = EvalPoly(P, b);

    if (SIGN(fa) == SIGN(fb)) {
        result.isFound = 0;
        return result;
    }

    for (int i = 0; i < MAXITERATION; i++) {
        double x = (a * fb - b * fa) / (fb - fa);
        double f_x = EvalPoly(P, x);

        if (ABS(f_x) < TOL) {
            result.root = x;
            result.steps = i + 1;
            result.isFound = 1;
            return result;
        }

        if (SIGN(f_x) == SIGN(fa)) {
            a = x;
            fa = f_x;
        } else {
            b = x;
            fb = f_x;
        }
    }

    result.isFound = 0;
    return result;
}

fnData SecantRootPoly(Poly *P, double a, double b) {
    fnData result = {0, 0, 0};
    double fa = EvalPoly(P, a);
    double fb = EvalPoly(P, b);

    for (int i = 0; i < MAXITERATION; i++) {
        double x = b - (fb * (b - a)) / (fb - fa);
        double f_x = EvalPoly(P, x);

        if (ABS(f_x) < TOL) {
            result.root = x;
            result.steps = i + 1;
            result.isFound = 1;
            return result;
        }

        a = b;
        fa = fb;
        b = x;
        fb = f_x;
    }

    result.isFound = 0;
    return result;
}

fnData NewtonRootPoly(Poly *P, double a) {
    fnData result = {0, 0, 0};
    Poly *derivative = InitPoly(derivative);
    derivative = DerivativePoly(P, derivative);

    double x = a;
    for (int i = 0; i < MAXITERATION; i++) {
        double f_x = EvalPoly(P, x);
        double f_prime_x = EvalPoly(derivative, x);

        if (ABS(f_x) < TOL) {
            result.root = x;
            result.steps = i + 1;
            result.isFound = 1;
            DestroyPoly(derivative);
            return result;
        }

        if (ABS(f_prime_x) < TOL) {
            result.isFound = 0;
            DestroyPoly(derivative);
            return result;
        }

        x = x - f_x / f_prime_x;
    }

    DestroyPoly(derivative);
    result.isFound = 0;
    return result;
}

fnData BisectionRootFn(double (*f)(double x), double a, double b) {
    fnData result = {0, 0, 0};
    double fa = f(a);
    double fb = f(b);
    int N = 1;

    if (ABS(fa) < TOL) {
        result.root = a;
        result.steps = N;
        result.isFound = 1;
        return result;
    }
    if (ABS(fb) < TOL) {
        result.root = b;
        result.steps = N;
        result.isFound = 1;
        return result;
    }

    while (N < MAXITERATION) {
        double c = (a + b) / 2.0;
        double fc = f(c);
        
        if (ABS(fc) < TOL || (b - a) < TOL) {
            result.root = c;
            result.steps = N;
            result.isFound = 1;
            return result;
        }
        N++;

        if (SIGN(fc) == SIGN(fa)) {
            a = c;
            fa = fc;
        } else {
            b = c;
        }
    }

    result.isFound = 0;
    return result;
}

fnData RegulaFalsiRootFn(double (*f)(double x), double a, double b) {
    fnData result = {0, 0, 0};
    double fa = f(a);
    double fb = f(b);
    int N = 1;

    if (ABS(fa) < TOL) {
        result.root = a;
        result.steps = N;
        result.isFound = 1;
        return result;
    }
    if (ABS(fb) < TOL) {
        result.root = b;
        result.steps = N;
        result.isFound = 1;
        return result;
    }

    while (N < MAXITERATION) {
        double c = a - (fa * (b - a)) / (fb - fa);
        double fc = f(c);

        if (ABS(fc) < TOL) {
            result.root = c;
            result.steps = N;
            result.isFound = 1;
            return result;
        }

        N++;

        if (SIGN(fc) == SIGN(fa)) {
            a = c;
            fa = fc;
        } else {
            b = c;
            fb = fc;
        }
    }

    result.isFound = 0;
    return result;
}

fnData NewtonRootFn(double (*f)(double x), double (*f1)(double x), double a) {
    fnData result = {0, 0, 0};
    double x = a;
    int COUNT = 0;

    while (COUNT < MAXITERATION) {
        double fx = f(x);
        double fpx = f1(x);
        
        if (ABS(fpx) < TOL) {
            result.root = x;
            result.steps = COUNT;
            result.isFound = 0;
            return result;
        }

        double d = fx / fpx;
        x = x - d;

        if (ABS(d) < TOL) {
            result.root = x;
            result.steps = COUNT;
            result.isFound = 1;
            return result;
        }

        COUNT++;
    }

    result.root = x;
    result.steps = COUNT;
    result.isFound = 0;
    return result;
}

fnData SecantRootFn(double (*f)(double x), double a, double b) {
    fnData result = {0, 0, 0};
    double fa = f(a), fb = f(b);
    int step = 0;
    double d;

    if (ABS(fa) < TOL) {
        result.root = a;
        result.steps = step;
        result.isFound = 1;
        return result;
    }
    
    if (ABS(fb) < TOL) {
        result.root = b;
        result.steps = step;
        result.isFound = 1;
        return result;
    }

    while (step < MAXITERATION) {
        if (ABS(fb - fa) < 1e-10) {
            result.isFound = 0;
            return result;
        }

        d = (b - a) / (fb - fa);

        if (ABS(d) > 1e6) {
            result.isFound = 0;
            return result;
        }

        b = a;
        fb = fa;
        a = a - d;
        fa = f(a);

        if (ABS(fa) < TOL || ABS(d) < TOL) {
            result.root = a;
            result.steps = step;
            result.isFound = 1;
            return result;
        }

        step++;
    }

    result.root = a;
    result.steps = step;
    result.isFound = 0;
    return result;
}
