// Days 15-16 — Extended Kalman Filter: 2-D robot, odometry + range-bearing
// to known landmarks. Read notes/15_ekf.md.
//
//   ./build/05_ekf_ekf_landmarks && python3 05_ekf/plot_ekf.py
//
// EKF = KF where F, H are replaced by Jacobians evaluated at the current estimate:
//   predict:  μ = f(μ, u)                      Σ = G Σ Gᵀ + V M Vᵀ
//   update:   y = z − h(μ)   (WRAP bearing!)   H = ∂h/∂x at μ
//             S = H Σ Hᵀ + R,  K = Σ Hᵀ S⁻¹,  μ = μ + K y (WRAP θ),  Σ = Joseph form
#include <Eigen/Dense>
#include <cmath>
#include <cstdio>
#include <iostream>

#include "05_ekf/robot_models.hpp"
#include "common/csv.hpp"
#include "common/numdiff.hpp"
#include "common/robot2d_sim.hpp"

class EKF {
public:
    Eigen::Vector3d mu;
    Eigen::Matrix3d Sigma;
    Eigen::Matrix2d M;  // control noise  diag(σv², σw²)
    Eigen::Matrix2d R;  // measurement noise diag(σr², σb²)

    EKF(const Robot2DConfig& c, const Pose& start) {
        mu = to_vec(start);
        Sigma = Eigen::Vector3d(0.1, 0.1, 0.05).asDiagonal();  // roughly known start
        Sigma = Sigma.cwiseProduct(Sigma);
        M = Eigen::Vector2d(c.sigma_v * c.sigma_v, c.sigma_w * c.sigma_w).asDiagonal();
        R = Eigen::Vector2d(c.sigma_r * c.sigma_r, c.sigma_b * c.sigma_b).asDiagonal();
    }

    void predict(double v, double w, double dt) {
        // TODO: compute G and V at the OLD mu first, then move mu with
        // motion_model(), then propagate Sigma.
    }

    void update(const RangeBearing& z, const Landmark& lm) {
        // TODO
    }
};

// Check YOUR Jacobians against numerical ones (Day 6 tool). Given.
static void check_jacobians() {
    const Eigen::Vector3d x(1.0, -2.0, 0.7);
    const double v = 1.0, w = 0.3, dt = 0.1;
    const Landmark lm{4.0, 3.0};
    auto f_x = [&](const Eigen::VectorXd& s) -> Eigen::VectorXd { return to_vec(motion_model(to_pose(s), v, w, dt)); };
    auto f_u = [&](const Eigen::VectorXd& u) -> Eigen::VectorXd { return to_vec(motion_model(to_pose(x), u(0), u(1), dt)); };
    auto h_x = [&](const Eigen::VectorXd& s) -> Eigen::VectorXd { return expected_measurement(s, lm); };
    const double eG = (Eigen::MatrixXd(motion_jacobian_state(x, v, w, dt)) - numerical_jacobian(f_x, x)).cwiseAbs().maxCoeff();
    const double eV = (Eigen::MatrixXd(motion_jacobian_control(x, v, w, dt)) - numerical_jacobian(f_u, Eigen::Vector2d(v, w))).cwiseAbs().maxCoeff();
    const double eH = (Eigen::MatrixXd(measurement_jacobian(x, lm)) - numerical_jacobian(h_x, x)).cwiseAbs().maxCoeff();
    std::printf("Jacobian check (want < 1e-6):  G %.1e   V %.1e   H %.1e\n", eG, eV, eH);
}

int main() {
    check_jacobians();

    Robot2DConfig cfg;
    const auto lms = default_landmarks();
    const auto sim = simulate_robot2d(cfg, lms);
    write_landmarks_csv("out/landmarks.csv", lms);

    EKF ekf(cfg, cfg.start);
    CsvWriter csv("out/05_ekf.csv", robot2d_csv_header());
    double nees_sum = 0, se_pos = 0;
    for (const auto& s : sim) {
        ekf.predict(s.v_odom, s.w_odom, cfg.dt);
        for (const auto& z : s.obs) ekf.update(z, lms[z.id]);
        const double nees = pose_nees(ekf.mu, ekf.Sigma, s.truth);
        nees_sum += nees;
        se_pos += std::pow(ekf.mu(0) - s.truth.x, 2) + std::pow(ekf.mu(1) - s.truth.y, 2);
        csv.row(robot2d_row(s.t, s.truth, ekf.mu, ekf.Sigma, nees));
    }
    std::printf("position RMSE = %.3f m,  mean NEES = %.2f (expect ~3)\n",
                std::sqrt(se_pos / sim.size()), nees_sum / sim.size());

    // Experiments:
    //  1. Skip the bearing wrap in update(). Find the moment it breaks.
    //  2. Turn off updates: dead reckoning. How fast does the ellipse grow?
    //  3. cfg.sigma_b = 0.3 (bad bearings) or cfg.meas_every = 50. Does NEES stay ~3?
    //     (EKF linearization error makes it overconfident when uncertainty is big.)
    //  4. "EKF on a linear model == KF": write f, h linear (e.g. the CV model),
    //     run this EKF code on it and compare with 03_kf via tools/compare_csv.py.
    return 0;
}
