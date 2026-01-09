#ifndef MATRIX_H
#define MATRIX_H

#include <vector>
#include <iostream>

using namespace std;

class Matrix {
private:
    vector<vector<double>> data;
    int rows, cols;

public:
    // Constructors
    Matrix();
    Matrix(int r, int c);
    Matrix(const vector<vector<double>>& values);

    // Accessors
    int getRows() const;
    int getCols() const;
    double& at(int r, int c);
    const double& at(int r, int c) const;

    // Operator Overloading
    Matrix operator+(const Matrix& other) const;
    Matrix operator-(const Matrix& other) const;
    Matrix operator*(const Matrix& other) const; 

    // Matrix Operations
    Matrix transpose() const;
    double determinant() const;
    Matrix adjoint() const;
    Matrix inverse() const;

    // Utility
    void display() const;

private:
    double determinantHelper(const vector<vector<double>>& mat, int n) const;
    vector<vector<double>> getMinor(const vector<vector<double>>& mat, int p, int q, int n) const;
};

#endif // MATRIX_H
