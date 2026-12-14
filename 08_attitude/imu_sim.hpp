#pragma once
// ============================================================================
// IMU simulator for the attitude filters (Days 23-24). GIVEN.
//
// Conventions (write these on a sticky note!):
//   World frame: x = north, y = west, z = UP  (right-handed).
//   Quaternion q (w, x, y, z) rotates BODY -> WORLD:   v_world = q * v_body
//   so a world vector seen in the body is            v_body  = q⁻¹ * v_world
//   Euler angles: ZYX (yaw ψ about z, then pitch θ about y, then roll φ about x).
//
// Sensors (body frame):
//   gyro  = ω_body + bias + noise                          [rad/s]
//   accel = q⁻¹ * (a_world − g_world) + noise,  g_world = (0, 0, −9.81)
//           -> at rest it reads (0, 0, +9.81) when level ("specific force")
//   mag   = q⁻¹ * m_world + noise,  m_world = unit vector, north & 60° dip down
// ============================================================================
#include <Eigen/Dense>
#include <Eigen/Geometry>
#include <cmath>
#include <string>
#include <vector>

#include "common/rng.hpp"

struct ImuConfig {
    double dt = 0.01;               // 100 Hz
    double duration = 60.0;
    double gyro_noise = 0.01;       // [rad/s] per sample
    Eigen::Vector3d gyro_bias{0.02, -0.015, 0.01};  // [rad/s]  ~1 deg/s, nasty
    double accel_noise = 0.05;      // [m/s²]
    double mag_noise = 0.01;        // [unit]
    double gravity = 9.81;
    double dip_deg = 60.0;          // magnetic inclination
    bool linear_accel_burst = true; // add 3 m/s² of real acceleration for 20 s < t < 24 s
    unsigned seed = 21;
};

struct ImuSample {
    double t;
    Eigen::Quaterniond q_true;
    Eigen::Vector3d w_true, gyro, acc, mag;
};

// ZYX Euler (roll, pitch, yaw) from a body->world quaternion.
inline Eigen::Vector3d quat_to_rpy(const Eigen::Quaterniond& q) {
    const double w = q.w(), x = q.x(), y = q.y(), z = q.z();
    const double roll = std::atan2(2 * (w * x + y * z), 1 - 2 * (x * x + y * y));
    const double s = std::max(-1.0, std::min(1.0, 2 * (w * y - z * x)));
    const double pitch = std::asin(s);
    const double yaw = std::atan2(2 * (w * z + x * y), 1 - 2 * (y * y + z * z));
    return {roll, pitch, yaw};
}

inline Eigen::Vector3d mag_world(double dip_deg) {
    const double d = dip_deg * M_PI / 180.0;
    return {std::cos(d), 0.0, -std::sin(d)};
}

inline std::vector<ImuSample> simulate_imu(const ImuConfig& c) {
    Rng rng(c.seed);
    std::vector<ImuSample> out;
    Eigen::Quaterniond q = Eigen::Quaterniond::Identity();
    const Eigen::Vector3d g(0, 0, -c.gravity), m = mag_world(c.dip_deg);
    const int n = static_cast<int>(c.duration / c.dt);
    for (int k = 1; k <= n; ++k) {
        const double t = k * c.dt;
        // Body rates: gentle wobble in roll/pitch, slow turning in yaw.
        const Eigen::Vector3d w(0.6 * std::sin(0.5 * t), 0.4 * std::sin(0.7 * t + 1.0), 0.3 * std::sin(0.3 * t));
        const double ang = w.norm() * c.dt;
        if (ang > 0) q = (q * Eigen::Quaterniond(Eigen::AngleAxisd(ang, w.normalized()))).normalized();

        Eigen::Vector3d a_world = Eigen::Vector3d::Zero();
        if (c.linear_accel_burst && t > 20.0 && t < 24.0) a_world = Eigen::Vector3d(3.0, 0.0, 0.0);

        auto noise3 = [&](double s) { return Eigen::Vector3d(rng.normal(0, s), rng.normal(0, s), rng.normal(0, s)); };
        ImuSample smp;
        smp.t = t;
        smp.q_true = q;
        smp.w_true = w;
        smp.gyro = w + c.gyro_bias + noise3(c.gyro_noise);
        smp.acc = q.conjugate() * (a_world - g) + noise3(c.accel_noise);
        smp.mag = q.conjugate() * m + noise3(c.mag_noise);
        out.push_back(smp);
    }
    return out;
}

// Standard columns for all attitude filters (plot_attitude.py relies on them).
inline std::vector<std::string> attitude_csv_header() {
    return {"t", "roll_true", "pitch_true", "yaw_true", "roll_est", "pitch_est", "yaw_est",
            "bgx_est", "bgy_est", "bgz_est"};
}
