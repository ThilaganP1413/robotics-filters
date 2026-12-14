// Day 17 — Extended Information Filter on the EKF robot problem.
// Do this AFTER 05_ekf works. Read notes/17_eif.md.
// Reuses YOUR Jacobians from 05_ekf/robot_models.hpp.
//
//   ./build/04_information_filter_eif_landmarks
//   python3 tools/compare_csv.py out/05_ekf.csv out/04_eif.csv --cols x_est y_est th_est --tol 1e-6
//   python3 05_ekf/plot_ekf.py out/04_eif.csv
//
// EIF keeps (Ω, ξ). It needs μ = Ω⁻¹ ξ to linearize, so it recovers μ each step.
//   predict:  μ = Ω⁻¹ ξ;  G, V at μ;  Ω = (G Ω⁻¹ Gᵀ + V M Vᵀ)⁻¹;  ξ = Ω f(μ, u)
//   update:   μ = Ω⁻¹ ξ;  H at μ;
//             Ω = Ω + Hᵀ R⁻¹ H
//             ξ = ξ + Hᵀ R⁻¹ ( y + H μ ),  y = z − h(μ) with WRAPPED bearing
// (the "y + H μ" form avoids wrapping trouble with a raw z − h(μ) + H μ)
#include <Eigen/Dense>
#include <cmath>
#include <cstdio>

#include "05_ekf/robot_models.hpp"
#include "common/csv.hpp"
#include "common/robot2d_sim.hpp"

class EIF {
public:
    Eigen::Matrix3d Omega;
    Eigen::Vector3d xi;
    Eigen::Matrix2d M, R;

    EIF(const Robot2DConfig& c, const Pose& start) {
        Eigen::Vector3d sd(0.1, 0.1, 0.05);
        Omega = sd.cwiseProduct(sd).cwiseInverse().asDiagonal();
        xi = Omega * to_vec(start);
        M = Eigen::Vector2d(c.sigma_v * c.sigma_v, c.sigma_w * c.sigma_w).asDiagonal();
        R = Eigen::Vector2d(c.sigma_r * c.sigma_r, c.sigma_b * c.sigma_b).asDiagonal();
    }

    Eigen::Vector3d mean() const { return Omega.ldlt().solve(xi); }
    Eigen::Matrix3d cov() const { return Omega.inverse(); }

    void predict(double v, double w, double dt) {
        // TODO
    }

    void update(const RangeBearing& z, const Landmark& lm) {
        // TODO
    }
};

int main() {
    Robot2DConfig cfg;
    const auto lms = default_landmarks();
    const auto sim = simulate_robot2d(cfg, lms);
    write_landmarks_csv("out/landmarks.csv", lms);

    EIF eif(cfg, cfg.start);
    CsvWriter csv("out/04_eif.csv", robot2d_csv_header());
    for (const auto& s : sim) {
        eif.predict(s.v_odom, s.w_odom, cfg.dt);
        for (const auto& z : s.obs) eif.update(z, lms[z.id]);
        const Eigen::Vector3d m = eif.mean();
        const Eigen::Matrix3d P = eif.cov();
        csv.row(robot2d_row(s.t, s.truth, m, P, pose_nees(m, P, s.truth)));
    }
    std::printf("Wrote out/04_eif.csv  (should match out/05_ekf.csv to ~1e-9 or better)\n");
    return 0;
}
