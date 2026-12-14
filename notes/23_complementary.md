# Day 23 — IMU models and the complementary filter

## IMU sensors
| Sensor | Measures | Good | Bad |
|---|---|---|---|
| Gyro | angular rate ω + bias + noise | smooth and fast | bias integrates into **drift** |
| Accelerometer | specific force R⁻¹(a − g), i.e. **up** when at rest | no drift: gravity is an absolute reference | noisy, and any real acceleration corrupts it |
| Magnetometer | Earth's field in the body frame | absolute heading | disturbed by nearby iron and motors |

Roll and pitch from the accelerometer (at rest): φ = atan2(a_y, a_z), θ = atan2(−a_x, √(a_y² + a_z²)).
Yaw is **not observable** from gravity alone. That is why we need the magnetometer.

## Complementary filter
    angle = α · (angle + ω dt) + (1 − α) · angle_accel,     α = τ/(τ + dt)
- High-pass on the gyro plus low-pass on the accel. The two filters sum to 1, hence "complementary".
- τ is the crossover: below 1/τ trust the accel, above it trust the gyro.
- It is the same idea as the KF (prediction plus correction) with a fixed gain.

## Things to observe in the plot
- Gyro-only angles drift (about 1°/s bias here).
- Accel-only angles are noisy and wrong during the linear-acceleration burst (20–24 s).
- The complementary filter gets the best of both. Try τ = 0.1, 1 and 10.

## Check yourself
1. Why is it called complementary? Show that the transfer functions sum to 1.
2. What τ would you choose for a car that brakes hard, and why?
3. Why can't the accelerometer tell you yaw?

Read: Colton, "The Balance Filter" (MIT, short PDF); Labbe ch. 1 is related.
