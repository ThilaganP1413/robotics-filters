// Day 23 — Complementary filter for roll & pitch (+ optional mag yaw).
// Read notes/23_complementary.md.
//
//   ./build/08_attitude_complementary && python3 08_attitude/plot_attitude.py out/08_complementary.csv
//
// Gyro: smooth, but integrates bias into DRIFT (bad at low frequency).
// Accel: noisy & disturbed by real acceleration, but no drift (good at low freq).
// Blend:  angle = a * (angle + gyro_rate * dt) + (1 - a) * accel_angle
#include <cmath>
#include <cstdio>

#include "08_attitude/imu_sim.hpp"
#include "common/csv.hpp"

// Roll/pitch from the accelerometer alone (assumes it measures only gravity):
//   roll  = atan2(ay, az)
//   pitch = atan2(-ax, sqrt(ay² + az²))
void accel_roll_pitch(const Eigen::Vector3d& a, double& roll, double& pitch) {
    roll = pitch = 0.0;
    // TODO
}

// Euler-angle rates from body rates (ZYX):
//   roll_dot  = p + sin(roll) tan(pitch) q + cos(roll) tan(pitch) r
//   pitch_dot =     cos(roll) q            − sin(roll) r
//   yaw_dot   = (sin(roll) q + cos(roll) r) / cos(pitch)
Eigen::Vector3d euler_rates(double roll, double pitch, const Eigen::Vector3d& w) {
    // TODO
    return Eigen::Vector3d::Zero();
}

// Optional: tilt-compensated magnetometer heading.
// Rotate mag into the level frame using roll/pitch, then yaw = atan2(-my_level, mx_level)
// ... careful: with our m_world = (cos dip, 0, -sin dip) "north" is +x. Derive it!
double mag_yaw(const Eigen::Vector3d& m, double roll, double pitch) {
    // TODO (optional)
    return 0.0;
}

int main() {
    ImuConfig cfg;
    const auto imu = simulate_imu(cfg);
    const double tau = 1.0;                             // time constant [s]: try 0.1, 1, 10
    [[maybe_unused]] const double a = tau / (tau + cfg.dt);            // blend factor

    double roll = 0, pitch = 0, yaw = 0;                // complementary
    double roll_g = 0, pitch_g = 0, yaw_g = 0;          // gyro only (to see drift)
    auto header = attitude_csv_header();
    for (auto h : {"roll_acc", "pitch_acc", "roll_gyro", "pitch_gyro", "yaw_gyro"}) header.push_back(h);
    CsvWriter csv("out/08_complementary.csv", header);

    for (const auto& s : imu) {
        double roll_a, pitch_a;
        accel_roll_pitch(s.acc, roll_a, pitch_a);

        const Eigen::Vector3d dg = euler_rates(roll_g, pitch_g, s.gyro);
        roll_g += dg(0) * cfg.dt;
        pitch_g += dg(1) * cfg.dt;
        yaw_g += dg(2) * cfg.dt;

        // TODO: complementary update of roll, pitch (and yaw with mag_yaw if done).
        // Watch out when blending yaw near ±pi: blend the wrapped difference.

        const Eigen::Vector3d rpy = quat_to_rpy(s.q_true);
        csv.row({s.t, rpy(0), rpy(1), rpy(2), roll, pitch, yaw, 0, 0, 0, roll_a, pitch_a, roll_g, pitch_g, yaw_g});
    }
    std::printf("Wrote out/08_complementary.csv\n");
    return 0;
}
