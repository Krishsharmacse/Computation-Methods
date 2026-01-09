// matrix.cpp
#include "matrix.h"
#include <iomanip>
#include <stdexcept>
#include <cmath>
using namespace std;

// ---------- Constructors ----------

Matrix::Matrix() : rows(0), cols(0) {}

Matrix::Matrix(int r, int c) : rows(r), cols(c) {
    data.resize(r, vector<double>(c, 0));
}

Matrix::Matrix(const vector<vector<double>>& values)
    : data(values), rows(values.size()), cols(values[0].size()) {}

// ---------- Accessors ----------

int Matrix::getRows() const { return rows; }
int Matrix::getCols() const { return cols; }
double& Matrix::at(int r, int c) { return data[r][c]; }
const double& Matrix::at(int r, int c) const { return data[r][c]; }

// ---------- Operator Overloading ----------

Matrix Matrix::operator+(const Matrix& other) const {
    if (rows != other.rows || cols != other.cols)
        throw invalid_argument("Matrix dimensions must match for addition.");

    Matrix result(rows, cols);
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            result.data[i][j] = data[i][j] + other.data[i][j];
    return result;
}

Matrix Matrix::operator-(const Matrix& other) const {
    if (rows != other.rows || cols != other.cols)
        throw invalid_argument("Matrix dimensions must match for subtraction.");

    Matrix result(rows, cols);
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            result.data[i][j] = data[i][j] - other.data[i][j];
    return result;
}

Matrix Matrix::operator*(const Matrix& other) const {
    if (cols != other.rows)
        throw invalid_argument("Invalid dimensions for matrix multiplication.");

    Matrix result(rows, other.cols);
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < other.cols; ++j)
            for (int k = 0; k < cols; ++k)
                result.data[i][j] += data[i][k] * other.data[k][j];
    return result;
}

// ---------- Matrix Operations ----------

Matrix Matrix::transpose() const {
    Matrix result(cols, rows);
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            result.data[j][i] = data[i][j];
    return result;
}

double Matrix::determinant() const {
    if (rows != cols)
        throw invalid_argument("Determinant is only defined for square matrices.");
    return determinantHelper(data, rows);
}

Matrix Matrix::adjoint() const {
    if (rows != cols)
        throw invalid_argument("Adjoint is only defined for square matrices.");

    Matrix adj(rows, cols);

    if (rows == 1) {
        adj.data[0][0] = 1;
        return adj;
    }

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            auto minor = getMinor(data, i, j, rows);
            double sign = ((i + j) % 2 == 0) ? 1 : -1;
            adj.data[j][i] = sign * determinantHelper(minor, rows - 1);
        }
    }

    return adj;
}

Matrix Matrix::inverse() const {
    double det = determinant();
    if (abs(det) < 1e-9)
        throw runtime_error("Singular matrix, can't find its inverse.");

    Matrix adj = adjoint();
    Matrix inv(rows, cols);

    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            inv.data[i][j] = adj.data[i][j] / det;

    return inv;
}

// ---------- Utility ----------

void Matrix::display() const {
    for (const auto& row : data) {
        for (double val : row)
            cout << setw(10) << fixed << setprecision(4) << val << " ";
        cout << '\n';
    }
}

// ---------- Private Helpers ----------

vector<vector<double>> Matrix::getMinor(const vector<vector<double>>& mat, int p, int q, int n) const {
    vector<vector<double>> temp;
    for (int i = 0; i < n; ++i) {
        if (i == p) continue;
        vector<double> row;
        for (int j = 0; j < n; ++j) {
            if (j == q) continue;
            row.push_back(mat[i][j]);
        }
        temp.push_back(row);
    }
    return temp;
}

double Matrix::determinantHelper(const vector<vector<double>>& mat, int n) const {
    if (n == 1) return mat[0][0];
    if (n == 2) return mat[0][0] * mat[1][1] - mat[0][1] * mat[1][0];

    double det = 0;
    for (int f = 0; f < n; ++f) {
        auto minor = getMinor(mat, 0, f, n);
        double sign = (f % 2 == 0) ? 1 : -1;
        det += sign * mat[0][f] * determinantHelper(minor, n - 1);
    }
    return det;
}
