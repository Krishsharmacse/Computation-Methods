#include <stdio.h>
#include <math.h>

#define TOL 0.5e-6
#define MAXITER 10000

typedef struct {
    double minx;
    double minvalue; 
    int count;
} fnData;

// Function prototypes
fnData GoldenMin(double (*A)(double), double a, double b);

// Function 1
double func1(double x){ return pow(x, 5) - 5 * pow(x, 3) - 20 * x + 5;}
// Function 2
double func2(double x){ return pow(x, 3) / 16.0 - (27.0 * x) / 4.0; }
// Function 3
double func3(double x){ return pow(x, 4) - 14 * pow(x, 3) + 60 * pow(x, 2) - 70 * x;}
// Function 4
double func4(double x){ return -2 * sin(x) + pow(x, 2) / 10.0; }
// Function 5
double func5(double x){ return exp(x) - 5 * x; }

// Golden Section Minimization
fnData GoldenMin(double (*f)(double), double a, double b){
    double GR = 0.6180339;
    int count = 0;
    double d = b-a;
    while (b-a > TOL){
        d *= GR; 
        double x1= a+d;
        double x2= b-d;
        count += 2;
        if(f(x1) <= f(x2)) a = x2;
        else b = x1;
    }
    return (fnData){(a+b)/2, f((a+b)/2), count}; 
}

int main() {
    fnData result1 = GoldenMin(func1, -1, 3);
    printf("Function 1: f(x) = x^5 - 5x^3 - 20x + 5\n");
    printf("Minimum at x = %.6f, f(x) = %.6f\n", result1.minx, result1.minvalue);
    printf("no. of iterations: %d\n\n", result1.count);
    
    fnData result2 = GoldenMin(func2, -5, 10);
    printf("Function 2: f(x) = x^3/16 - 27x/4\n");
    printf("Minimum at x = %.6f, f(x) = %.6f\n", result2.minx, result2.minvalue);
    printf("no. of iterations: %d\n\n", result2.count);
    
    fnData result3 = GoldenMin(func3, 0, 2);
    printf("Function 3: f(x) = x^4 - 14x^3 + 60x^2 - 70x\n");
    printf("Minimum at x = %.6f, f(x) = %.6f\n", result3.minx, result3.minvalue);
    printf("no. of iterations: %d\n\n", result3.count);
    
    fnData result4 = GoldenMin(func4, 0, 4);
    printf("Function 4: f(x) = -2sin(x) + x^2/10\n");
    printf("Minimum at x = %.6f, f(x) = %.6f\n", result4.minx, result4.minvalue);
    printf("no. of iterations: %d\n\n", result4.count);
    
    fnData result5 = GoldenMin(func5, -1.5, 3.5);
    printf("Function 5: f(x) = e^x - 5x\n");
    printf("Minimum at x = %.6f, f(x) = %.6f\n", result5.minx, result5.minvalue);
    printf("no. of iterations: %d\n\n", result5.count);

    return 0;
}