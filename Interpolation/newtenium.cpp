#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

// Tolerance for convergence
const double TOLERANCE = 1e-9;
const double BINARY_TOLERANCE = 1e-5;
const int MAX_ITERATIONS = 100;

// Function declarations
double f1(double x);
double df1(double x);
double d2f1(double x);

double f2(double x);
double df2(double x);
double d2f2(double x);

double f3(double x);
double df3(double x);
double d2f3(double x);

double f4(double x);
double df4(double x);
double d2f4(double x);

double f5(double x);
double df5(double x);
double d2f5(double x);

double binaryMin(double (*func)(double), double a, double b, double TOL, int *count);
double newtonMethod(double (*func)(double), double (*dfunc)(double), double (*d2func)(double), double x0, int *functionEvaluations);

int main() {
    cout << fixed << setprecision(10);

    // Function 1
    cout << "Function 1: f(x) = x^5 - 5x^3 - 20x + 5 on [-1, 3]" << endl;
    int binaryCount1 = 0;
    double startPoint1 = binaryMin(f1, -1.0, 3.0, BINARY_TOLERANCE, &binaryCount1);
    int newtonCount1 = 0;
    double minPoint1 = newtonMethod(f1, df1, d2f1, startPoint1, &newtonCount1);
    cout << "  Binary Search Starting Point: " << startPoint1 << " (Evaluations: " << binaryCount1 << ")" << endl;
    cout << "  Newton's Method Minima: " << minPoint1 << ", Function Value: " << f1(minPoint1) << " (Evaluations: " << newtonCount1 << ")" << endl;
    cout << endl;

    // Function 2
    cout << "Function 2: f(x) = x^3 / 16 - 27x / 4 on [-5, 10]" << endl;
    int binaryCount2 = 0;
    double startPoint2 = binaryMin(f2, -5.0, 10.0, BINARY_TOLERANCE, &binaryCount2);
    int newtonCount2 = 0;
    double minPoint2 = newtonMethod(f2, df2, d2f2, startPoint2, &newtonCount2);
    cout << "  Binary Search Starting Point: " << startPoint2 << " (Evaluations: " << binaryCount2 << ")" << endl;
    cout << "  Newton's Method Minima: " << minPoint2 << ", Function Value: " << f2(minPoint2) << " (Evaluations: " << newtonCount2 << ")" << endl;
    cout << endl;

    // Function 3
    cout << "Function 3: f(x) = x^4 - 14x^3 + 60x^2 - 70x on [0, 2]" << endl;
    int binaryCount3 = 0;
    double startPoint3 = binaryMin(f3, 0.0, 2.0, BINARY_TOLERANCE, &binaryCount3);
    int newtonCount3 = 0;
    double minPoint3 = newtonMethod(f3, df3, d2f3, startPoint3, &newtonCount3);
    cout << "  Binary Search Starting Point: " << startPoint3 << " (Evaluations: " << binaryCount3 << ")" << endl;
    cout << "  Newton's Method Minima: " << minPoint3 << ", Function Value: " << f3(minPoint3) << " (Evaluations: " << newtonCount3 << ")" << endl;
    cout << endl;

    // Function 4
    cout << "Function 4: f(x) = -2sin(x) + x^2 / 10 on [0, 4]" << endl;
    int binaryCount4 = 0;
    double startPoint4 = binaryMin(f4, 0.0, 4.0, BINARY_TOLERANCE, &binaryCount4);
    int newtonCount4 = 0;
    double minPoint4 = newtonMethod(f4, df4, d2f4, startPoint4, &newtonCount4);
    cout << "  Binary Search Starting Point: " << startPoint4 << " (Evaluations: " << binaryCount4 << ")" << endl;
    cout << "  Newton's Method Minima: " << minPoint4 << ", Function Value: " << f4(minPoint4) << " (Evaluations: " << newtonCount4 << ")" << endl;
    cout << endl;

    // Function 5
    cout << "Function 5: f(x) = exp(x) - 5x (minima in (-1.5, 3.5))" << endl;
    int binaryCount5 = 0;
    double startPoint5 = binaryMin(f5, -1.0, 3.0, BINARY_TOLERANCE, &binaryCount5); // Using a range that includes the minima
    int newtonCount5 = 0;
    double minPoint5 = newtonMethod(f5, df5, d2f5, startPoint5, &newtonCount5);
    cout << "  Binary Search Starting Point: " << startPoint5 << " (Evaluations: " << binaryCount5 << ")" << endl;
    cout << "  Newton's Method Minima: " << minPoint5 << ", Function Value: " << f5(minPoint5) << " (Evaluations: " << newtonCount5 << ")" << endl;
    cout << endl;

    return 0;
}

// Binary Search Method
double binaryMin(double (*func)(double), double a, double b, double TOL, int *count) {
    double c, fc, fa = func(a), fb = func(b);
    *count = 2;

    while ((b - a) > TOL) {
        c = (a + b) / 2.0;
        fc = func(c);
        (*count)++;

        double delta = TOL / 10.0;
        double c1 = c - delta;
        double c2 = c + delta;
        double fc1 = func(c1);
        double fc2 = func(c2);
        (*count) += 2;

        if (fc1 < fc) {
            b = c;
            fb = fc;
        } else if (fc2 < fc) {
            a = c;
            fa = fc;
        } else {
            a = c1;
            b = c2;
            fa = fc1;
            fb = fc2;
        }
    }

    return (a + b) / 2.0;
}

// Newton's Method
double newtonMethod(double (*func)(double), double (*dfunc)(double), double (*d2func)(double), double x0, int *functionEvaluations) {
    double x = x0;
    *functionEvaluations = 0;
    int iterations = 0;

    while (iterations < MAX_ITERATIONS) {
        double f_val = func(x);
        double df_val = dfunc(x);
        double d2f_val = d2func(x);
        *functionEvaluations += 3; // Count function, first derivative, and second derivative evaluations

        if (abs(df_val) < TOLERANCE || abs(d2f_val) < TOLERANCE) {
            break; // Found a critical point or second derivative is zero
        }

        double x_new = x - df_val / d2f_val;
        if (abs(x_new - x) < TOLERANCE) {
            x = x_new;
            break; // Convergence
        }
        x = x_new;
        iterations++;
    }

    return x;
}

// Function 1: f(x) = x^5 - 5x^3 - 20x + 5
double f1(double x) {
    return pow(x, 5) - 5 * pow(x, 3) - 20 * x + 5;
}

double df1(double x) {
    return 5 * pow(x, 4) - 15 * pow(x, 2) - 20;
}

double d2f1(double x) {
    return 20 * pow(x, 3) - 30 * x;
}

// Function 2: f(x) = x^3 / 16 - 27x / 4
double f2(double x) {
    return pow(x, 3) / 16.0 - 27.0 * x / 4.0;
}

double df2(double x) {
    return 3 * pow(x, 2) / 16.0 - 27.0 / 4.0;
}

double d2f2(double x) {
    return 6 * x / 16.0;
}

// Function 3: f(x) = x^4 - 14x^3 + 60x^2 - 70x
double f3(double x) {
    return pow(x, 4) - 14 * pow(x, 3) + 60 * pow(x, 2) - 70 * x;
}

double df3(double x) {
    return 4 * pow(x, 3) - 42 * pow(x, 2) + 120 * x - 70;
}

double d2f3(double x) {
    return 12 * pow(x, 2) - 84 * x + 120;
}

// Function 4: f(x) = -2sin(x) + x^2 / 10
double f4(double x) {
    return -2 * sin(x) + pow(x, 2) / 10.0;
}

double df4(double x) {
    return -2 * cos(x) + 2 * x / 10.0;
}

double d2f4(double x) {
    return 2 * sin(x) + 2 / 10.0;
}

// Function 5: f(x) = exp(x) - 5x
double f5(double x) {
    return exp(x) - 5 * x;
}

double df5(double x) {
    return exp(x) - 5;
}

double d2f5(double x) {
    return exp(x);
}