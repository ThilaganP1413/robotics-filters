// Day 5 — Multivariate Gaussian, covariance, linear transforms, Cholesky.
// Uses YOUR Matrix class. Read notes/05_multivariate_gaussian.md.
//
//   ./build/00_math_day05_mvn && python3 00_math/plot_day05_mvn.py
//
// Key facts you verify here:
//  (1) If z ~ N(0, I) and L*Lᵀ = Σ, then x = μ + L z ~ N(μ, Σ).   <- sampling
//  (2) If x ~ N(μ, Σ) then y = A x ~ N(Aμ, A Σ Aᵀ).               <- KF predict!
#include <cmath>
#include <cstdio>
#include <vector>

#include "common/angles.hpp"
#include "common/csv.hpp"
#include "common/matrix.hpp"
#include "common/rng.hpp"

// Sample covariance of 2-D points (N x 2 data as two vectors).
// cov = 1/(N-1) * sum (p - mean)(p - mean)ᵀ   -> 2x2 Matrix
Matrix sample_covariance(const std::vector<double>& xs, const std::vector<double>& ys) {
    Matrix C(2, 2);
    // TODO
    return C;
}

int main() {
    Rng rng(5);
    [[maybe_unused]] const int N = 5000;
    Matrix mu = Matrix::column({1.0, 2.0});
    Matrix Sigma = {{4.0, 2.4}, {2.4, 2.0}};  // correlation = 2.4/sqrt(4*2) ≈ 0.85

    // Exercise 1: sample x = mu + L z with L = Sigma.cholesky(), z = two
    // independent rng.normal() values. Store in xs, ys.
    std::vector<double> xs, ys;
    Matrix L = Sigma.cholesky();
    // TODO

    // Exercise 2: estimate the sample covariance; should be close to Sigma.
    sample_covariance(xs, ys).print("sample covariance (expect ~Sigma)");
    Sigma.print("Sigma");

    // Exercise 3: linear transform. A rotates by 30 deg and stretches x by 2.
    // Transform every sample: y = A x. Compare its sample covariance with
    // A Sigma Aᵀ (and its mean with A mu).
    const double a = deg2rad(30);
    Matrix A = Matrix{{2.0, 0.0}, {0.0, 1.0}} * Matrix{{std::cos(a), -std::sin(a)}, {std::sin(a), std::cos(a)}};
    std::vector<double> txs, tys;
    // TODO: fill txs, tys with A * [x; y]
    sample_covariance(txs, tys).print("transformed sample covariance");
    (A * Sigma * A.transpose()).print("A Sigma A^T (expect the same)");

    // Exercise 4: k-sigma ellipses of Sigma. Points mu + k * L * [cos t; sin t].
    // (Why does that work? The unit circle is the 1-sigma "ellipse" of z.)
    CsvWriter samples("out/day05_samples.csv", {"x", "y", "tx", "ty"});
    for (size_t i = 0; i < xs.size(); ++i)
        samples.row({xs[i], ys[i], i < txs.size() ? txs[i] : 0.0, i < tys.size() ? tys[i] : 0.0});
    CsvWriter ell("out/day05_ellipse.csv", {"k", "x", "y"});
    for (int k = 1; k <= 3; ++k) {
        for (int i = 0; i <= 100; ++i) {
            [[maybe_unused]] double t = 2 * kPi * i / 100.0;
            // TODO: compute point p = mu + k * L * [cos t; sin t]
            Matrix p = mu;
            ell.row({double(k), p(0, 0), p(1, 0)});
        }
    }
    std::printf("Also count: what fraction of samples falls inside the 1/2/3-sigma ellipse?\n"
                "(Mahalanobis distance d^2 = (x-mu)^T Sigma^-1 (x-mu); expect 39%%, 86%%, 99%% in 2-D)\n");
    return 0;
}
