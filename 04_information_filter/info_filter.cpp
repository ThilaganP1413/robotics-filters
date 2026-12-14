// Day 13 — Information Filter (the KF in "canonical" / information form).
// Read notes/13_information_filter.md. Same CV problem as 03_kf.
//
//   ./build/04_information_filter_info_filter
//   python3 tools/compare_csv.py out/03_kf_cv_eigen.csv out/04_if.csv --cols px_est py_est vx_est vy_est var_px
//   python3 04_information_filter/plot_if.py
//
// Moment form:      (x, P)
// Information form: Ω = P⁻¹  (information matrix),   ξ = P⁻¹ x  (information vector)
//
// Update (THE reason this filter exists — measurements simply ADD):
//   Ω = Ω⁻ + Hᵀ R⁻¹ H
//   ξ = ξ⁻ + Hᵀ R⁻¹ z
// Predict (the expensive side):
//   Ω⁻ = (F Ω⁻¹ Fᵀ + Q)⁻¹
//   ξ⁻ = Ω⁻ F Ω⁻¹ ξ
#include <Eigen/Dense>
#include <cstdio>
#include <vector>

#include "03_kf/cv_sim.hpp"
#include "common/csv.hpp"
#include "common/rng.hpp"

using Vec4 = Eigen::Vector4d;
using Mat4 = Eigen::Matrix4d;
using Vec2 = Eigen::Vector2d;
using Mat2 = Eigen::Matrix2d;
using Mat24 = Eigen::Matrix<double, 2, 4>;

class InformationFilterCV {
public:
    Mat4 Omega = Mat4::Identity() / 100.0;  // = P⁻¹ with P = 100 I (matches the KF start)
    Vec4 xi = Vec4::Zero();
    Mat4 F = Mat4::Identity(), Q = Mat4::Zero();

    InformationFilterCV(double dt, double sigma_a) {
        // TODO: F and Q (copy from your KF)
    }

    void init(double px, double py) {
        // TODO: xi = Omega * [px, py, 0, 0]
    }

    void predict() {
        // TODO
    }

    // One sensor with its own H, R. Call it several times per step to fuse
    // several sensors: that's just repeated addition.
    void update(const Vec2& z, const Mat24& H, const Mat2& R) {
        // TODO
    }

    // Recover moment form when you need an estimate (costs an inversion!).
    Vec4 mean() const { return Omega.ldlt().solve(xi); }
    Mat4 cov() const { return Omega.inverse(); }
};

int main() {
    CvConfig cfg;
    auto sim = simulate_cv(cfg);

    Mat24 H = Mat24::Zero();
    H(0, 0) = 1.0;
    H(1, 1) = 1.0;
    const Mat2 R = Mat2::Identity() * cfg.sigma_z * cfg.sigma_z;

    // Part 1: one sensor -> must MATCH out/03_kf_cv_eigen.csv.
    InformationFilterCV inf(cfg.dt, cfg.sigma_a);
    inf.init(sim[0].zx, sim[0].zy);
    CsvWriter csv("out/04_if.csv", cv_csv_header());
    for (const auto& s : sim) {
        inf.predict();
        inf.update(Vec2(s.zx, s.zy), H, R);
        const Vec4 m = inf.mean();
        const Mat4 P = inf.cov();
        const Vec4 e = m - Vec4(s.px, s.py, s.vx, s.vy);
        csv.row({s.t, s.px, s.py, s.vx, s.vy, s.zx, s.zy, m(0), m(1), m(2), m(3),
                 P(0, 0), P(1, 1), P(2, 2), P(3, 3), e.dot(inf.Omega * e), 0.0});
    }

    // Part 2: fuse THREE position sensors of different quality every step.
    // Sensor noise std: 2 m, 4 m, 1 m. Compare the final position std with
    // part 1. Predict it by hand first: information adds, so
    //   1/σ² = 1/2² + 1/4² + 1/1²  (per measurement, ignoring the prior).
    Rng rng(99);
    const double sig[3] = {2.0, 4.0, 1.0};
    InformationFilterCV fused(cfg.dt, cfg.sigma_a);
    fused.init(sim[0].zx, sim[0].zy);
    CsvWriter csv2("out/04_if_fused.csv", cv_csv_header());
    for (const auto& s : sim) {
        fused.predict();
        for (double sg : sig) {
            const Vec2 z(s.px + rng.normal(0, sg), s.py + rng.normal(0, sg));
            fused.update(z, H, Mat2::Identity() * sg * sg);
        }
        const Vec4 m = fused.mean();
        const Mat4 P = fused.cov();
        const Vec4 e = m - Vec4(s.px, s.py, s.vx, s.vy);
        csv2.row({s.t, s.px, s.py, s.vx, s.vy, s.zx, s.zy, m(0), m(1), m(2), m(3),
                  P(0, 0), P(1, 1), P(2, 2), P(3, 3), e.dot(fused.Omega * e), 0.0});
    }
    std::printf("Wrote out/04_if.csv and out/04_if_fused.csv\n");
    return 0;
}
