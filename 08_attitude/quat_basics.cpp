// Day 22 — Rotations & quaternions from scratch. Read notes/22_rotations.md.
// Implement YOUR Quat struct; every test compares against Eigen.
//
//   ./build/08_attitude_quat_basics
#include <Eigen/Geometry>
#include <cmath>
#include <cstdio>

#include "common/angles.hpp"

struct Quat {
    double w = 1, x = 0, y = 0, z = 0;

    // Hamilton product p ⊗ q:
    //   w = pw qw − pv·qv,   v = pw qv + qw pv + pv × qv
    Quat operator*(const Quat& q) const {
        // TODO
        return *this;
    }
    Quat conj() const { /* TODO */ return *this; }
    double norm() const { /* TODO */ return 1.0; }
    Quat normalized() const { /* TODO */ return *this; }

    // Rotate v: v' = q ⊗ (0, v) ⊗ q*
    Eigen::Vector3d rotate(const Eigen::Vector3d& v) const {
        // TODO
        return v;
    }

    // q = (cos(θ/2), sin(θ/2) * axis)       axis must be unit length
    static Quat from_axis_angle(const Eigen::Vector3d& axis, double angle) {
        // TODO
        return {};
    }

    // Exponential map: rotation vector φ (axis * angle) -> quaternion.
    // Handle tiny |φ| (use q ≈ (1, φ/2) then normalize).
    static Quat exp(const Eigen::Vector3d& phi) {
        // TODO
        return {};
    }

    // 3x3 rotation matrix R(q) such that R v == rotate(v).
    Eigen::Matrix3d to_matrix() const {
        // TODO
        return Eigen::Matrix3d::Identity();
    }

    // ZYX Euler angles (roll, pitch, yaw).
    Eigen::Vector3d to_rpy() const {
        // TODO
        return Eigen::Vector3d::Zero();
    }
};

// Gyro integration over dt with body rate w:  q_{k+1} = q_k ⊗ exp(w dt)
Quat integrate(const Quat& q, const Eigen::Vector3d& w, double dt) {
    // TODO
    return q;
}

static int g_fail = 0;
static void check(const char* name, double err, double tol = 1e-9) {
    std::printf("[%s] %-40s err %.2e\n", err < tol ? "PASS" : "FAIL", name, err);
    if (!(err < tol)) ++g_fail;
}
static Eigen::Quaterniond E(const Quat& q) { return Eigen::Quaterniond(q.w, q.x, q.y, q.z); }

int main() {
    const Eigen::Vector3d ax1 = Eigen::Vector3d(1, 2, 3).normalized(), ax2 = Eigen::Vector3d(-1, 0.5, 2).normalized();
    const Quat p = Quat::from_axis_angle(ax1, 0.7), q = Quat::from_axis_angle(ax2, -1.3);
    const Eigen::Quaterniond ep(Eigen::AngleAxisd(0.7, ax1)), eq(Eigen::AngleAxisd(-1.3, ax2));
    const Eigen::Vector3d v(0.3, -1.0, 2.0);

    check("from_axis_angle", (E(p).coeffs() - ep.coeffs()).norm());
    check("product p*q", (E(p * q).coeffs() - (ep * eq).coeffs()).norm());
    check("product is NOT commutative", 1.0 / (1e-12 + (E(p * q).coeffs() - E(q * p).coeffs()).norm()), 1e3);
    check("conj * q = identity", (E(p.conj() * p).coeffs() - Eigen::Quaterniond::Identity().coeffs()).norm());
    check("rotate", (p.rotate(v) - ep * v).norm());
    check("to_matrix", (p.to_matrix() - ep.toRotationMatrix()).norm());
    check("exp(axis*angle) == from_axis_angle", (E(Quat::exp(ax1 * 0.7)).coeffs() - ep.coeffs()).norm());
    check("exp(tiny) ok", (E(Quat::exp(Eigen::Vector3d(1e-12, 0, 0))).coeffs() - Eigen::Quaterniond::Identity().coeffs()).norm());

    const double r = 0.3, pi = -0.4, y = 2.0;
    const Eigen::Quaterniond erpy = Eigen::AngleAxisd(y, Eigen::Vector3d::UnitZ()) *
                                    Eigen::AngleAxisd(pi, Eigen::Vector3d::UnitY()) *
                                    Eigen::AngleAxisd(r, Eigen::Vector3d::UnitX());
    Quat qr{erpy.w(), erpy.x(), erpy.y(), erpy.z()};
    check("to_rpy (ZYX)", (qr.to_rpy() - Eigen::Vector3d(r, pi, y)).norm());

    // Constant rate for 1 s in 100 steps == one rotation by w*1s.
    Quat qi;
    const Eigen::Vector3d w(0.2, -0.5, 1.0);
    for (int k = 0; k < 100; ++k) qi = integrate(qi, w, 0.01);
    check("integrate constant rate", (E(qi).coeffs() - Eigen::Quaterniond(Eigen::AngleAxisd(w.norm(), w.normalized())).coeffs()).norm(), 1e-9);

    // Gimbal lock exercise: set pitch = 90 deg. Show two different (roll, yaw)
    // pairs give the SAME rotation. TODO: print them.

    std::printf("\n%s (%d failing)\n", g_fail ? "NOT DONE YET" : "ALL PASS", g_fail);
    return g_fail ? 1 : 0;
}
