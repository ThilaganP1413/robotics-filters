#pragma once
// ============================================================================
// YOUR Jacobians for the 2-D robot (Day 15). Used by the EKF (05), the EIF
// (04/eif_landmarks.cpp) and checked numerically in 05_ekf/ekf_landmarks.cpp.
//
// Motion   x_k = f(x, u) = [ px + v cosθ dt,  py + v sinθ dt,  θ + w dt ]
// Measure  z   = h(x)    = [ sqrt(dx² + dy²),  atan2(dy, dx) − θ ],
//          dx = lx − px,  dy = ly − py
// ============================================================================
#include <Eigen/Dense>

#include "common/robot2d_sim.hpp"

inline Pose to_pose(const Eigen::Vector3d& x) { return {x(0), x(1), x(2)}; }
inline Eigen::Vector3d to_vec(const Pose& p) { return {p.x, p.y, p.th}; }

// G = ∂f/∂x  (3x3), evaluated at the PREVIOUS state x and control (v, w).
inline Eigen::Matrix3d motion_jacobian_state(const Eigen::Vector3d& x, double v, double w, double dt) {
    Eigen::Matrix3d G = Eigen::Matrix3d::Identity();
    // TODO: only the entries involving θ are non-trivial.
    return G;
}

// V = ∂f/∂u  (3x2), u = [v, w]. Maps control noise into state noise:
//   Q = V M Vᵀ with M = diag(σv², σw²)
inline Eigen::Matrix<double, 3, 2> motion_jacobian_control(const Eigen::Vector3d& x, double v, double w, double dt) {
    Eigen::Matrix<double, 3, 2> V = Eigen::Matrix<double, 3, 2>::Zero();
    // TODO
    return V;
}

// H = ∂h/∂x  (2x3) for landmark lm. (You already did this on Day 6!)
inline Eigen::Matrix<double, 2, 3> measurement_jacobian(const Eigen::Vector3d& x, const Landmark& lm) {
    Eigen::Matrix<double, 2, 3> H = Eigen::Matrix<double, 2, 3>::Zero();
    // TODO
    return H;
}

// Expected measurement h(x) as a vector (given).
inline Eigen::Vector2d expected_measurement(const Eigen::Vector3d& x, const Landmark& lm) {
    double r, b;
    measurement_model(to_pose(x), lm, r, b);
    return {r, b};
}

// NEES for a 3-D pose (wraps the heading error). Given.
inline double pose_nees(const Eigen::Vector3d& est, const Eigen::Matrix3d& P, const Pose& truth) {
    Eigen::Vector3d e = est - to_vec(truth);
    e(2) = wrap_angle(e(2));
    return e.dot(P.ldlt().solve(e));
}

inline std::vector<double> robot2d_row(double t, const Pose& tr, const Eigen::Vector3d& m, const Eigen::Matrix3d& P,
                                       double nees) {
    return {t, tr.x, tr.y, tr.th, m(0), m(1), m(2), P(0, 0), P(0, 1), P(1, 1), P(2, 2), nees};
}
