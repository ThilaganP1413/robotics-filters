// Day 4 (and Day 5 for Cholesky) — unit tests for YOUR common/matrix.hpp.
// Nothing to write here at first: implement the TODOs in common/matrix.hpp
// until every line prints PASS. Then add a few tests of your own at the end.
//
//   ./build/00_math_day04_matrix_test
#include <Eigen/Dense>
#include <cstdio>

#include "common/matrix.hpp"
#include "common/rng.hpp"

static int g_fail = 0;
static void check(const char* name, bool ok) {
    std::printf("[%s] %s\n", ok ? "PASS" : "FAIL", name);
    if (!ok) ++g_fail;
}

static Eigen::MatrixXd to_eigen(const Matrix& A) {
    Eigen::MatrixXd E(A.rows(), A.cols());
    for (size_t r = 0; r < A.rows(); ++r)
        for (size_t c = 0; c < A.cols(); ++c) E(r, c) = A(r, c);
    return E;
}
static double diff(const Matrix& A, const Eigen::MatrixXd& E) { return (to_eigen(A) - E).cwiseAbs().maxCoeff(); }

static Matrix random_matrix(Rng& rng, size_t r, size_t c) {
    Matrix A(r, c);
    for (size_t i = 0; i < r; ++i)
        for (size_t j = 0; j < c; ++j) A(i, j) = rng.uniform(-2, 2);
    return A;
}

int main() {
    const double tol = 1e-10;
    Matrix A = {{1, 2}, {3, 4}};
    Matrix B = {{5, 6}, {7, 8}};

    // --- hand-checkable small cases ---------------------------------------
    check("identity(3)(1,1)==1 and (0,1)==0", Matrix::identity(3)(1, 1) == 1.0 && Matrix::identity(3)(0, 1) == 0.0);
    check("A + B", (A + B).max_abs_diff(Matrix{{6, 8}, {10, 12}}) < tol);
    check("A - B", (A - B).max_abs_diff(Matrix{{-4, -4}, {-4, -4}}) < tol);
    check("A * B", (A * B).max_abs_diff(Matrix{{19, 22}, {43, 50}}) < tol);
    check("A * 2", (A * 2.0).max_abs_diff(Matrix{{2, 4}, {6, 8}}) < tol);
    check("A^T", A.transpose().max_abs_diff(Matrix{{1, 3}, {2, 4}}) < tol);
    check("det(A) == -2", std::fabs(A.determinant() + 2.0) < tol);
    check("A^-1", A.inverse().max_abs_diff(Matrix{{-2, 1}, {1.5, -0.5}}) < tol);

    Matrix rect = {{1, 2, 3}, {4, 5, 6}};
    check("(2x3)^T is 3x2", rect.transpose().rows() == 3 && rect.transpose().cols() == 2);
    check("(2x3)*(3x2) is 2x2", (rect * rect.transpose()).rows() == 2);

    // --- algebraic identities on random matrices ----------------------------
    Rng rng(4);
    Matrix X = random_matrix(rng, 4, 4), Y = random_matrix(rng, 4, 4);
    check("(XY)^T == Y^T X^T", (X * Y).transpose().max_abs_diff(Y.transpose() * X.transpose()) < tol);
    check("X * X^-1 == I", (X * X.inverse()).max_abs_diff(Matrix::identity(4)) < 1e-9);
    check("X^-1 * X == I", (X.inverse() * X).max_abs_diff(Matrix::identity(4)) < 1e-9);

    // --- agree with Eigen ----------------------------------------------------
    Matrix Z = random_matrix(rng, 5, 5);
    check("product matches Eigen", diff(X * Y, to_eigen(X) * to_eigen(Y)) < tol);
    check("inverse matches Eigen (5x5)", diff(Z.inverse(), to_eigen(Z).inverse()) < 1e-9);
    check("determinant matches Eigen", std::fabs(Z.determinant() - to_eigen(Z).determinant()) < 1e-9);

    // --- pivoting: this matrix has a 0 in the top-left corner ----------------
    Matrix P = {{0, 1}, {1, 0}};
    bool pivot_ok = false;
    try { pivot_ok = P.inverse().max_abs_diff(P) < tol; } catch (...) {}
    check("inverse needs pivoting ({{0,1},{1,0}})", pivot_ok);

    // --- singular matrix must throw ------------------------------------------
    bool threw = false;
    try { Matrix{{1, 2}, {2, 4}}.inverse(); } catch (const std::exception&) { threw = true; }
    check("singular inverse throws", threw);

    // --- Day 5: Cholesky ------------------------------------------------------
    Matrix S = X * X.transpose() + Matrix::identity(4);  // symmetric positive definite
    Matrix L;
    try { L = S.cholesky(); } catch (...) { L = Matrix(4, 4); }
    check("[Day5] L * L^T == S", (L * L.transpose()).max_abs_diff(S) < 1e-9);
    check("[Day5] L is lower triangular", L(0, 1) == 0.0 && L(0, 3) == 0.0 && L(2, 3) == 0.0);
    check("[Day5] cholesky matches Eigen LLT", diff(L, to_eigen(S).llt().matrixL().toDenseMatrix()) < 1e-9);

    // TODO: add your own tests here (e.g. 1x1 matrices, (A+B)^T == A^T + B^T).

    std::printf("\n%s (%d failing)\n", g_fail ? "NOT DONE YET" : "ALL PASS", g_fail);
    return g_fail ? 1 : 0;
}
