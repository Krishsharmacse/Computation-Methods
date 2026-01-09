/*
Name - Krish Sharma
Enrollment Number =60416403224
course - B.Tech 
Branch - Computer Science and engineering
Subject - Computational Methods
*/

#ifndef MINIMAFINDER_INCLUDED
#define MINIMAFINDER_INCLUDED
#define MAXITER 2000
#define TOL 1.00e-6L 


typedef struct {
    double min;      
    double value;    
    int iterations;
    int status;      
} fnData;
typedef struct {
    double lower;    
    double upper;    
    int iterations;
} Point;
fnData LinMin(double (*A)(double), double a, double b);
fnData VarStepMin(double (*A)(double), double a, double b);
Point BracketMin(double (*A)(double), double a, double b);
fnData GoldenMin(double (*A)(double), double a, double b);
fnData FibonacciMin(double (*A)(double), double a, double b);
fnData NewtonMin(double (*fl)(double), double (*f2)(double), double a);
fnData BinaryMin(double (*A)(double), double a, double b);

#endif 
