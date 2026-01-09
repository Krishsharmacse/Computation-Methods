#include <stdio.h>
#include "minima_finder.c"
/*
Name - Krish Sharma
Enrollment Number =60416403224
course - B.Tech 
Branch - Computer Science and engineering
Subject - Computational Methods
*/
double testFunction(double x) {
    return (x - 1) * (x - 1);
}


double testFunctionDerivative(double x) {
    return 2 * (x - 1);
}

double testFunctionSecondDerivative(double x) {
    return 2.0;
}

int main() {
    double a = -5.0;
    double b = 5.0;


    fnData varStepResult = VarStepMin(testFunction, a, b);
    __mingw_printf("Variable Step Minimization: min = %f, value = %f, iterations = %d, status = %d\n",
                varStepResult.min, varStepResult.value, varStepResult.iterations, varStepResult.status);

    
    Point bracketResult = BracketMin(testFunction, a, b);
    __mingw_printf("Point Bracketing Minimization: lower = %f, upper = %f, iterations = %d\n",
                bracketResult.lower, bracketResult.upper, bracketResult.iterations);
    fnData goldenSectionResult = GoldenMin(testFunction, a, b);
    __mingw_printf("Golden Section Minimization: min = %f, value = %f, iterations = %d, status = %d\n",
                goldenSectionResult.min, goldenSectionResult.value, goldenSectionResult.iterations, goldenSectionResult.status);

    
    fnData fibonacciResult = FibonacciMin(testFunction, a, b);
    __mingw_printf("Fibonacci Minimization: min = %f, value = %f, iterations = %d, status = %d\n",
                fibonacciResult.min, fibonacciResult.value, fibonacciResult.iterations, fibonacciResult.status);

    fnData newtonResult = NewtonMin(testFunctionDerivative, testFunctionSecondDerivative, a);
    __mingw_printf("Newton's Minimization: min = %f, value = %f, iterations = %d, status = %d\n",
                newtonResult.min, newtonResult.value, newtonResult.iterations, newtonResult.status);


    fnData binaryResult = BinaryMin(testFunction, a, b);
    __mingw_printf("Binary Search Minimization: min = %f, value = %f, iterations = %d, status = %d\n",
                binaryResult.min, binaryResult.value, binaryResult.iterations, binaryResult.status);

 
    fnData linResult = LinMin(testFunction, a, b);
    __mingw_printf("Linear Search Minimization: min = %f, value = %f, iterations = %d, status = %d\n",
                linResult.min, linResult.value, linResult.iterations, linResult.status);

    return 0;
}
