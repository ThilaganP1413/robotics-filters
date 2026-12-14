# Plan: Learn state-estimation filters from the math up, coding each one in C++ (1 month)

## Context
You want to understand and code these filters yourself in C++: Recursive Bayes, alpha-beta / low-pass, KF, Information Filter (IF/EIF), EKF, UKF, Particle Filter (MCL), Complementary / Mahony / Madgwick, and ESKF. You're starting from school algebra plus a little calculus. You have **1 month**. You chose:
- **Matrices:** write a tiny Matrix class of your own for the first KF, then switch to Eigen. Eigen 3.4 is already installed.
- **Plots:** the C++ code writes CSV files and one reusable Python/matplotlib script draws them.
- **Tools on this machine:** g++, cmake, python3. `/home/thilaks/robotics-filters` is empty right now.

**Reality check:** going from school math to ESKF in one month takes about **5–6 hours a day**. The schedule is ordered by dependency and has buffer days. If you fall behind, drop these first: EIF (keep the linear IF), Madgwick details, and the real-data day.

**How we work:** you write every filter. I explain the math, review your code, give hints, and set up the boring parts (CMake, CSV writer, plot script) only if you want me to.

## Learning approach (the same loop for every filter)
1. **Math:** derive it on paper and write short notes in `notes/NN_topic.md`.
2. **Simulate:** create a known ground truth, then make noisy sensor readings from it.
3. **Implement** the filter in C++ and write `t, truth, measurement, estimate, covariance` to CSV.
4. **Plot** with `tools/plot.py`: truth vs measurement vs estimate, plus a ±3σ band.
5. **Check:** run the filter-specific test (see Verification), then change the noise and tuning values and see what happens.

## Project layout (to create in /home/thilaks/robotics-filters)
```
CMakeLists.txt            # one executable per chapter
common/
  matrix.hpp              # YOUR tiny Matrix: +, -, *, transpose, inverse (Gauss-Jordan), cholesky
  rng.hpp                 # seeded std::mt19937 + normal/uniform helpers
  csv.hpp                 # tiny CSV writer
  numdiff.hpp             # numerical Jacobian (used to check EKF Jacobians)
00_math/                  # probability & linear-algebra exercises + Matrix unit tests
01_bayes_histogram/       # discrete recursive Bayes filter (1-D corridor robot)
02_alpha_beta_lpf/        # EMA low-pass, alpha-beta, alpha-beta-gamma
03_kf/                    # 1-D KF, then constant-velocity 2-D KF (own Matrix → Eigen)
04_information_filter/    # IF (+ EIF after EKF)
05_ekf/                   # unicycle robot + range-bearing landmarks
06_ukf/                   # same problem as EKF, for comparison
07_particle_mcl/          # Monte Carlo Localization on a 2-D landmark map
08_attitude/              # complementary, Mahony, Madgwick (IMU orientation)
09_eskf/                  # IMU + GPS/position error-state KF with quaternions
tools/plot.py             # generic CSV plotter
notes/                    # your own derivations, one file per topic
```

## Schedule (30 days)

### Week 1: Math foundations (beginner → ready for KF)
| Day | Math | Code exercise |
|---|---|---|
| 1 | Random variables, PMF/PDF, sum rule, product rule, conditional probability, independence | Simulate dice/coins and compare estimated probabilities with theory |
| 2 | **Bayes' theorem**: prior, likelihood, posterior, normalizer. Examples: medical test, robot door sensor (Thrun, Ch. 2) | Discrete Bayes update over a small array |
| 3 | Expectation, variance, 1-D Gaussian. **Product of two Gaussians** (this is the KF update) and **sum of Gaussians** (this is the KF predict) | Sample Gaussians and histogram them; multiply two Gaussians numerically and check the closed-form result |
| 4 | Linear algebra I: vectors, matrix multiply, transpose, identity, inverse, determinant | Build `common/matrix.hpp` and its unit tests |
| 5 | Linear algebra II: covariance matrix, multivariate Gaussian, **linear transform of a Gaussian (AΣAᵀ)**, covariance ellipses, Cholesky | Add Cholesky to Matrix; sample a correlated 2-D Gaussian and plot its ellipse |
| 6 | Calculus: derivatives, partial derivatives, Taylor series, **Jacobian** | `numdiff.hpp`: finite-difference Jacobian, checked against hand-derived ones |
| 7 | Markov assumption, state-space models (x=f(x,u)+w, z=h(x)+v), **recursive Bayes filter** (predict = total probability, update = Bayes) | Review day; write `notes/07_bayes_filter.md` from memory |

### Week 2: Recursive Bayes and linear Gaussian filters
| Day | Topic |
|---|---|
| 8 | **Histogram (discrete Bayes) filter**: 1-D corridor robot with door sensor and motion noise |
| 9 | **Low-pass (EMA)** and **alpha-beta / alpha-beta-gamma**: lag vs noise trade-off, choosing gains |
| 10 | **1-D KF**, derived directly from the Gaussian product of Day 3 |
| 11 | **Matrix KF** (constant-velocity target, position-only measurements) using your Matrix class. What the Kalman gain means, tuning Q and R |
| 12 | Port the KF to Eigen. Show that alpha-beta is a steady-state KF. Add NIS/NEES consistency checks |
| 13 | **Information Filter**: canonical form Ω=Σ⁻¹, ξ=Σ⁻¹μ. Why fusing many sensors becomes addition. Must match KF output |
| 14 | Buffer and review: rewrite the KF from scratch without notes |

### Week 3: Nonlinear filters
| Day | Topic |
|---|---|
| 15–16 | **EKF**: linearization, Jacobians of motion/measurement models, unicycle robot with range-bearing landmarks, angle wrapping |
| 17 | **EIF** (EKF in information form); compare with the EKF |
| 18–19 | **UKF**: sigma points, unscented transform, Merwe scaled weights, Cholesky. Same problem as the EKF; compare RMSE |
| 20–21 | **Particle filter / MCL**: Monte Carlo, importance sampling, low-variance resampling, effective N, global localization and the kidnapped-robot problem |

### Week 4: 3-D orientation, IMUs, ESKF
| Day | Topic |
|---|---|
| 22 | Rotations: rotation matrices, Euler angles, gimbal lock, axis-angle, **quaternions** (multiply, conjugate, rotate a vector, integrate the gyro) |
| 23 | IMU models (gyro bias, accelerometer measures gravity, magnetometer). **Complementary filter** for roll/pitch |
| 24 | **Mahony** (PI correction) and **Madgwick** (gradient descent); compare them with the complementary filter |
| 25–27 | **ESKF**: nominal vs error state, small-angle error, propagation, update, injection, reset. IMU at a high rate + position/GPS at a low rate. Reference: Solà's notes |
| 28 | Capstone: a comparison table of all the filters (RMSE, runtime, robustness) and a summary in your notes |
| 29–30 | Buffer, or real data (a phone IMU log, or the EuRoC MAV dataset for the attitude filters and ESKF) |

## Resources (all free unless marked)
- **Probability/Bayes:** Khan Academy probability; 3Blue1Brown "Bayes theorem" video
- **Linear algebra:** 3Blue1Brown "Essence of Linear Algebra" (watch 1–2 episodes on Days 4–5)
- **Filters, beginner-friendly:** Roger Labbe, *Kalman and Bayesian Filters in Python* (GitHub, free). This is the main companion text; follow it but code in C++. Also kalmanfilter.net (Alex Becker)
- **Theory:** Thrun, Burgard, Fox, *Probabilistic Robotics* (book, paid): Ch. 2–4 and 8. Also Cyrill Stachniss's lectures on YouTube
- **Attitude:** Mahony et al. 2008 "Nonlinear Complementary Filters on SO(3)"; Madgwick's 2010 report
- **ESKF:** Joan Solà, "Quaternion kinematics for the error-state Kalman filter" (arXiv 1711.02508)

## Verification (how you know each filter is right)
- **Matrix class:** unit tests: A·A⁻¹ ≈ I, (AB)ᵀ = BᵀAᵀ, LLᵀ = A for Cholesky, and the same results as Eigen on random matrices.
- **Bayes histogram:** the belief always sums to 1, and it concentrates at the true cell after a few door sightings.
- **Alpha-beta/LPF:** step and ramp responses show the expected lag; steady-state gains match the KF's.
- **KF:** about 99.7% of errors fall inside ±3σ; NEES and NIS averages ≈ state and measurement dimensions; own-Matrix and Eigen versions agree to about 1e-12.
- **IF:** the same estimates as the KF to about 1e-9.
- **EKF:** analytic Jacobians match `numdiff` to about 1e-6. **On a linear model, EKF = KF exactly.**
- **UKF:** **on a linear model, UKF = KF**; on the nonlinear problem, RMSE ≤ EKF RMSE.
- **PF/MCL:** with many particles on a linear-Gaussian problem, the particle mean and covariance approach the KF's; it recovers after a kidnapping.
- **Attitude:** a stationary simulated IMU converges to the true roll/pitch; gyro drift is removed; Mahony and Madgwick perform similarly.
- **ESKF:** the quaternion stays unit-norm; position error stays bounded with GPS and grows without it; the estimated biases converge to the simulated ones.
- **Build/run:** `cmake -B build && cmake --build build && ./build/03_kf && python3 tools/plot.py out/03_kf.csv`

## Immediate next step after approval
Day 1: I explain probability basics with worked examples. Then I scaffold the project skeleton (CMakeLists, `csv.hpp`, `rng.hpp`, `tools/plot.py`) so you can start coding the exercises. `matrix.hpp` is left for you to write on Day 4.
