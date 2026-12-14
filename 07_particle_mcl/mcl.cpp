// Days 20-21 — Particle filter / Monte Carlo Localization (MCL).
// Read notes/20_particle_filter.md.
//
//   ./build/07_particle_mcl_mcl && python3 07_particle_mcl/plot_mcl.py
//
// The belief is a cloud of N weighted samples (particles). No Gaussians, no
// Jacobians: any shape, multiple hypotheses, global localization.
//   predict:  move every particle with a SAMPLED noisy control
//   update:   weight *= p(z | particle)
//   resample: draw N new particles proportional to weight (when N_eff low)
#include <Eigen/Dense>
#include <cmath>
#include <cstdio>
#include <vector>

#include "common/angles.hpp"
#include "common/csv.hpp"
#include "common/rng.hpp"
#include "common/robot2d_sim.hpp"

struct Particle { double x, y, th, w; };

class MCL {
public:
    std::vector<Particle> ps;
    Rng rng{123};
    double sigma_v, sigma_w, sigma_r, sigma_b;
    double noise_inflation = 1.5;  // particles need a bit MORE noise than reality (why?)

    explicit MCL(const Robot2DConfig& c)
        : sigma_v(c.sigma_v), sigma_w(c.sigma_w), sigma_r(c.sigma_r), sigma_b(c.sigma_b) {}

    // Global localization: robot could be anywhere in the box, any heading.
    void init_uniform(int n, double xmin, double xmax, double ymin, double ymax) {
        // TODO: n particles, uniform x, y, th in [-pi, pi), weight 1/n
    }

    // For each particle: v̂ = v + N(0, k σv), ŵ = w + N(0, k σw), then motion_model().
    void predict(double v, double w, double dt) {
        // TODO
    }

    // For each particle and each observation:
    //   expected r̂, b̂ = measurement_model(particle, landmark)
    //   w *= N(z.r − r̂; 0, σr²) · N(wrap(z.b − b̂); 0, σb²)
    // Then normalize. Tip: work in LOG weights (sum of log-likelihoods) and
    // subtract the max before exp() to avoid underflow to 0 with many landmarks.
    // If all weights end up 0, reset them to uniform.
    void update(const std::vector<RangeBearing>& obs, const std::vector<Landmark>& lms) {
        // TODO
    }

    // Effective sample size: 1 / Σ w².  N = all equal, 1 = one particle has it all.
    double neff() const {
        // TODO
        return static_cast<double>(ps.size());
    }

    // Low-variance (systematic) resampling, Thrun Table 4.4:
    //   r ~ U[0, 1/N);  c = w_0;  i = 0
    //   for m in 0..N-1:  u = r + m/N;  while u > c: i++, c += w_i;  take particle i
    // New weights all 1/N.
    void resample() {
        // TODO
    }

    // Weighted mean (circular mean for θ) and weighted covariance of x, y, θ.
    void estimate(Eigen::Vector3d& mean, Eigen::Matrix3d& cov) const {
        mean.setZero();
        cov = Eigen::Matrix3d::Identity();
        // TODO
    }

    // (Day 21) Augmented MCL / kidnapped robot: replace a small fraction of
    // particles with uniform random ones when the average likelihood drops.
    void inject_random(double fraction, double xmin, double xmax, double ymin, double ymax) {
        // TODO (optional)
    }
};

int main() {
    Robot2DConfig cfg;
    cfg.duration = 80.0;
    cfg.kidnap_time = 45.0;  // the robot gets teleported at t = 45 s
    const auto lms = default_landmarks();
    const auto sim = simulate_robot2d(cfg, lms);
    write_landmarks_csv("out/landmarks.csv", lms);

    const int N = 1000;
    MCL pf(cfg);
    pf.init_uniform(N, -16, 16, -16, 16);

    auto header = robot2d_csv_header();
    header.push_back("neff");
    CsvWriter csv("out/07_mcl.csv", header);
    CsvWriter snap("out/07_particles.csv", {"t", "x", "y", "th", "w"});
    auto snapshot = [&](double t) { for (const auto& p : pf.ps) snap.row({t, p.x, p.y, p.th, p.w}); };
    snapshot(0.0);

    const std::vector<int> snap_steps = {5, 25, 100, 449, 455, 500, 799};
    for (size_t k = 0; k < sim.size(); ++k) {
        const auto& s = sim[k];
        pf.predict(s.v_odom, s.w_odom, cfg.dt);
        if (!s.obs.empty()) {
            pf.update(s.obs, lms);
            if (pf.neff() < 0.5 * N) pf.resample();
            // TODO (Day 21): pf.inject_random(...) to recover from the kidnapping
        }
        Eigen::Vector3d m;
        Eigen::Matrix3d C;
        pf.estimate(m, C);
        Eigen::Vector3d e(m(0) - s.truth.x, m(1) - s.truth.y, wrap_angle(m(2) - s.truth.th));
        const double nees = e.dot(C.ldlt().solve(e));
        csv.row({s.t, s.truth.x, s.truth.y, s.truth.th, m(0), m(1), m(2), C(0, 0), C(0, 1), C(1, 1), C(2, 2), nees,
                 pf.neff()});
        for (int st : snap_steps) if (static_cast<int>(k) == st) snapshot(s.t);
    }

    // Experiments:
    //  1. N = 50, 200, 5000: when does global localization fail?
    //  2. Resample EVERY step vs only when N_eff < N/2: particle diversity?
    //  3. noise_inflation = 1.0: what goes wrong (particle deprivation)?
    //  4. With a linear-Gaussian problem and many particles, mean/cov -> KF's.
    std::printf("Wrote out/07_mcl.csv and out/07_particles.csv\n");
    return 0;
}
