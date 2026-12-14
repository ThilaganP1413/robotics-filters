// Day 6 — Derivatives, Taylor series, Jacobians.
// Read notes/06_calculus_jacobian.md. YOU fill in the TODOs here and in
// common/numdiff.hpp. First taste of Eigen (you'll use it from Day 12 on).
//
//   ./build/00_math_day06_jacobian && python3 00_math/plot_day06_jacobian.py
#include <Eigen/Dense>
#include <cmath>
#include <cstdio>
#include <iostream>

#include "common/angles.hpp"
#include "common/csv.hpp"
#include "common/numdiff.hpp"

// Exercise 1: Taylor approximations of f(x) = sin(x) around x0 = 0.5:
//   1st order: f(x0) + f'(x0)(x-x0)
//   2nd order: + f''(x0)/2 (x-x0)^2
// Write {x, f, taylor1, taylor2} for x in [-1, 2]. Linearization (EKF!) is
// just the 1st-order Taylor approximation: good near x0, bad far away.
double taylor1(double x, double x0) { /* TODO */ return 0.0; }
double taylor2(double x, double x0) { /* TODO */ return 0.0; }

// Exercise 2: polar -> Cartesian.  f(r, phi) = [r cos phi, r sin phi]
Eigen::VectorXd polar_to_cart(const Eigen::VectorXd& p) {
    Eigen::VectorXd out(2);
    out << p(0) * std::cos(p(1)), p(0) * std::sin(p(1));
    return out;
}
// Analytic Jacobian (2x2): rows = outputs, columns = inputs (r, phi).
Eigen::MatrixXd polar_to_cart_jacobian(const Eigen::VectorXd& p) {
    Eigen::MatrixXd J = Eigen::MatrixXd::Zero(2, 2);
    // TODO
    return J;
}

// Exercise 3: the EKF measurement model from Week 3 (range & bearing from
// robot pose x = [px, py, th] to a landmark at (lx, ly)):
//   h(x) = [ sqrt(dx^2 + dy^2),  atan2(dy, dx) - th ],  dx = lx - px, dy = ly - py
const double LX = 4.0, LY = 3.0;
Eigen::VectorXd range_bearing(const Eigen::VectorXd& x) {
    const double dx = LX - x(0), dy = LY - x(1);
    Eigen::VectorXd z(2);
    z << std::sqrt(dx * dx + dy * dy), wrap_angle(std::atan2(dy, dx) - x(2));
    return z;
}
// Analytic Jacobian (2x3). Hint: with q = dx^2 + dy^2,
//   d range / d px = -dx / sqrt(q),   d bearing / d px = dy / q, ...
Eigen::MatrixXd range_bearing_jacobian(const Eigen::VectorXd& x) {
    Eigen::MatrixXd H = Eigen::MatrixXd::Zero(2, 3);
    // TODO
    return H;
}

int main() {
    {
        CsvWriter csv("out/day06_taylor.csv", {"x", "f", "taylor1", "taylor2"});
        for (double x = -1.0; x <= 2.0; x += 0.01) csv.row({x, std::sin(x), taylor1(x, 0.5), taylor2(x, 0.5)});
    }

    Eigen::VectorXd p(2);
    p << 2.0, 0.7;
    Eigen::MatrixXd Ja = polar_to_cart_jacobian(p), Jn = numerical_jacobian(polar_to_cart, p);
    std::printf("polar->cart  analytic vs numeric  max|diff| = %.2e  (want < 1e-6)\n", (Ja - Jn).cwiseAbs().maxCoeff());
    std::printf("  analytic all zeros? %s\n", Ja.isZero() ? "yes -> TODO" : "no");

    Eigen::VectorXd x(3);
    x << 1.0, -1.0, 0.3;
    Eigen::MatrixXd Ha = range_bearing_jacobian(x), Hn = numerical_jacobian(range_bearing, x);
    std::cout << "range-bearing analytic H =\n" << Ha << "\nnumeric H =\n" << Hn << "\n";
    std::printf("max|diff| = %.2e  (want < 1e-6)\n", (Ha - Hn).cwiseAbs().maxCoeff());
    return 0;
}
