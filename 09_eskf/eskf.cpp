// Days 25-27 — Error-State Kalman Filter: IMU (100 Hz) + GPS position (5 Hz).
// Read notes/25_eskf.md and Solà, "Quaternion kinematics for the ESKF", §5.
//
//   ./build/09_eskf_eskf && python3 09_eskf/plot_eskf.py
//
// NOMINAL state (big, nonlinear, integrated directly, no noise):
//   p, v (world), q (body->world), a_b, ω_b (IMU biases)          16 numbers
// ERROR state (small, ~linear, Gaussian, what the KF actually estimates):
//   δx = [δp, δv, δθ, δa_b, δω_b]                                 15 numbers
//   index:  δp 0-2 | δv 3-5 | δθ 6-8 | δa_b 9-11 | δω_b 12-14
//   δθ is a 3-vector LOCAL rotation error: q_true = q ⊗ Exp(δθ)
//
// Loop:  every IMU sample -> predict();   every GPS fix -> update_position()
#include <Eigen/Dense>
#include <cmath>
#include <cstdio>

#include "09_eskf/eskf_sim.hpp"
#include "common/csv.hpp"

using Vec3 = Eigen::Vector3d;
using Mat3 = Eigen::Matrix3d;
using Quat = Eigen::Quaterniond;
using Mat15 = Eigen::Matrix<double, 15, 15>;
using Vec15 = Eigen::Matrix<double, 15, 1>;

// [v]x : skew-symmetric matrix so that skew(a) * b == a.cross(b). Given.
inline Mat3 skew(const Vec3& v) {
    Mat3 S;
    S << 0, -v.z(), v.y(), v.z(), 0, -v.x(), -v.y(), v.x(), 0;
    return S;
}

// Rotation vector -> quaternion (you wrote this on Day 22: port it to Eigen).
inline Quat quat_exp(const Vec3& phi) {
    // TODO
    return Quat::Identity();
}

struct Nominal {
    Vec3 p = Vec3::Zero(), v = Vec3::Zero();
    Quat q = Quat::Identity();
    Vec3 ba = Vec3::Zero(), bg = Vec3::Zero();
};

class ESKF {
public:
    Nominal x;
    Mat15 P = Mat15::Zero();
    Vec3 g{0, 0, -9.81};
    // Noise (from the sim config; per-sample std for white noise, per-sqrt(s) for walks)
    double acc_noise, gyro_noise, acc_walk, gyro_walk;

    explicit ESKF(const EskfSimConfig& c)
        : acc_noise(c.acc_noise), gyro_noise(c.gyro_noise), acc_walk(c.acc_walk), gyro_walk(c.gyro_walk) {
        Eigen::Matrix<double, 15, 1> sd;
        sd << 1, 1, 1,  0.5, 0.5, 0.5,  0.05, 0.05, 0.05,  0.2, 0.2, 0.2,  0.02, 0.02, 0.02;
        P = sd.cwiseProduct(sd).asDiagonal();
    }

    // ---- PREDICT --------------------------------------------------------
    // 1. Nominal (no noise), with a = R(q) (acc − ba) + g, ω = gyro − bg:
    //      p ← p + v dt + ½ a dt²
    //      v ← v + a dt
    //      q ← q ⊗ Exp(ω dt)        (normalize!)
    //      ba, bg unchanged
    //    Compute R = q.toRotationMatrix() BEFORE updating q.
    // 2. Error-state transition (Solà eq. 270), R and inputs at the OLD state:
    //      Fx = I(15) plus the blocks
    //        (δp, δv)   =  I dt
    //        (δv, δθ)   = −R [acc − ba]x dt
    //        (δv, δa_b) = −R dt
    //        (δθ, δθ)   =  Exp(ω dt)ᵀ  (as a rotation matrix: R(ω dt)ᵀ)
    //        (δθ, δω_b) = −I dt
    //    Noise:  Fi (15x12) = [0; I; I; I; I] (rows 3..14),
    //            Qi = blockdiag( (acc_noise dt)² I,  (gyro_noise dt)² I,
    //                             acc_walk² dt I,     gyro_walk² dt I )
    //      P ← Fx P Fxᵀ + Fi Qi Fiᵀ
    void predict(const Vec3& acc, const Vec3& gyro, double dt) {
        // TODO
    }

    // ---- UPDATE with a GPS position ----------------------------------------
    //   y = z − p                  (nominal position)
    //   H = [I₃ 0 0 0 0]  (3x15)   (true position = p + δp, so ∂/∂δx is that)
    //   S = H P Hᵀ + R,  K = P Hᵀ S⁻¹,  δx = K y
    //   P ← (I − K H) P (I − K H)ᵀ + K R Kᵀ          (Joseph)
    //   inject(δx);  reset();
    void update_position(const Vec3& z, double sigma) {
        // TODO
    }

    // Fold the error into the nominal state:
    //   p += δp, v += δv, q ← q ⊗ Exp(δθ) (normalize), ba += δa_b, bg += δω_b
    void inject(const Vec15& dx) {
        // TODO
    }

    // After injection the error mean is 0 again. Strictly, P ← G P Gᵀ with
    // G = blockdiag(I, I, I − [½ δθ]x, I, I). G ≈ I is a common simplification:
    // implement both and compare.
    void reset(const Vec15& dx) {
        // TODO (optional refinement)
    }
};

int main() {
    EskfSimConfig cfg;
    const auto sim = simulate_eskf(cfg);

    ESKF f(cfg);
    const EskfTruth t0 = eskf_initial_truth(cfg);
    f.x.p = t0.p + Vec3(0.5, -0.5, 0.3);  // start a bit wrong
    f.x.v = t0.v;
    f.x.q = t0.q;                         // biases start at 0: the filter must find them

    CsvWriter csv("out/09_eskf.csv",
                  {"t", "px_true", "py_true", "pz_true", "px_est", "py_est", "pz_est",
                   "vx_true", "vy_true", "vz_true", "vx_est", "vy_est", "vz_est",
                   "roll_true", "pitch_true", "yaw_true", "roll_est", "pitch_est", "yaw_est",
                   "bax_true", "bay_true", "baz_true", "bax_est", "bay_est", "baz_est",
                   "bgx_true", "bgy_true", "bgz_true", "bgx_est", "bgy_est", "bgz_est",
                   "sig_px", "sig_py", "sig_pz", "sig_vx", "sig_roll", "sig_pitch", "sig_yaw",
                   "qnorm", "has_gps", "gps_x", "gps_y", "gps_z"});
    for (const auto& s : sim) {
        f.predict(s.acc, s.gyro, cfg.dt);
        if (s.has_gps) f.update_position(s.gps, cfg.gps_sigma);

        const auto& T = s.truth;
        const Vec3 rt = quat_to_rpy(T.q), re = quat_to_rpy(f.x.q);
        auto sd = [&](int i) { return std::sqrt(std::max(0.0, f.P(i, i))); };
        csv.row({s.t, T.p.x(), T.p.y(), T.p.z(), f.x.p.x(), f.x.p.y(), f.x.p.z(),
                 T.v.x(), T.v.y(), T.v.z(), f.x.v.x(), f.x.v.y(), f.x.v.z(),
                 rt(0), rt(1), rt(2), re(0), re(1), re(2),
                 T.ba.x(), T.ba.y(), T.ba.z(), f.x.ba.x(), f.x.ba.y(), f.x.ba.z(),
                 T.bg.x(), T.bg.y(), T.bg.z(), f.x.bg.x(), f.x.bg.y(), f.x.bg.z(),
                 sd(0), sd(1), sd(2), sd(3), sd(6), sd(7), sd(8),
                 f.x.q.norm(), double(s.has_gps), s.gps.x(), s.gps.y(), s.gps.z()});
    }

    // Experiments:
    //  1. GPS outage 60-75 s: how fast does position drift? Which bias matters most?
    //  2. Yaw is weakly observable from position-only updates. When does sig_yaw shrink?
    //     (hint: only when the vehicle accelerates)
    //  3. Remove bias states (keep them 0): compare drift during the outage.
    //  4. Set gps_every = 100 (1 Hz) and gps_sigma = 3. Still consistent?
    std::printf("Wrote out/09_eskf.csv\n");
    return 0;
}
