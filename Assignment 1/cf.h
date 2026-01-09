
#ifndef CF_H__
#define CF_H__

/*
Name - Krish Sharma
Enrollment Number =60416403224
course - B.Tech 
Branch - Computer Science and engineering
Subject - Computational Methods
*/
/* Precision in calculations */
#define TOL 1.00e-18L  

/* Maximum number of iterations */
#define MAX_ITERATION 10000  

/* Macros */
#define SIGN(x) (((x) >= 0) ? (1) : (-1))
#define SIGNCHAR(x) (((x) >= 0) ? "+" : "-")
#define ABS(x) (((x) < 0) ? (-(x)) : (x))

/* Mathematical Constants */
#define SQRT2 1.41421356237309504880L  
#define INV_SQRT2 0.70710678118654752440L  

#define SQRT3 1.73205080756887729352L  
#define INV_SQRT3 0.57735026918962576451L  

#define SQRT5 2.23606797749978969641L  
#define PHI_GR 1.61803398874989484821L  

#define SQRT6 2.44948974278317809819L  
#define INV_SQRT6 0.40824829046386301637L  

#define SQRT7 2.64575131106459059050L  
#define INV_SQRT7 0.37796447300922722722L  

#define MY_PI 3.14159265358979323846L  
#define INV_MY_PI 0.31830988618379067154L  

#define MY_PI_BY_2 1.57079632679489661923L  
#define MY_PI_BY_4 0.78539816339744830962L  
#define MY_PI_BY_6 0.52359877559829887308L  
#define MY_PI_BY_8 0.39269908169872415481L  

#define MY_E 2.71828182845904523536L  
#define INV_MY_E 0.36787944117144232160L  

#define LN2 0.69314718055994530942L  
#define LN10 2.30258509299404568402L  
#define LOG2 0.30102999566398119521L  
#define LOGE 0.43429448190325182765L  
#define LG10 3.32192809488736234787L  
#define LGE 1.44269504088896340736L  
/* 
 * LAB 001 FUNCTION PROTOTYPES 
 * 
 * Author: Pravin Chandra
 * Last change: 26-01-2025
 */

/* Swap function for exchanging two variables' content. 
 * The variables must be of the same type, and size_of_data 
 * represents the size of the variables in bytes.
 * On success, variables are exchanged; otherwise, the process is aborted.
 */
void Swap(void *x, void *y, unsigned size_of_data);

/* Auxiliary functions */
long double myNaN();       // Returns a NaN (Not-a-Number)
long double minusInf();    // Returns negative infinity (-∞)
long double plusInf();     // Returns positive infinity (+∞)
long double Sqrt(long double x); // Computes square root using Heron's algorithm

/* Exponentiation functions */
long double iPower(long double x, long long n); // Computes x^n where n is an integer
long double rPower(long double x, long double y); 
// Computes x^y where y is real using x^y = e^(y * Ln(x))

/* Basic mathematical functions */
long double Exp(long double x);      // Computes e^x
long double Ln(long double x);       // Computes natural logarithm (ln(x))
long double Sine(long double x);     // Computes sine function
long double Cosine(long double x);   // Computes cosine function
long double Tangent(long double x);  // Computes tangent function
long double Cotangent(long double x);// Computes cotangent function
long double Secant(long double x);   // Computes secant function
/* Trigonometric Functions */
long double Cosecant(long double x);  // Cosecant function (csc)
long double arcTangent(long double x); // Inverse Tangent (arctan)
long double arcSine(long double x);    // Inverse Sine (arcsin)
long double arcCosine(long double x);  // Inverse Cosine (arccos)
long double arcCosecant(long double x); // Inverse Cosecant (arccsc)
long double arcSecant(long double x);   // Inverse Secant (arcsec)
long double arcCotangent(long double x);// Inverse Cotangent (arccot)

/* Hyperbolic Functions */
long double Sinh(long double x);  // Hyperbolic Sine function (sinh)
long double Cosh(long double x);  // Hyperbolic Cosine function (cosh)
long double Tanh(long double x);  // Hyperbolic Tangent function (tanh)
long double Csch(long double x);  // Hyperbolic Cosecant function (csch)
long double Sech(long double x);  // Hyperbolic Secant function (sech)
long double Coth(long double x);  // Hyperbolic Cotangent function (coth)

/* Inverse Hyperbolic Functions */
long double arcSinh(long double x);  // Inverse Hyperbolic Sine function (arsinh)
long double arcCosh(long double x);  // Inverse Hyperbolic Cosine function (arcosh)
long double arcTanh(long double x);  // Inverse Hyperbolic Tangent function (artanh)
long double arcCsch(long double x);  // Inverse Hyperbolic Cosecant function (arcsch)
long double arcSech(long double x);  // Inverse Hyperbolic Secant function (arsech)
long double arcCoth(long double x);  // Inverse Hyperbolic Cotangent function (arcoth)

/* Logarithm Functions */
long double Log(long double x);  // Logarithm base 10 (log10)
long double Lg(long double x);   // Logarithm base 2 (log2)
#endif /* CF_H__ */