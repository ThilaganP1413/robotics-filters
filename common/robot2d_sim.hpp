#pragma once
// ============================================================================
// 2-D ground robot simulator shared by EIF, EKF, UKF and MCL (Weeks 3).
// GIVEN, not an exercise: read it so you know exactly what the filter sees.
//
// State     x = [px, py, theta]        (theta = heading, rad)
// Control   u = [v, w]                 (forward speed m/s, turn rate rad/s)
//           measured by NOISY odometry
// Measure   z = [range, bearing] to landmarks with KNOWN ids
//
// Time convention for step k:
//   truth moves from k-1 to k using the TRUE (v, w);
//   the filter gets the NOISY (v_odom, w_odom) -> call predict();
//   if step.obs is non-empty                    -> call update() per landmark.
// ============================================================================
#include <cmath>
#include <string>
#include <vector>

#include "common/angles.hpp"
#include "common/csv.hpp"
#include "common/rng.hpp"

struct Pose { double x = 0, y = 0, th = 0; };
struct Landmark { double x, y; };
struct RangeBearing { int id; double r; double b; };

struct Robot2DConfig {
    double dt = 0.1;           // [s]
    double duration = 60.0;    // [s]
    double sigma_v = 0.10;     // odometry noise, speed [m/s]
    double sigma_w = 0.05;     // odometry noise, turn rate [rad/s]
    double sigma_r = 0.20;     // range noise [m]
    double sigma_b = 0.05;     // bearing noise [rad]  (~3 deg)
    double max_range = 10.0;   // landmarks farther than this are not seen
    int meas_every = 5;        // observe landmarks every N steps (2 Hz)
    Pose start{0.0, -8.0, 0.0};
    double kidnap_time = -1.0; // >0: teleport the robot at this time (MCL test)
    Pose kidnap_to{-6.0, 6.0, 1.5};
    unsigned seed = 1;
};

struct SimStep {
    double t;
    Pose truth;                    // true pose at time t
    double v_odom, w_odom;         // noisy control applied from t-dt to t
    std::vector<RangeBearing> obs; // noisy observations at time t (maybe empty)
};

inline std::vector<Landmark> default_landmarks() {
    return {{-10, -10}, {0, -12}, {10, -10}, {12, 0}, {10, 10}, {0, 12}, {-10, 10}, {-12, 0}, {0, 0}};
}

// Unicycle motion model x_k = f(x_{k-1}, u_k)  (simple Euler step).
// This is the f() whose Jacobians you derive for the EKF.
inline Pose motion_model(const Pose& p, double v, double w, double dt) {
    return {p.x + v * std::cos(p.th) * dt,
            p.y + v * std::sin(p.th) * dt,
            wrap_angle(p.th + w * dt)};
}

// Measurement model z = h(x, landmark) = [range, bearing].
inline void measurement_model(const Pose& p, const Landmark& lm, double& r, double& b) {
    const double dx = lm.x - p.x, dy = lm.y - p.y;
    r = std::sqrt(dx * dx + dy * dy);
    b = wrap_angle(std::atan2(dy, dx) - p.th);
}

inline std::vector<SimStep> simulate_robot2d(const Robot2DConfig& cfg, const std::vector<Landmark>& lms) {
    Rng rng(cfg.seed);
    std::vector<SimStep> steps;
    Pose p = cfg.start;
    bool kidnapped = false;
    const int n = static_cast<int>(cfg.duration / cfg.dt);
    for (int k = 1; k <= n; ++k) {
        const double t = k * cfg.dt;
        const double v = 1.0;
        const double w = 0.12 + 0.08 * std::sin(0.2 * t);
        p = motion_model(p, v, w, cfg.dt);
        if (cfg.kidnap_time > 0 && !kidnapped && t >= cfg.kidnap_time) {
            p = cfg.kidnap_to;  // the odometry does NOT report this jump
            kidnapped = true;
        }
        SimStep s{t, p, v + rng.normal(0, cfg.sigma_v), w + rng.normal(0, cfg.sigma_w), {}};
        if (k % cfg.meas_every == 0) {
            for (int id = 0; id < static_cast<int>(lms.size()); ++id) {
                double r, b;
                measurement_model(p, lms[id], r, b);
                if (r <= cfg.max_range)
                    s.obs.push_back({id, r + rng.normal(0, cfg.sigma_r), wrap_angle(b + rng.normal(0, cfg.sigma_b))});
            }
        }
        steps.push_back(s);
    }
    return steps;
}

inline void write_landmarks_csv(const std::string& path, const std::vector<Landmark>& lms) {
    CsvWriter csv(path, {"x", "y"});
    for (const auto& lm : lms) csv.row({lm.x, lm.y});
}

// Standard column set every 2-D robot filter writes, so tools/robot2d_plot.py
// and tools/compare_csv.py work for EIF, EKF, UKF and MCL alike.
inline std::vector<std::string> robot2d_csv_header() {
    return {"t", "x_true", "y_true", "th_true", "x_est", "y_est", "th_est",
            "var_x", "cov_xy", "var_y", "var_th", "nees"};
}
