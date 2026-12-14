#pragma once
// ============================================================================
// 3-D IMU + GPS simulator for the ESKF (Days 25-27). GIVEN.
// Same frame conventions as 08_attitude/imu_sim.hpp:
//   world z UP, g_world = (0, 0, −9.81), q rotates body -> world.
//
// Sample k covers the interval [t_{k-1}, t_k]:
//   acc_k, gyro_k : IMU readings taken at t_{k-1}  -> use them to propagate
//                   the filter from t_{k-1} to t_k
//   truth         : true state at t_k
//   gps           : noisy position at t_k (if has_gps)
//
//   acc  = q⁻¹ (a_world − g_world) + b_a + n_a        (n_a ~ N(0, acc_noise²) per sample)
//   gyro = ω_body + b_g + n_g                          (n_g ~ N(0, gyro_noise²) per sample)
//   b_a, b_g perform random walks (std *_walk · sqrt(dt) per sample)
// ============================================================================
#include <Eigen/Dense>
#include <Eigen/Geometry>
#include <cmath>
#include <string>
#include <vector>

#include "08_attitude/imu_sim.hpp"  // quat_to_rpy
#include "common/rng.hpp"

struct EskfSimConfig {
    double dt = 0.01;            // IMU 100 Hz
    double duration = 120.0;
    int gps_every = 20;          // GPS 5 Hz
    double gps_sigma = 0.5;      // [m]
    double outage_start = 60.0;  // no GPS in [outage_start, outage_end)
    double outage_end = 75.0;
    double acc_noise = 0.05;     // [m/s²] per sample
    double gyro_noise = 0.005;   // [rad/s] per sample
    double acc_walk = 1e-3;      // [m/s² / sqrt(s)]
    double gyro_walk = 1e-4;     // [rad/s / sqrt(s)]
    Eigen::Vector3d acc_bias0{0.10, -0.05, 0.08};
    Eigen::Vector3d gyro_bias0{0.010, -0.008, 0.005};
    unsigned seed = 31;
};

struct EskfTruth {
    Eigen::Vector3d p, v;
    Eigen::Quaterniond q;
    Eigen::Vector3d ba, bg;
};

struct EskfSample {
    double t;
    Eigen::Vector3d acc, gyro;
    EskfTruth truth;
    bool has_gps;
    Eigen::Vector3d gps;
};

// Figure-8 with altitude wobble (analytic p, v, a).
inline void eskf_trajectory(double t, Eigen::Vector3d& p, Eigen::Vector3d& v, Eigen::Vector3d& a) {
    const double w = 2.0 * M_PI / 40.0;
    p << 10 * std::sin(w * t), 5 * std::sin(2 * w * t), 1.0 * std::sin(w * t);
    v << 10 * w * std::cos(w * t), 10 * w * std::cos(2 * w * t), w * std::cos(w * t);
    a << -10 * w * w * std::sin(w * t), -20 * w * w * std::sin(2 * w * t), -w * w * std::sin(w * t);
}

inline Eigen::Vector3d eskf_body_rate(double t) {
    return {0.3 * std::sin(0.4 * t), 0.2 * std::sin(0.5 * t + 1.0), 0.25 * std::sin(0.2 * t)};
}

inline EskfTruth eskf_initial_truth(const EskfSimConfig& c) {
    EskfTruth s;
    Eigen::Vector3d a;
    eskf_trajectory(0.0, s.p, s.v, a);
    s.q = Eigen::Quaterniond::Identity();
    s.ba = c.acc_bias0;
    s.bg = c.gyro_bias0;
    return s;
}

inline std::vector<EskfSample> simulate_eskf(const EskfSimConfig& c) {
    Rng rng(c.seed);
    auto noise3 = [&](double s) { return Eigen::Vector3d(rng.normal(0, s), rng.normal(0, s), rng.normal(0, s)); };
    const Eigen::Vector3d g(0, 0, -9.81);
    std::vector<EskfSample> out;
    EskfTruth s = eskf_initial_truth(c);
    const int n = static_cast<int>(c.duration / c.dt);
    for (int k = 1; k <= n; ++k) {
        const double t_prev = (k - 1) * c.dt, t = k * c.dt;
        Eigen::Vector3d p_prev, v_prev, a_prev;
        eskf_trajectory(t_prev, p_prev, v_prev, a_prev);
        const Eigen::Vector3d w_prev = eskf_body_rate(t_prev);

        EskfSample smp;
        smp.t = t;
        smp.acc = s.q.conjugate() * (a_prev - g) + s.ba + noise3(c.acc_noise);
        smp.gyro = w_prev + s.bg + noise3(c.gyro_noise);

        // advance truth to t
        Eigen::Vector3d a_now;
        eskf_trajectory(t, s.p, s.v, a_now);
        const double ang = w_prev.norm() * c.dt;
        if (ang > 0) s.q = (s.q * Eigen::Quaterniond(Eigen::AngleAxisd(ang, w_prev.normalized()))).normalized();
        s.ba += noise3(c.acc_walk * std::sqrt(c.dt));
        s.bg += noise3(c.gyro_walk * std::sqrt(c.dt));
        smp.truth = s;

        smp.has_gps = (k % c.gps_every == 0) && !(t >= c.outage_start && t < c.outage_end);
        smp.gps = smp.has_gps ? Eigen::Vector3d(s.p + noise3(c.gps_sigma)) : Eigen::Vector3d::Zero();
        out.push_back(smp);
    }
    return out;
}
