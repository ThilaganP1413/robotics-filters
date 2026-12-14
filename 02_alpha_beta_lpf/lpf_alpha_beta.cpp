// Day 9 — Low-pass (EMA), alpha-beta and alpha-beta-gamma filters.
// Read notes/09_alpha_beta_lpf.md. Signal + noise are given; YOU write the filters.
//
//   ./build/02_alpha_beta_lpf_lpf_alpha_beta
//   python3 02_alpha_beta_lpf/plot_lpf.py
#include <cmath>
#include <cstdio>

#include "common/angles.hpp"
#include "common/csv.hpp"
#include "common/rng.hpp"

// ---------------------------------------------------------------- EMA / 1st-order low-pass
// y_k = y_{k-1} + a * (z_k - y_{k-1}),   0 < a <= 1
// small a: smooth but laggy.   a = 1: no filtering.
struct LowPass {
    double a;
    double y = 0.0;
    bool init = false;
    double step(double z) {
        // TODO (initialise y = z on the first call)
        return y;
    }
};

// RC low-pass with cutoff fc [Hz] sampled every dt [s]:
//   RC = 1 / (2*pi*fc),   a = dt / (RC + dt)
double lowpass_alpha_from_cutoff(double fc, double dt) {
    // TODO
    return 1.0;
}

// ---------------------------------------------------------------- alpha-beta
// State: position x and velocity v (constant-velocity assumption).
//   predict:  x = x + v*dt          (v unchanged)
//   residual: r = z - x
//   correct:  x = x + alpha * r
//             v = v + (beta / dt) * r
struct AlphaBeta {
    double alpha, beta, dt;
    double x = 0.0, v = 0.0;
    void step(double z) {
        // TODO
    }
};

// ---------------------------------------------------------------- alpha-beta-gamma
// Adds acceleration a (constant-acceleration assumption):
//   predict:  x = x + v*dt + 0.5*a*dt^2,  v = v + a*dt
//   correct:  x += alpha*r,  v += (beta/dt)*r,  a += (2*gamma/dt^2)*r   (note the 2: common convention)
struct AlphaBetaGamma {
    double alpha, beta, gamma, dt;
    double x = 0.0, v = 0.0, a = 0.0;
    void step(double z) {
        // TODO
    }
};

// Ground truth: hold, step, ramp (const velocity), then a sine.
static void truth(double t, double& x, double& v) {
    if (t < 2.0)        { x = 0.0;                      v = 0.0; }
    else if (t < 5.0)   { x = 5.0;                      v = 0.0; }
    else if (t < 10.0)  { x = 5.0 + 2.0 * (t - 5.0);    v = 2.0; }
    else                { x = 15.0 + 3.0 * std::sin(1.5 * (t - 10.0)); v = 4.5 * std::cos(1.5 * (t - 10.0)); }
}

int main() {
    Rng rng(9);
    const double dt = 0.05, T = 16.0, sigma_z = 0.5;

    LowPass ema{0.1};
    LowPass rc{lowpass_alpha_from_cutoff(0.5, dt)};
    AlphaBeta ab{0.3, 0.05, dt};
    AlphaBetaGamma abg{0.4, 0.1, 0.01, dt};

    CsvWriter csv("out/02_lpf.csv", {"t", "x_true", "v_true", "z", "ema", "rc", "ab_x", "ab_v", "abg_x", "abg_v"});
    for (double t = 0.0; t <= T; t += dt) {
        double x, v;
        truth(t, x, v);
        double z = x + rng.normal(0, sigma_z);
        ema.step(z);
        rc.step(z);
        ab.step(z);
        abg.step(z);
        csv.row({t, x, v, z, ema.y, rc.y, ab.x, ab.v, abg.x, abg.v});
    }

    // Experiments:
    //  1. EMA: try a = 0.02, 0.1, 0.5. Measure lag on the ramp (it settles at v*dt*(1-a)/a behind).
    //  2. alpha-beta: why does it track the ramp with NO steady-state lag while EMA can't?
    //  3. Benedict-Bordner: beta = alpha^2 / (2 - alpha). Try it.
    //  4. Print RMSE of each filter per segment (hold / step / ramp / sine).
    std::printf("Wrote out/02_lpf.csv\n");
    return 0;
}
