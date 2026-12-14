# Day 28 — Capstone: compare everything

## 1. Fill in the table (run each filter with its default config)
| Filter | Problem | Pos RMSE | Mean NEES | ms / step | Handles multimodal? | Needs Jacobians? |
|---|---|---|---|---|---|---|
| Histogram | 1-D corridor | | – | | | |
| Alpha-beta | 1-D track | | – | | | |
| KF | CV 2-D | | | | | |
| IF | CV 2-D | | | | | |
| EKF | robot 2-D | | | | | |
| EIF | robot 2-D | | | | | |
| UKF | robot 2-D | | | | | |
| MCL (N=1000) | robot 2-D | | | | | |
| Complementary / Mahony / Madgwick | attitude | (deg) | – | | | |
| ESKF | IMU + GPS | | | | | |

Timing: wrap the loop in `std::chrono::steady_clock`.

## 2. Stress tests (same seed, change one thing at a time)
- Make the measurements 10× rarer. Who diverges first?
- Start far from the truth (5 m, 90°). EKF vs UKF vs MCL?
- Wrong noise model (filter R = truth R / 4). What does NEES say?

## 3. Write a one-page "when to use which filter" summary from your own notes.

## 4. (Days 29–30) Real data
- Phone IMU: log with an app such as "phyphox" or "Sensor Logger" (CSV), and run the Mahony
  and Madgwick filters on it. Rotate the phone by known 90° turns as a sanity check.
- EuRoC MAV dataset (ETH): real IMU at 200 Hz with Vicon ground truth. Use it for the
  attitude filters and the ESKF, with the ground-truth position, decimated and noised, as fake GPS.
