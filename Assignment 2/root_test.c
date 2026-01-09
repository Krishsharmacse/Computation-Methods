#include <stdio.h>
#include <stdlib.h>
#include "root_finder.c"
#include "polynomial.h"
/*
Name - Krish Sharma
Enrollment Number =60416403224
course - B.Tech 
Branch - Computer Science and engineering
Subject - Computational Methods
*/
double testFunction(double x) {
    return x * x - 4;
}

double testFunction2(double x) {
    return x * 2 - 5;
}

double testFunctionDerivative(double x) {
    return 2 * x;
}

int main() {
    Poly *P = (Poly *)malloc(sizeof(Poly));
    if (P == NULL) {
        __mingw_printf("Memory allocation failed for polynomial P\n");
        return 1;
    }
    P = InitPoly(P);

    Poly *Q = (Poly *)malloc(sizeof(Poly));
    if (Q == NULL) {
        __mingw_printf("Memory allocation failed for polynomial Q\n");
        return 1;
    }
    Q = InitPoly(Q);

    P->Degree = 2;
    P = CreatePoly(P);
    P->Coef[2] = 2;
    P->Coef[1] = 0;
    P->Coef[0] = -4;

    double a = -1, b = 1;
    
    fnData newtonResult = NewtonRootPoly(P, 3);
    if (newtonResult.isFound) {
        __mingw_printf("Newton's Method: Root found: %.6f in %d steps\n", newtonResult.root, newtonResult.steps);
    } else {
        __mingw_printf("Newton's Method: Root not found\n");
    }

    fnData linResult = LinSearchRootPoly(P, a, b);
    __mingw_printf("Linear Search: Root found: %.6f in %d steps\n", linResult.root, linResult.steps);

    fnData bisectResult = BisectionRootPoly(P, a, b);
    if (bisectResult.isFound) {
        __mingw_printf("Bisection Method: Root found: %.6f in %d steps\n", bisectResult.root, bisectResult.steps);
    } else {
        __mingw_printf("Bisection Method: Root not found, change the input\n");
    }

    fnData regulaResult = RegulaFalsiRootPoly(P, a, b);
    if (regulaResult.isFound) {
        __mingw_printf("Regula Falsi Method: Root found: %.6f in %d steps\n", regulaResult.root, regulaResult.steps);
    } else {
        __mingw_printf("Regula Falsi Method: Root not found, change the input\n");
    }

    fnData secantResult = SecantRootPoly(P, a, b);
    if (secantResult.isFound) {
        __mingw_printf("Secant Method: Root found: %.6f in %d steps\n", secantResult.root, secantResult.steps);
    } else {
        __mingw_printf("Secant Method: Root not found, change the input\n");
    }

    DestroyPoly(P);
    DestroyPoly(Q);

    double a1 = 0.0, b1 = 5.0;
    double x0 = 5.0;

    fnData result = BisectionRootFn(testFunction, a1, b1);
    if (result.isFound) {
        __mingw_printf("Bisection Method: Root = %.6f, Steps = %d\n", result.root, result.steps);
    } else {
        __mingw_printf("Bisection Method: Root not found.\n");
    }

    result = RegulaFalsiRootFn(testFunction, a1, b1);
    if (result.isFound) {
        __mingw_printf("Regula Falsi Method: Root = %.6f, Steps = %d\n", result.root, result.steps);
    } else {
        __mingw_printf("Regula Falsi Method: Root not found.\n");
    }

    result = NewtonRootFn(testFunction, testFunctionDerivative, x0);
    if (result.isFound) {
        __mingw_printf("Newton's Method: Root = %.6f, Steps = %d\n", result.root, result.steps);
    } else {
        __mingw_printf("Newton's Method: Root not found.\n");
    }

    double secant_a = 1.5, secant_b = 2.5;

    result = SecantRootFn(testFunction2, secant_a, secant_b);
    if (result.isFound) {
        __mingw_printf("Secant Method: Root = %.6f, Steps = %d\n", result.root, result.steps);
    } else {
        __mingw_printf("Secant Method: Root not found. There is an error in your input\n");
    }

    return 0;
}
