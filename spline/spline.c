#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define ORDER 3   // Cubic B-spline
#define MAX_POINTS 1000
#define STEP_SIZE 0.001

// Data structure for control points
typedef struct {
    double x;
    double y;
} Point;

Point data[MAX_POINTS];
double knots[MAX_POINTS + ORDER + 1];  // Knot vector
int n; // Number of points (N+1)

// Function to read data file
int readData(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("Error opening file %s\n", filename);
        return -1;
    }

    fscanf(fp, "%d", &n);  // n = N (number of intervals), so N+1 points
    for (int i = 0; i <= n; ++i) {
        fscanf(fp, "%lf %lf", &data[i].x, &data[i].y);
    }

    fclose(fp);
    return 0;
}

// Uniform clamped knot vector
void generateKnotVector() {
    int m = n + ORDER + 1;
    for (int i = 0; i < m; ++i) {
        if (i <= ORDER)
            knots[i] = data[0].x;
        else if (i >= n + 1)
            knots[i] = data[n].x;
        else
            knots[i] = data[i - 1].x;
    }
}

// De Boor's algorithm for spline evaluation
double deBoor(double x) {
    int k = -1;
    for (int i = ORDER; i <= n; ++i) {
        if (x >= knots[i] && x < knots[i + 1]) {
            k = i;
            break;
        }
    }
    if (k == -1) k = n;

    double d[ORDER + 1];
    for (int j = 0; j <= ORDER; ++j)
        d[j] = data[k - ORDER + j].y;

    for (int r = 1; r <= ORDER; ++r) {
        for (int j = ORDER; j >= r; --j) {
            int i = k - ORDER + j;
            double alpha = (x - knots[i]) / (knots[i + ORDER - r + 1] - knots[i]);
            d[j] = (1.0 - alpha) * d[j - 1] + alpha * d[j];
        }
    }
    return d[ORDER];
}

// Calculate exact function values (example for DATA001)
double originalFunction(double x) {
    return 3 * x + sin(x) - exp(x);
}

// Main execution
int main() {
    const char *filename = "DATA001.dat";
    double eval_x = 1.6;

    if (readData(filename) != 0) return 1;

    generateKnotVector();

    FILE *out = fopen("output.txt", "w");
    if (!out) {
        printf("Error creating output file.\n");
        return 1;
    }

    double start = data[0].x;
    double end = data[n].x;
    double error_original = 0.0, error_steps = 0.0;
    int step_count = 0;

    fprintf(out, "x\t\ty\t\tya\n");
    for (int i = 0; i <= n; ++i) {
        double ya = deBoor(data[i].x);
        fprintf(out, "%.6lf\t%.6lf\t%.6lf\n", data[i].x, data[i].y, ya);
        error_original += pow(data[i].y - ya, 2);
    }

    for (double x = start; x <= end; x += STEP_SIZE) {
        double ya = deBoor(x);
        double y_true = originalFunction(x);
        error_steps += pow(y_true - ya, 2);
        ++step_count;
    }

    error_original /= (n + 1);
    error_steps /= step_count;

    fprintf(out, "\nError at original points: %.10lf\n", error_original);
    fprintf(out, "Error at interpolated steps: %.10lf\n", error_steps);

    // Query at specific point
    double query_result = deBoor(eval_x);
    printf("Interpolated value at x = %.3lf: %.10lf\n", eval_x, query_result);

    fclose(out);
    return 0;
}
