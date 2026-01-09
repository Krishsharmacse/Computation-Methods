#include <iostream>
#include "matrix.h"

using namespace std;

int main() {
    try {
        // Define two 4x4 matrices
        Matrix A({
            {3, 2, 0, 1},
            {4, 0, 1, 2},
            {3, 0, 2, 1},
            {9, 2, 3, 1}
        });

        Matrix B({
            {1, 2, 3, 4},
            {0, 1, 4, 2},
            {5, 2, 1, 3},
            {1, 0, 2, 2}
        });

        cout << "Matrix A:\n";
        A.display();

        cout << "\nMatrix B:\n";
        B.display();

        // Matrix Addition
        Matrix C = A + B;
        cout << "\nA + B:\n";
        C.display();

        // Matrix Subtraction
        Matrix D = A - B;
        cout << "\nA - B:\n";
        D.display();

        // Transpose
        Matrix At = A.transpose();
        cout << "\nTranspose of A:\n";
        At.display();

        // Determinant
        double detA = A.determinant();
        cout << "\nDeterminant of A: " << detA << endl;

        // Adjoint
        Matrix adjA = A.adjoint();
        cout << "\nAdjoint of A:\n";
        adjA.display();

        // Inverse
        Matrix invA = A.inverse();
        cout << "\nInverse of A:\n";
        invA.display();
        
        //identity
        Matrix id = A * invA;
        cout << "\nIdentity:\n";
        id.display();


    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
    }

    return 0;
}
