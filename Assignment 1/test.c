#include <stdio.h>
#include "cf.c"  // Include header where Sqrt is declared
/*
Name - Krish Sharma
Enrollment Number =60416403224
course - B.Tech 
Branch - Computer Science and engineering
Subject - Computational Methods
*/

int main() {
    double x = 3.14, y = 2.71;
    printf("Before Swap (double): x = %.2f, y = %.2f\n", x, y);
    Swap(&x, &y, sizeof(double));  
    printf("After Swap (double): x = %.2f, y = %.2f\n", x, y);

    // Checking auxiliary functions
    __mingw_printf("%Lg\n", myNaN());
    __mingw_printf("%Lg\n", plusInf());
    __mingw_printf("%Lg\n", minusInf());
    __mingw_printf("%Lg\n", Sqrt(25.0L)); 
    __mingw_printf("%Lg\n", iPower(2.0L, 3)); 
    __mingw_printf("%Lg\n", Ln(2.0L)); 
    __mingw_printf("%Lg\n", rPower(2.0L, 3));  

    // Trigonometric functions
    printf("printing trignometry func\n");
    __mingw_printf("%Lg\n", Sine(90.0L));
    __mingw_printf("%Lg\n", Cosine(90.0L));
    __mingw_printf("%Lg\n", Tangent(45.23L));
    __mingw_printf("%Lg\n", Cotangent(45.23L));
    __mingw_printf("%Lg\n", Secant(45.21L));
    __mingw_printf("%Lg\n", Cosecant(25.23L));
    printf("printing inverse function\n");

    // Inverse functions
    __mingw_printf("%Lg\n", arcSine(0.25L));
    __mingw_printf("%Lg\n", arcCosine(0.2));
    __mingw_printf("%Lg\n", arcTangent(0.23L));
    __mingw_printf("%Lg\n", arcCosecant(1.5L));
    __mingw_printf("%Lg\n", arcSecant(2.0));
    __mingw_printf("%Lg\n", arcCotangent(0.48));
    printf("printing hyperbolic function\n");

    // Hyperbolic functions
    __mingw_printf("%Lg\n", Sinh(25.23L));
    __mingw_printf("%Lg\n", Cosh(25.23L));
    __mingw_printf("%Lg\n", Tanh(25.23L));
    __mingw_printf("%Lg\n", Csch(25.23L));
    __mingw_printf("%Lg\n", Sech(25.23L));
    __mingw_printf("%Lg\n", Coth(25.23L));
printf("printing inverse hyperbolic function\n");
    // Inverse Hyperbolic functions
    __mingw_printf("%Lg\n", arcSinh(0.23L));
    __mingw_printf("%Lg\n", arcCosh(1.7L));
    __mingw_printf("%Lg\n", arcTanh(0.653L));
    __mingw_printf("%Lg\n", arcCsch(0.43L));
    __mingw_printf("%Lg\n", arcSech(0.8L));
    __mingw_printf("%Lg\n", arcCoth(-1.1L));

    // Logarithmic functions
    __mingw_printf("for Log(10)""%Lg\n", Log(25.23L));
    __mingw_printf("for log(2)""%Lg\n", Lg(25.23L));

return 0;
}
