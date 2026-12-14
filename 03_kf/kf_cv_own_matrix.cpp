// Day 11 — Matrix Kalman filter with YOUR Matrix class (common/matrix.hpp).
// Read notes/11_kf_matrix.md. The simulation is in 03_kf/cv_sim.hpp.
//
//   ./build/03_kf_kf_cv_own_matrix && python3 03_kf/plot_kf.py out/03_kf_cv_own.csv
//
// The KF equations:
//   predict:  x = F x                    P = F P Fᵀ + Q
//   update:   y = z - H x                (innovation)
//             S = H P Hᵀ + R             (innovation covariance)
//             K = P Hᵀ S⁻¹               (Kalman gain)
//             x = x + K y                P = (I - K H) P
#include <cmath>
#include <cstdio>

#include "03_kf/cv_sim.hpp"
#include "common/csv.hpp"
#include "common/matrix.hpp"

class KalmanFilterCV {
public:
    Matrix x{4, 1}, P{4, 4};
    Matrix F{4, 4}, Q{4, 4}, H{2, 4}, R{2, 2};
    double last_nis = 0.0;

    KalmanFilterCV(double dt, double sigma_a, double sigma_z) {
        // TODO: fill F, Q, H, R (see the comment at the top of cv_sim.hpp).
        //   Q = G Gᵀ sigma_a²   with G the 4x2 matrix in cv_sim.hpp
        //   H picks px and py out of the state.
        //   R = sigma_z² I₂
        P = Matrix::identity(4) * 100.0;  // start very uncertain
    }

    void init(double px, double py) {
        x(0, 0) = px;
        x(1, 0) = py;
    }

    void predict() {
        // TODO
    }

    void update(const Matrix& z) {
        // TODO. Also set last_nis = yᵀ S⁻¹ y (a 1x1 matrix -> take (0,0)).
    }

    // NEES = (x_est - x_true)ᵀ P⁻¹ (x_est - x_true). Average ≈ 4 if consistent.
    double nees(const Matrix& x_true) const {
        // TODO
        return 0.0;
    }
};

int main() {
    CvConfig cfg;
    auto sim = simulate_cv(cfg);

    KalmanFilterCV kf(cfg.dt, cfg.sigma_a, cfg.sigma_z);
    kf.init(sim[0].zx, sim[0].zy);  // initialise from the first measurement

    CsvWriter csv("out/03_kf_cv_own.csv", cv_csv_header());
    for (const auto& s : sim) {
        kf.predict();
        kf.update(Matrix::column({s.zx, s.zy}));
        const Matrix xt = Matrix::column({s.px, s.py, s.vx, s.vy});
        csv.row({s.t, s.px, s.py, s.vx, s.vy, s.zx, s.zy,
                 kf.x(0, 0), kf.x(1, 0), kf.x(2, 0), kf.x(3, 0),
                 kf.P(0, 0), kf.P(1, 1), kf.P(2, 2), kf.P(3, 3), kf.nees(xt), kf.last_nis});
    }
    std::printf("Wrote out/03_kf_cv_own.csv\n");
    return 0;
}
