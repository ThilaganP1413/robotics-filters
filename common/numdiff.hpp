#pragma once
// ============================================================================
// Numerical Jacobian (Day 6). Used later to CHECK your hand-derived EKF
// Jacobians: if analytic and numeric differ by more than ~1e-6, the analytic
// one is wrong.
// ============================================================================
#include <Eigen/Dense>
#include <functional>

using VecFn = std::function<Eigen::VectorXd(const Eigen::VectorXd&)>;

// J is m x n where m = size of f(x), n = size of x.
// Central difference, column by column:
//   J.col(j) = ( f(x + eps*e_j) - f(x - eps*e_j) ) / (2*eps)
// where e_j is the j-th unit vector.
// Careful later: if an output is an ANGLE, the difference must be wrapped
// to [-pi, pi] (see common/angles.hpp), or you get a huge bogus entry near ±pi.
inline Eigen::MatrixXd numerical_jacobian(const VecFn& f, const Eigen::VectorXd& x, double eps = 1e-6) {
    const Eigen::VectorXd fx = f(x);
    Eigen::MatrixXd J = Eigen::MatrixXd::Zero(fx.size(), x.size());
    // TODO (Day 6)
    return J;
}
