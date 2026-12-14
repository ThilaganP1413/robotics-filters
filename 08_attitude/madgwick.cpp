// Day 24 — Madgwick filter (gradient-descent orientation filter).
// Read notes/24_mahony_madgwick.md.
//
//   ./build/08_attitude_madgwick && python3 08_attitude/plot_attitude.py out/08_mahony.csv out/08_madgwick.csv
//
// Idea: find q that makes predicted gravity match the accelerometer by taking
// ONE gradient-descent step per sample, fused with gyro integration.
//
// With q = (w, x, y, z) body->world, predicted "up" in body is  q⁻¹ * (0,0,1):
//   f(q) = [ 2(xz − wy)        − ax ]
//          [ 2(wx + yz)        − ay ]      (â = normalized accel)
//          [ 1 − 2(x² + y²)    − az ]
//   J = ∂f/∂(w, x, y, z)   (3x4)   <- derive it! check it with numerical_jacobian.
//   ∇ = Jᵀ f,   step = ∇ / |∇|
//   q̇ = ½ q ⊗ (0, gyro) − β · step
//   q = normalize(q + q̇ dt)
// (Magnetometer version adds 3 more rows with the earth-field reference b;
//  optional — see Madgwick's report, section 3.3.)
#include <cmath>
#include <cstdio>

#include "08_attitude/imu_sim.hpp"
#include "common/csv.hpp"
#include "common/numdiff.hpp"

// Objective f(q) above, as a function of q packed in a 4-vector (w, x, y, z).
Eigen::Vector3d gravity_objective(const Eigen::Vector4d& q, const Eigen::Vector3d& a_hat) {
    // TODO
    return Eigen::Vector3d::Zero();
}

Eigen::Matrix<double, 3, 4> gravity_jacobian(const Eigen::Vector4d& q) {
    // TODO
    return Eigen::Matrix<double, 3, 4>::Zero();
}

class Madgwick {
public:
    Eigen::Quaterniond q = Eigen::Quaterniond::Identity();
    double beta;  // ≈ sqrt(3/4) * gyro error [rad/s]; try 0.01 .. 0.5
    explicit Madgwick(double b) : beta(b) {}

    void update(const Eigen::Vector3d& gyro, const Eigen::Vector3d& acc, const Eigen::Vector3d& mag, double dt) {
        // TODO (IMU-only version: acc + gyro)
    }
};

int main() {
    // Check your Jacobian first:
    {
        const Eigen::Vector4d q = Eigen::Vector4d(0.9, 0.1, -0.3, 0.2).normalized();
        const Eigen::Vector3d a(0.1, 0.2, 0.97);
        auto fq = [&](const Eigen::VectorXd& x) -> Eigen::VectorXd { return gravity_objective(Eigen::Vector4d(x), a); };
        const double err = (Eigen::MatrixXd(gravity_jacobian(q)) - numerical_jacobian(fq, q)).cwiseAbs().maxCoeff();
        std::printf("Madgwick Jacobian check: %.2e (want < 1e-6)\n", err);
    }

    ImuConfig cfg;
    const auto imu = simulate_imu(cfg);
    Madgwick f(0.1);

    CsvWriter csv("out/08_madgwick.csv", attitude_csv_header());
    for (const auto& s : imu) {
        f.update(s.gyro, s.acc, s.mag, cfg.dt);
        const Eigen::Vector3d t = quat_to_rpy(s.q_true), e = quat_to_rpy(f.q);
        csv.row({s.t, t(0), t(1), t(2), e(0), e(1), e(2), 0, 0, 0});
    }
    // Note: the basic Madgwick has no bias estimation (the paper's version
    // adds gyro-bias compensation). Compare its yaw (IMU-only) with Mahony+mag.
    std::printf("Wrote out/08_madgwick.csv\n");
    return 0;
}
