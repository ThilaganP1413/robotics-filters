// Day 12 — The same CV Kalman filter, ported to Eigen.
// Read notes/12_kf_eigen_consistency.md.
//
//   ./build/03_kf_kf_cv_eigen && python3 03_kf/plot_kf.py out/03_kf_cv_eigen.csv
//   python3 tools/compare_csv.py out/03_kf_cv_own.csv out/03_kf_cv_eigen.csv   # must MATCH
//
// Eigen cheat-sheet:
//   Eigen::Matrix4d A = Eigen::Matrix4d::Identity();   A.transpose()   A.inverse()
//   Eigen::Matrix<double, 2, 4> H = Eigen::Matrix<double, 2, 4>::Zero();
//   Eigen::Vector2d z(1.0, 2.0);   H << 1, 0, 0, 0,  0, 1, 0, 0;   (comma initializer)
//   S.ldlt().solve(B) is better than S.inverse() * B  (faster, more stable)
#include <Eigen/Dense>
#include <cstdio>
#include <iostream>

#include "03_kf/cv_sim.hpp"
#include "common/csv.hpp"

using Vec4 = Eigen::Vector4d;
using Mat4 = Eigen::Matrix4d;
using Vec2 = Eigen::Vector2d;
using Mat2 = Eigen::Matrix2d;
using Mat24 = Eigen::Matrix<double, 2, 4>;
using Mat42 = Eigen::Matrix<double, 4, 2>;

class KalmanFilterCV {
public:
    Vec4 x = Vec4::Zero();
    Mat4 P = Mat4::Identity() * 100.0;
    Mat4 F = Mat4::Identity(), Q = Mat4::Zero();
    Mat24 H = Mat24::Zero();
    Mat2 R = Mat2::Zero();
    Mat42 K = Mat42::Zero();  // keep the last gain for the steady-state experiment
    double last_nis = 0.0;

    KalmanFilterCV(double dt, double sigma_a, double sigma_z) {
        // TODO: F, Q, H, R  (same as your own-Matrix version)
    }

    void init(double px, double py) { x << px, py, 0.0, 0.0; }

    void predict() {
        // TODO
    }

    void update(const Vec2& z) {
        // TODO. Use the Joseph form for P to stay symmetric & positive:
        //   P = (I - K H) P (I - K H)ᵀ + K R Kᵀ
        // (compare it with the short form: does the CSV change?)
    }

    double nees(const Vec4& x_true) const {
        // TODO
        return 0.0;
    }
};

int main() {
    CvConfig cfg;
    auto sim = simulate_cv(cfg);

    KalmanFilterCV kf(cfg.dt, cfg.sigma_a, cfg.sigma_z);
    kf.init(sim[0].zx, sim[0].zy);

    CsvWriter csv("out/03_kf_cv_eigen.csv", cv_csv_header());
    double nees_sum = 0.0, nis_sum = 0.0;
    for (const auto& s : sim) {
        kf.predict();
        kf.update(Vec2(s.zx, s.zy));
        const double nees = kf.nees(Vec4(s.px, s.py, s.vx, s.vy));
        nees_sum += nees;
        nis_sum += kf.last_nis;
        csv.row({s.t, s.px, s.py, s.vx, s.vy, s.zx, s.zy, kf.x(0), kf.x(1), kf.x(2), kf.x(3),
                 kf.P(0, 0), kf.P(1, 1), kf.P(2, 2), kf.P(3, 3), nees, kf.last_nis});
    }
    std::printf("average NEES = %.2f (expect ~4),  average NIS = %.2f (expect ~2)\n",
                nees_sum / sim.size(), nis_sum / sim.size());

    // ---------------------------------------------------------------------
    // Steady-state experiment: alpha-beta IS a steady-state KF.
    // After many steps K stops changing. For the x axis:
    //   alpha = K(0,0)  (position gain),   beta = K(2,0) * dt  (velocity gain)
    // TODO: print alpha and beta, plug them into your Day 9 AlphaBeta on the
    // same measurements, and compare outputs with this KF (late in the run).
    // ---------------------------------------------------------------------
    std::cout << "final K =\n" << kf.K << "\n";
    return 0;
}
