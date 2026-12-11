#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>

using namespace std;
using Matrix = vector<vector<int>>;

// Helper: Print a matrix cleanly
void printMatrix(const Matrix& M, const string& label) {
    cout << label << " (" << M.size() << "x" << M.size() << "):\n";
    for (const auto& row : M) {
        cout << "  ";
        for (int val : row) {
            cout << setw(5) << val << " ";
        }
        cout << "\n";
    }
}

// Helper: Add two square matrices A + B
Matrix addMatrix(const Matrix& A, const Matrix& B) {
    int n = static_cast<int>(A.size());
    Matrix C(n, vector<int>(n, 0));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            C[i][j] = A[i][j] + B[i][j];
    return C;
}

// Helper: Subtract two square matrices A - B
Matrix subMatrix(const Matrix& A, const Matrix& B) {
    int n = static_cast<int>(A.size());
    Matrix C(n, vector<int>(n, 0));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            C[i][j] = A[i][j] - B[i][j];
    return C;
}

// Conventional O(n^3) Matrix Multiplication
Matrix conventionalMultiply(const Matrix& A, const Matrix& B) {
    int n = static_cast<int>(A.size());
    Matrix C(n, vector<int>(n, 0));
    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < n; ++k) {
            int aik = A[i][k];
            for (int j = 0; j < n; ++j) {
                C[i][j] += aik * B[k][j];
            }
        }
    }
    return C;
}

// Recursive Strassen's Matrix Multiplication (assumes power-of-2 dimension)
// Uses a base threshold of 16 (or 1 for pure academic recursion) configurable via parameter
Matrix strassenRecursive(const Matrix& A, const Matrix& B, int threshold = 16) {
    int n = static_cast<int>(A.size());
    if (n <= threshold) {
        return conventionalMultiply(A, B);
    }

    int k = n / 2;
    Matrix A11(k, vector<int>(k)), A12(k, vector<int>(k)),
           A21(k, vector<int>(k)), A22(k, vector<int>(k));
    Matrix B11(k, vector<int>(k)), B12(k, vector<int>(k)),
           B21(k, vector<int>(k)), B22(k, vector<int>(k));

    // Partition A and B into 4 quadrants each
    for (int i = 0; i < k; ++i) {
        for (int j = 0; j < k; ++j) {
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j + k];
            A21[i][j] = A[i + k][j];
            A22[i][j] = A[i + k][j + k];

            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j + k];
            B21[i][j] = B[i + k][j];
            B22[i][j] = B[i + k][j + k];
        }
    }

    // Compute Strassen's 7 products M1..M7
    Matrix M1 = strassenRecursive(addMatrix(A11, A22), addMatrix(B11, B22), threshold);
    Matrix M2 = strassenRecursive(addMatrix(A21, A22), B11, threshold);
    Matrix M3 = strassenRecursive(A11, subMatrix(B12, B22), threshold);
    Matrix M4 = strassenRecursive(A22, subMatrix(B21, B11), threshold);
    Matrix M5 = strassenRecursive(addMatrix(A11, A12), B22, threshold);
    Matrix M6 = strassenRecursive(subMatrix(A21, A11), addMatrix(B11, B12), threshold);
    Matrix M7 = strassenRecursive(subMatrix(A12, A22), addMatrix(B21, B22), threshold);

    // Combine into result quadrants C11, C12, C21, C22
    Matrix C11 = addMatrix(subMatrix(addMatrix(M1, M4), M5), M7);
    Matrix C12 = addMatrix(M3, M5);
    Matrix C21 = addMatrix(M2, M4);
    Matrix C22 = addMatrix(addMatrix(subMatrix(M1, M2), M3), M6);

    Matrix C(n, vector<int>(n, 0));
    for (int i = 0; i < k; ++i) {
        for (int j = 0; j < k; ++j) {
            C[i][j] = C11[i][j];
            C[i][j + k] = C12[i][j];
            C[i + k][j] = C21[i][j];
            C[i + k][j + k] = C22[i][j];
        }
    }
    return C;
}

// Wrapper that pads any n x n matrix to the next power of 2
Matrix strassenMultiply(const Matrix& A, const Matrix& B, int threshold = 16) {
    int n = static_cast<int>(A.size());
    if (n == 0) return {};
    int m = 1;
    while (m < n) m <<= 1;

    if (m == n) {
        return strassenRecursive(A, B, threshold);
    }

    Matrix Ap(m, vector<int>(m, 0));
    Matrix Bp(m, vector<int>(m, 0));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            Ap[i][j] = A[i][j];
            Bp[i][j] = B[i][j];
        }
    }
    Matrix Cp = strassenRecursive(Ap, Bp, threshold);
    Matrix C(n, vector<int>(n, 0));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            C[i][j] = Cp[i][j];
    return C;
}

bool matricesEqual(const Matrix& A, const Matrix& B) {
    if (A.size() != B.size()) return false;
    for (size_t i = 0; i < A.size(); ++i)
        if (A[i] != B[i]) return false;
    return true;
}

Matrix randomMatrix(int n, mt19937& rng) {
    uniform_int_distribution<int> dist(-9, 9);
    Matrix M(n, vector<int>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            M[i][j] = dist(rng);
    return M;
}

int main() {
    cout << "=== Strassen's Matrix Multiplication vs Conventional ===\n\n";

    // Test Case 1: Normal 2x2 matrix
    Matrix A1 = {{1, 3}, {7, 5}};
    Matrix B1 = {{6, 8}, {4, 2}};
    Matrix C1_strassen = strassenMultiply(A1, B1, 1);
    Matrix C1_conv = conventionalMultiply(A1, B1);
    cout << "[Test Case 1: Normal 2x2 Matrix]\n";
    printMatrix(A1, "A");
    printMatrix(B1, "B");
    printMatrix(C1_strassen, "Strassen Result");
    cout << "Matches Conventional: " << (matricesEqual(C1_strassen, C1_conv) ? "PASS" : "FAIL") << "\n\n";

    // Test Case 2: Boundary 1x1 matrix
    Matrix A2 = {{7}};
    Matrix B2 = {{-3}};
    Matrix C2_strassen = strassenMultiply(A2, B2, 1);
    Matrix C2_conv = conventionalMultiply(A2, B2);
    cout << "[Test Case 2: Boundary 1x1 Matrix]\n";
    printMatrix(C2_strassen, "Strassen Result");
    cout << "Matches Conventional: " << (matricesEqual(C2_strassen, C2_conv) ? "PASS" : "FAIL") << "\n\n";

    // Test Case 3: Special Case - Non-power-of-2 (3x3) with Identity & Zero elements
    Matrix A3 = {{2, -1, 4}, {0, 5, 3}, {1, 2, -2}};
    Matrix B3 = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}; // Identity
    Matrix C3_strassen = strassenMultiply(A3, B3, 1);
    Matrix C3_conv = conventionalMultiply(A3, B3);
    cout << "[Test Case 3: Special 3x3 Non-Power-of-2 (Identity)]\n";
    printMatrix(C3_strassen, "Strassen Result (A * I)");
    cout << "Matches Conventional: " << (matricesEqual(C3_strassen, C3_conv) ? "PASS" : "FAIL") << "\n\n";

    // Test Case 4: Normal 4x4 matrix
    Matrix A4 = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 1, 2, 3}, {4, 5, 6, 7}};
    Matrix B4 = {{2, 0, 1, 2}, {1, 3, 0, 1}, {0, 2, 4, 0}, {3, 1, 2, 1}};
    Matrix C4_strassen = strassenMultiply(A4, B4, 1);
    Matrix C4_conv = conventionalMultiply(A4, B4);
    cout << "[Test Case 4: 4x4 Matrix]\n";
    printMatrix(C4_strassen, "Strassen Result");
    cout << "Matches Conventional: " << (matricesEqual(C4_strassen, C4_conv) ? "PASS" : "FAIL") << "\n\n";

    // Benchmark across input sizes
    cout << "=== Performance Benchmark (ms) ===\n";
    cout << left << setw(10) << "Size(n)" << setw(18) << "Conventional(ms)" << setw(18) << "Strassen(ms)" << "Verified\n";
    mt19937 rng(42);
    vector<int> sizes = {16, 32, 64, 128, 256, 512};
    for (int n : sizes) {
        Matrix A = randomMatrix(n, rng);
        Matrix B = randomMatrix(n, rng);

        auto t1 = chrono::high_resolution_clock::now();
        Matrix C_conv = conventionalMultiply(A, B);
        auto t2 = chrono::high_resolution_clock::now();
        double ms_conv = chrono::duration<double, milli>(t2 - t1).count();

        auto t3 = chrono::high_resolution_clock::now();
        Matrix C_str = strassenMultiply(A, B, 32);
        auto t4 = chrono::high_resolution_clock::now();
        double ms_str = chrono::duration<double, milli>(t4 - t3).count();

        cout << left << setw(10) << n
             << setw(18) << fixed << setprecision(3) << ms_conv
             << setw(18) << fixed << setprecision(3) << ms_str
             << (matricesEqual(C_conv, C_str) ? "PASS" : "FAIL") << "\n";
    }
    return 0;
}
