#pragma once
// ============================================================================
// Constant-velocity (CV) target in 2-D, shared by the KF (03) and IF (04).
// GIVEN. The truth is generated with EXACTLY the model the KF assumes:
//
//   state x = [px, py, vx, vy]ᵀ
//   x_k = F x_{k-1} + G a_k,     a_k ~ N(0, sigma_a² I₂)  (random acceleration)
//   z_k = H x_k + v_k,           v_k ~ N(0, sigma_z² I₂)  (position only)
//
//   F = [1 0 dt 0 ; 0 1 0 dt ; 0 0 1 0 ; 0 0 0 1]
//   G = [dt²/2 0 ; 0 dt²/2 ; dt 0 ; 0 dt]
//   so the process noise covariance is  Q = G Gᵀ sigma_a²
//
// Because model == truth, a correct KF must be CONSISTENT (NEES test).
// ============================================================================
#include <string>
#include <vector>

#include "common/rng.hpp"

struct CvConfig {
    double dt = 0.1;
    double duration = 30.0;
    double sigma_a = 0.5;   // random acceleration std [m/s²]
    double sigma_z = 2.0;   // position measurement std [m]
    unsigned seed = 11;
};

struct CvStep {
    double t;
    double px, py, vx, vy;  // truth
    double zx, zy;          // noisy position measurement
};

inline std::vector<CvStep> simulate_cv(const CvConfig& c) {
    Rng rng(c.seed);
    std::vector<CvStep> out;
    double px = 0, py = 0, vx = 1.0, vy = 0.5;
    const int n = static_cast<int>(c.duration / c.dt);
    const double dt = c.dt;
    for (int k = 1; k <= n; ++k) {
        const double ax = rng.normal(0, c.sigma_a), ay = rng.normal(0, c.sigma_a);
        px += vx * dt + 0.5 * dt * dt * ax;
        py += vy * dt + 0.5 * dt * dt * ay;
        vx += dt * ax;
        vy += dt * ay;
        out.push_back({k * dt, px, py, vx, vy, px + rng.normal(0, c.sigma_z), py + rng.normal(0, c.sigma_z)});
    }
    return out;
}

// Same columns for the own-Matrix KF, the Eigen KF and the information filter,
// so tools/compare_csv.py can check them against each other.
inline std::vector<std::string> cv_csv_header() {
    return {"t", "px_true", "py_true", "vx_true", "vy_true", "zx", "zy",
            "px_est", "py_est", "vx_est", "vy_est",
            "var_px", "var_py", "var_vx", "var_vy", "nees", "nis"};
}
