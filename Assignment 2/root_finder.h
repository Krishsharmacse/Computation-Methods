#ifndef ROOTFINDER_H_INCLUDED
#define ROOTFINDER_H_INCLUDED
#include "polynomial.h"
/*
Name - Krish Sharma
Enrollment Number =60416403224
course - B.Tech 
Branch - Computer Science and engineering
Subject - Computational Methods
*/
#define TOL 1.0e-6
#define MAXITERATION 10000

#define SIGN(x) (((x) >= 0) ? (1) : (-1))
#define ABS(x) (((x) < 0) ? (-(x)) : (x))


typedef struct{
    double root;
    int steps;
    int isFound;
} fnData;



fnData LinSearchRootPoly(Poly *P, double a, double b);
fnData VarStepRootPoly(Poly *P, double a, double b);
fnData BisectionRootPoly(Poly *P, double a, double b);
fnData RegulaFalsiRootPoly(Poly *P, double a, double b);
fnData NewtonRootPoly(Poly *P, double a);
fnData SecantRootPoly(Poly *P, double a, double b);

fnData LinSearchRootFn(double (*f)(double x), double a, double b);
fnData VarStepRootFn(double (*f)(double x), double a, double b);
fnData BisectionRootFn(double (*f)(double x), double a, double b);
fnData RegulaFalsiRootFn(double (*f)(double x), double a, double b);
fnData NewtonRootFn(double (*f)(double x), double (*f1)(double x), double a);
fnData SecantRootFn(double (*f)(double x), double a, double b);


#endif