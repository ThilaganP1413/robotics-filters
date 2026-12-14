# Day 24 — Mahony and Madgwick

Both estimate a full quaternion from gyro + accel (+ mag) with very little computation.
They are typical attitude filters on drones and wearables.

## Mahony (Mahony, Hamel, Pflimlin 2008): a PI controller on SO(3)
    e = â × v̂                 (measured up) × (predicted up) = the rotation that would align them
    ∫ += Ki e dt               the integral learns the gyro bias
    ω = gyro + Kp e + ∫        corrected rate
    q ← q ⊗ Exp(ω dt)
- Kp sets the crossover, like 1/τ in the complementary filter. Ki sets the bias-learning speed.
- With a magnetometer, add e_m = m̂ × ŵ to correct yaw too.

## Madgwick (2010): one gradient-descent step per sample
Minimise f(q) = (predicted up in the body) − â over q:
    ∇ = Jᵀ f,   q̇ = ½ q ⊗ (0, ω) − β ∇/|∇|
- β ≈ √(3/4) · (gyro error) controls how hard the accelerometer pulls.
- The normalised gradient means the correction has a fixed *rate*, not a fixed gain.

## Compare
| | Complementary | Mahony | Madgwick | EKF/ESKF |
|---|---|---|---|---|
| State | roll, pitch | q (+ bias) | q | q, bias, … + covariance |
| Tuning | τ | Kp, Ki | β | Q, R |
| Uncertainty estimate | no | no | no | **yes** |
| Cost | tiny | tiny | tiny | larger |

## Check yourself
1. Why is the cross product â × v̂ a rotation error? What is its magnitude?
2. Why can the Mahony integral term estimate gyro bias? Why only about axes that are not parallel to gravity (without the magnetometer)?
3. Derive the 3×4 Madgwick Jacobian and check it with numdiff.

Read: Mahony et al. 2008 (IEEE TAC) §V; Madgwick 2010 internal report (free PDF).
