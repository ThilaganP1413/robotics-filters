// Day 10 — 1-D Kalman filter, built straight from Day 3's two Gaussian facts.
// Read notes/10_kf_1d.md. YOU write predict() and update().
//
//   ./build/03_kf_kf_1d && python3 03_kf/plot_kf.py out/03_kf_1d.csv
//
// Scenario: a robot on a line is commanded to move 1 m/s. Its odometry isn't
// perfect (process noise), and a GPS-like sensor measures its position.
#include <cmath>
#include <cstdio>

#include "common/csv.hpp"
#include "common/rng.hpp"

struct Gaussian { double mean, var; };

// PREDICT = sum of Gaussians: x⁻ = x + u (u = commanded displacement)
//   mean⁻ = mean + u,   var⁻ = var + q
Gaussian predict(const Gaussian& x, double u, double q) {
    // TODO
    return x;
}

// UPDATE = product of Gaussians, written in Kalman form:
//   y = z - mean⁻                 (innovation / residual)
//   K = var⁻ / (var⁻ + r)         (Kalman gain, between 0 and 1)
//   mean = mean⁻ + K y
//   var  = (1 - K) var⁻
// Also return K through the reference so we can plot it.
Gaussian update(const Gaussian& prior, double z, double r, double& K) {
    K = 0.0;
    // TODO
    return prior;
}

int main() {
    Rng rng(10);
    const double dt = 1.0, vel = 1.0;
    const double q = 0.05;  // process noise variance per step  (how much the robot slips)
    const double r = 4.0;   // measurement noise variance       (sensor sigma = 2 m)

    double x_true = 0.0;
    Gaussian x{0.0, 400.0};  // very uncertain start: sigma = 20 m

    CsvWriter csv("out/03_kf_1d.csv", {"t", "x_true", "z", "x_est", "sigma", "K"});
    for (int k = 1; k <= 60; ++k) {
        x_true += vel * dt + rng.normal(0, std::sqrt(q));
        const double z = x_true + rng.normal(0, std::sqrt(r));

        double K = 0.0;
        x = predict(x, vel * dt, q);
        x = update(x, z, r, K);
        csv.row({double(k), x_true, z, x.mean, std::sqrt(x.var), K});
    }

    // Experiments:
    //  1. Watch K: it starts near 1 (trust sensor) and settles (steady state). Why?
    //  2. q = 0  -> K -> 0. The filter stops listening. Why is that dangerous?
    //  3. Lie to the filter: run truth with q=0.5 but filter with q=0.05. Look at the ±3σ band.
    //  4. Count how often |x_est - x_true| > 3 sigma. Should be ~0.3%.
    std::printf("Wrote out/03_kf_1d.csv\n");
    return 0;
}
