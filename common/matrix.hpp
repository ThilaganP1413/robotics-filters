#pragma once
// ============================================================================
// YOUR tiny matrix class (Day 4, Cholesky on Day 5).
// Storage is row-major: element (r, c) lives at data_[r * cols_ + c].
// Constructors, element access, size checks and print() are given.
// Every function marked TODO currently returns a zero matrix: implement it,
// then run ./build/00_math_day04_matrix_test until every line says PASS.
// ============================================================================
#include <cmath>
#include <cstdio>
#include <initializer_list>
#include <stdexcept>
#include <string>
#include <vector>

class Matrix {
public:
    Matrix() = default;
    Matrix(size_t rows, size_t cols, double fill = 0.0)
        : rows_(rows), cols_(cols), data_(rows * cols, fill) {}

    // Matrix A = {{1, 2}, {3, 4}};
    Matrix(std::initializer_list<std::initializer_list<double>> init) {
        rows_ = init.size();
        cols_ = rows_ ? init.begin()->size() : 0;
        for (const auto& row : init) {
            if (row.size() != cols_) throw std::invalid_argument("Matrix: ragged initializer");
            data_.insert(data_.end(), row.begin(), row.end());
        }
    }

    // Column vector: Matrix v = Matrix::column({1, 2, 3});  -> 3x1
    static Matrix column(std::initializer_list<double> v) {
        Matrix m(v.size(), 1);
        size_t i = 0;
        for (double x : v) m(i++, 0) = x;
        return m;
    }

    // n x n identity.  TODO (Day 4): put 1.0 on the diagonal.
    static Matrix identity(size_t n) {
        Matrix I(n, n);
        // TODO
        return I;
    }

    size_t rows() const { return rows_; }
    size_t cols() const { return cols_; }
    double& operator()(size_t r, size_t c) { return data_[r * cols_ + c]; }
    double operator()(size_t r, size_t c) const { return data_[r * cols_ + c]; }

    // ---------------------------------------------------------------- Day 4
    // C = A + B   (element by element; sizes must match)
    Matrix operator+(const Matrix& B) const {
        require_same_size(B, "+");
        Matrix C(rows_, cols_);
        // TODO
        return C;
    }

    // C = A - B
    Matrix operator-(const Matrix& B) const {
        require_same_size(B, "-");
        Matrix C(rows_, cols_);
        // TODO
        return C;
    }

    // C = A * B   (A is n x m, B is m x p, C is n x p)
    // C(i, j) = sum over k of A(i, k) * B(k, j)
    Matrix operator*(const Matrix& B) const {
        if (cols_ != B.rows_) throw std::invalid_argument("Matrix *: inner dimensions differ");
        Matrix C(rows_, B.cols_);
        // TODO: three nested loops
        return C;
    }

    // C = A * s   (scale every element)
    Matrix operator*(double s) const {
        Matrix C(rows_, cols_);
        // TODO
        return C;
    }

    // Aᵀ: element (r, c) moves to (c, r). Note the result is cols_ x rows_.
    Matrix transpose() const {
        Matrix T(cols_, rows_);
        // TODO
        return T;
    }

    // A⁻¹ by Gauss-Jordan elimination with partial pivoting:
    //  1. Build the augmented matrix [A | I]   (n x 2n).
    //  2. For each column c: pick the row (>= c) with the largest |value| in
    //     column c (the pivot), swap it into row c, divide row c by the pivot,
    //     then subtract multiples of row c from every OTHER row to zero column c.
    //  3. The right half is now A⁻¹.
    // Throw std::runtime_error if the pivot is ~0 (singular matrix).
    Matrix inverse() const {
        require_square("inverse");
        Matrix inv(rows_, cols_);
        // TODO
        return inv;
    }

    // det(A): easiest via the same elimination (product of pivots, with a sign
    // flip for every row swap). 2x2 check: det = a*d - b*c.
    double determinant() const {
        require_square("determinant");
        // TODO
        return 0.0;
    }

    // ---------------------------------------------------------------- Day 5
    // Cholesky: for symmetric positive-definite A, find lower-triangular L
    // with L * Lᵀ = A.
    //   L(j, j) = sqrt( A(j, j) - sum_{k<j} L(j, k)^2 )
    //   L(i, j) = ( A(i, j) - sum_{k<j} L(i, k) * L(j, k) ) / L(j, j)   for i > j
    // Throw if the value under the sqrt is <= 0 (A not positive definite).
    Matrix cholesky() const {
        require_square("cholesky");
        Matrix L(rows_, cols_);
        // TODO
        return L;
    }

    // ---------------------------------------------------------------- given
    double max_abs_diff(const Matrix& B) const {
        require_same_size(B, "max_abs_diff");
        double m = 0.0;
        for (size_t i = 0; i < data_.size(); ++i) m = std::max(m, std::fabs(data_[i] - B.data_[i]));
        return m;
    }

    void print(const std::string& name = "") const {
        if (!name.empty()) std::printf("%s (%zux%zu) =\n", name.c_str(), rows_, cols_);
        for (size_t r = 0; r < rows_; ++r) {
            std::printf("  [");
            for (size_t c = 0; c < cols_; ++c) std::printf(" %10.5f", (*this)(r, c));
            std::printf(" ]\n");
        }
    }

private:
    void require_same_size(const Matrix& B, const char* op) const {
        if (rows_ != B.rows_ || cols_ != B.cols_)
            throw std::invalid_argument(std::string("Matrix ") + op + ": size mismatch");
    }
    void require_square(const char* op) const {
        if (rows_ != cols_) throw std::invalid_argument(std::string("Matrix ") + op + ": not square");
    }

    size_t rows_ = 0, cols_ = 0;
    std::vector<double> data_;
};

inline Matrix operator*(double s, const Matrix& A) { return A * s; }
