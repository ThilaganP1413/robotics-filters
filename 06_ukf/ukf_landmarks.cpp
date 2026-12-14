// Days 18-19 — Unscented Kalman Filter on the same robot problem as the EKF.
// Read notes/18_ukf.md.
//
//   ./build/06_ukf_ukf_landmarks && python3 06_ukf/plot_ukf_vs_ekf.py
//
// No Jacobians! Instead push 2n+1 "sigma points" through the nonlinear f / h
// and fit a Gaussian to where they land (the unscented transform).
#include <Eigen/Dense>
#include <cmath>
#include <cstdio>
#include <vector>

#include "05_ekf/robot_models.hpp"  // to_pose / to_vec / expected_measurement / pose_nees / robot2d_row
#include "common/angles.hpp"
#include "common/csv.hpp"
#include "common/robot2d_sim.hpp"

using Eigen::MatrixXd;
using Eigen::VectorXd;

struct SigmaPoints {
    std::vector<VectorXd> X;  // 2n+1 points
    std::vector<double> Wm;   // weights for the mean
    std::vector<double> Wc;   // weights for the covariance
};

// Van der Merwe scaled sigma points:
//   λ = α² (n + κ) − n
//   L = cholesky((n + λ) P)          (Eigen: P.llt().matrixL(), or YOUR Matrix::cholesky)
//   X0 = μ,  X_i = μ + L.col(i),  X_{n+i} = μ − L.col(i)        i = 0..n−1
//   Wm0 = λ/(n+λ),  Wc0 = Wm0 + (1 − α² + β),  Wm_i = Wc_i = 1 / (2(n+λ))
SigmaPoints make_sigma_points(const VectorXd& mu, const MatrixXd& P, double alpha, double beta, double kappa) {
    SigmaPoints s;
    // TODO
    return s;
}

// Weighted mean of sigma points where element `angle_idx` is an angle:
//   regular elements: Σ Wm_i X_i
//   angle element:    atan2( Σ Wm_i sin, Σ Wm_i cos )     (circular mean)
// Pass angle_idx = -1 if no element is an angle.
VectorXd weighted_mean(const std::vector<VectorXd>& X, const std::vector<double>& Wm, int angle_idx) {
    VectorXd m = VectorXd::Zero(X.empty() ? 0 : X[0].size());
    // TODO
    return m;
}

class UKF {
public:
    Eigen::Vector3d mu;
    Eigen::Matrix3d P;
    Eigen::Matrix2d M, R;
    double alpha = 0.5, beta = 2.0, kappa = 0.0;  // try alpha = 1e-3, 1; kappa = 3 - n

    UKF(const Robot2DConfig& c, const Pose& start) {
        mu = to_vec(start);
        P = Eigen::Vector3d(0.01, 0.01, 0.0025).asDiagonal();
        M = Eigen::Vector2d(c.sigma_v * c.sigma_v, c.sigma_w * c.sigma_w).asDiagonal();
        R = Eigen::Vector2d(c.sigma_r * c.sigma_r, c.sigma_b * c.sigma_b).asDiagonal();
    }

    // PREDICT with an AUGMENTED state (no Jacobians at all):
    //   x_a = [px, py, θ, n_v, n_w]   (n = 5)
    //   P_a = blockdiag(P, M)
    //   for each sigma point: Y_i = motion_model(X_i[0..2], v + X_i[3], w + X_i[4], dt)
    //   mu = weighted_mean(Y, Wm, 2)
    //   P  = Σ Wc_i (Y_i − mu)(Y_i − mu)ᵀ    (wrap the θ difference!)
    void predict(double v, double w, double dt) {
        // TODO
    }

    // UPDATE:
    //   sigma points of (mu, P)              (n = 3)
    //   Z_i = expected_measurement(X_i, lm)
    //   ẑ   = weighted_mean(Z, Wm, 1)        (bearing is index 1)
    //   S   = Σ Wc (Z_i − ẑ)(Z_i − ẑ)ᵀ + R   (wrap bearing diffs)
    //   Pxz = Σ Wc (X_i − mu)(Z_i − ẑ)ᵀ      (wrap θ and bearing diffs)
    //   K = Pxz S⁻¹,  mu += K (z − ẑ) (wrap),  P −= K S Kᵀ
    void update(const RangeBearing& z, const Landmark& lm) {
        // TODO
    }
};

int main() {
    Robot2DConfig cfg;
    // Make the problem MORE nonlinear to see a UKF advantage: e.g.
    //   cfg.sigma_w = 0.15; cfg.meas_every = 20;
    const auto lms = default_landmarks();
    const auto sim = simulate_robot2d(cfg, lms);
    write_landmarks_csv("out/landmarks.csv", lms);

    UKF ukf(cfg, cfg.start);
    CsvWriter csv("out/06_ukf.csv", robot2d_csv_header());
    double nees_sum = 0, se_pos = 0;
    for (const auto& s : sim) {
        ukf.predict(s.v_odom, s.w_odom, cfg.dt);
        for (const auto& z : s.obs) ukf.update(z, lms[z.id]);
        const double nees = pose_nees(ukf.mu, ukf.P, s.truth);
        nees_sum += nees;
        se_pos += std::pow(ukf.mu(0) - s.truth.x, 2) + std::pow(ukf.mu(1) - s.truth.y, 2);
        csv.row(robot2d_row(s.t, s.truth, ukf.mu, ukf.P, nees));
    }
    std::printf("position RMSE = %.3f m,  mean NEES = %.2f (expect ~3)\n",
                std::sqrt(se_pos / sim.size()), nees_sum / sim.size());

    // Experiments:
    //  1. Unit test: sigma points of (mu, P) must reproduce mu and P exactly
    //     through the IDENTITY function. Write that test first!
    //  2. "UKF on a linear model == KF": run it on the CV model from 03_kf.
    //  3. Use the SAME cfg changes for EKF and UKF, compare RMSE and NEES.
    return 0;
}
