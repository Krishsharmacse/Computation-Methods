#include <stdio.h>
#define MAX 10

void gaussElimination(int n, float A[MAX][MAX+1]) {
    float x[MAX];
    int i, j, k;
    float ratio;

    // Forward Elimination
    for (i = 0; i < n - 1; i++) {
        if (A[i][i] == 0.0) {
            printf("Mathematical Error: Division by zero\n");
            return;
        }

        for (j = i + 1; j < n; j++) {
            ratio = A[j][i] / A[i][i];
            for (k = 0; k <= n; k++) {
                A[j][k] -= ratio * A[i][k];
            }
        }
    }

    // Back Substitution
    x[n - 1] = A[n - 1][n] / A[n - 1][n - 1];
    for (i = n - 2; i >= 0; i--) {
        x[i] = A[i][n];
        for (j = i + 1; j < n; j++) {
            x[i] -= A[i][j] * x[j];
        }
        x[i] = x[i] / A[i][i];
    }

    // Output the solution
    printf("Solution Vector:\n");
    for (i = 0; i < n; i++) {
        printf("x%d = %.3f\n", i + 1, x[i]);
    }
    printf("\n");
}

int main() {
    // System 1: 3 variables
    float A1[MAX][MAX+1] = {
        {2, 3, -1, 5},
        {4, 1, 2, 6},
        {-2, 5, 2, 4}
    };
    printf("System 1:\n");
    gaussElimination(3, A1);

    // System 2: 3 variables
    float A2[MAX][MAX+1] = {
        {5, 2, 1, 12},
        {3, 8, 2, 25},
        {4, 1, 3, 15}
    };
    printf("System 2:\n");
    gaussElimination(3, A2);

    // System 3: 3 variables
    float A3[MAX][MAX+1] = {
        {3, -1, 2, 10},
        {2, 4, -3, -2},
        {1, 1, 1, 3}
    };
    printf("System 3:\n");
    gaussElimination(3, A3);

    // System 4: 4 variables
    float A4[MAX][MAX+1] = {
        {1, 1, 1, 1, 10},
        {2, 3, 1, 5, 31},
        {4, 1, 2, 1, 20},
        {3, 2, 3, 2, 28}
    };
    printf("System 4:\n");
    gaussElimination(4, A4);

    return 0;
}
