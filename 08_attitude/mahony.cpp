// Day 24 — Mahony filter (nonlinear complementary filter on SO(3)).
// Read notes/24_mahony_madgwick.md.
//
//   ./build/08_attitude_mahony && python3 08_attitude/plot_attitude.py out/08_mahony.csv out/08_madgwick.csv
//
// Algorithm (one step):
//   â = acc / |acc|                       measured gravity direction (body, "up")
//   v̂ = q⁻¹ * (0, 0, 1)                   predicted "up" in body from current q
//   e = â × v̂                             rotation error (body frame)
//   (with mag: also m̂ normalized, b = reference field built from q*m̂ (keep
//    horizontal norm and vertical part), ŵ = q⁻¹*b, e += m̂ × ŵ)
//   integral += Ki * e * dt               -> estimates (minus) the gyro bias
//   ω = gyro + Kp * e + integral          corrected rate
//   q = q ⊗ exp(ω dt), normalize
#include <cmath>
#include <cstdio>

#include "08_attitude/imu_sim.hpp"
#include "common/csv.hpp"

class Mahony {
public:
    Eigen::Quaterniond q = Eigen::Quaterniond::Identity();
    Eigen::Vector3d integral = Eigen::Vector3d::Zero();
    double kp, ki;
    bool use_mag;

    Mahony(double kp_, double ki_, bool use_mag_) : kp(kp_), ki(ki_), use_mag(use_mag_) {}

    void update(const Eigen::Vector3d& gyro, const Eigen::Vector3d& acc, const Eigen::Vector3d& mag, double dt) {
        // TODO
    }

    // The integral term converges to −bias. Return the bias estimate.
    Eigen::Vector3d bias() const { return -integral; }
};

int main() {
    ImuConfig cfg;
    const auto imu = simulate_imu(cfg);
    Mahony f(1.0, 0.05, true);  // try kp 0.5..5, ki 0..0.5, use_mag false (yaw drifts!)

    CsvWriter csv("out/08_mahony.csv", attitude_csv_header());
    for (const auto& s : imu) {
        f.update(s.gyro, s.acc, s.mag, cfg.dt);
        const Eigen::Vector3d t = quat_to_rpy(s.q_true), e = quat_to_rpy(f.q);
        const Eigen::Vector3d b = f.bias();
        csv.row({s.t, t(0), t(1), t(2), e(0), e(1), e(2), b(0), b(1), b(2)});
    }
    std::printf("true gyro bias = (%.4f, %.4f, %.4f)\n", cfg.gyro_bias(0), cfg.gyro_bias(1), cfg.gyro_bias(2));
    return 0;
}
