# My Learning Journey of Robotics filters in C++

The full 30-day schedule is in [PLAN.md](PLAN.md). Each day has a lesson in `notes/`,
a C++ template with TODOs (simulation and I/O are given, the filter math is yours) and a plot script.

## Build & run
```bash
cmake -B build && cmake --build build -j        # every NN_chapter/*.cpp -> build/NN_chapter_<file>
./build/03_kf_kf_1d                             # run from the repo root (writes into out/)
python3 03_kf/plot_kf.py out/03_kf_1d.csv       # add --save to write a PNG instead of a window
python3 tools/compare_csv.py a.csv b.csv        # "must match" checks between filters
```

## Map: day → note → code → plot
| Day | Note | Code | Plot |
|---|---|---|---|
| 1 | notes/01_probability.md | 00_math/day01_dice.cpp | tools/plot.py |
| 2 | notes/02_bayes.md | 00_math/day02_bayes.cpp | 00_math/plot_day02_bayes.py |
| 3 | notes/03_gaussian.md | 00_math/day03_gaussian.cpp | 00_math/plot_day03_gaussian.py |
| 4 | notes/04_linear_algebra.md | common/matrix.hpp, 00_math/day04_matrix_test.cpp | – |
| 5 | notes/05_multivariate_gaussian.md | matrix.hpp (cholesky), 00_math/day05_mvn.cpp | 00_math/plot_day05_mvn.py |
| 6 | notes/06_calculus_jacobian.md | common/numdiff.hpp, 00_math/day06_jacobian.cpp | 00_math/plot_day06_jacobian.py |
| 7 | notes/07_bayes_filter.md | (write from memory) | – |
| 8 | notes/08_histogram_filter.md | 01_bayes_histogram/histogram_filter.cpp | 01_bayes_histogram/plot_histogram.py |
| 9 | notes/09_alpha_beta_lpf.md | 02_alpha_beta_lpf/lpf_alpha_beta.cpp | 02_alpha_beta_lpf/plot_lpf.py |
| 10 | notes/10_kf_1d.md | 03_kf/kf_1d.cpp | 03_kf/plot_kf.py |
| 11 | notes/11_kf_matrix.md | 03_kf/kf_cv_own_matrix.cpp | 03_kf/plot_kf.py |
| 12 | notes/12_kf_eigen_consistency.md | 03_kf/kf_cv_eigen.cpp | 03_kf/plot_kf.py |
| 13 | notes/13_information_filter.md | 04_information_filter/info_filter.cpp | 04_information_filter/plot_if.py |
| 15–16 | notes/15_ekf.md | 05_ekf/robot_models.hpp, 05_ekf/ekf_landmarks.cpp | 05_ekf/plot_ekf.py |
| 17 | notes/17_eif.md | 04_information_filter/eif_landmarks.cpp | 05_ekf/plot_ekf.py out/04_eif.csv |
| 18–19 | notes/18_ukf.md | 06_ukf/ukf_landmarks.cpp | 06_ukf/plot_ukf_vs_ekf.py |
| 20–21 | notes/20_particle_filter.md | 07_particle_mcl/mcl.cpp | 07_particle_mcl/plot_mcl.py |
| 22 | notes/22_rotations.md | 08_attitude/quat_basics.cpp | – |
| 23 | notes/23_complementary.md | 08_attitude/complementary.cpp | 08_attitude/plot_attitude.py |
| 24 | notes/24_mahony_madgwick.md | 08_attitude/mahony.cpp, madgwick.cpp | 08_attitude/plot_attitude.py |
| 25–27 | notes/25_eskf.md | 09_eskf/eskf.cpp | 09_eskf/plot_eskf.py |
| 28–30 | notes/28_capstone.md | – | – |

## Given helpers (read them, don't need to write them)
`common/rng.hpp`, `common/csv.hpp`, `common/angles.hpp`, `common/robot2d_sim.hpp`,
`03_kf/cv_sim.hpp`, `08_attitude/imu_sim.hpp`, `09_eskf/eskf_sim.hpp`, `tools/*.py`.

## Yours to write
Everything marked `TODO`. Matrix (`common/matrix.hpp`) and numerical Jacobian
(`common/numdiff.hpp`) are also yours.
