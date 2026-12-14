# Days 25–27 — Error-State Kalman Filter (ESKF)

## Why an error state?
Estimating the full state with an EKF has two problems: the quaternion has 4 numbers but
only 3 degrees of freedom, so its 4×4 covariance is singular, and the full state is strongly
nonlinear. The ESKF splits it into:
- **nominal state** x: integrated from the IMU at high rate with nonlinear equations and no noise.
- **error state** δx: small, so its dynamics are almost linear. The KF tracks only δx (mean 0) and its covariance P.
- true state = nominal ⊕ error. For rotation: q_true = q ⊗ Exp(δθ), with δθ ∈ ℝ³ (minimal).

## State (15-D error)
    δx = [δp, δv, δθ, δa_b, δω_b]

## Predict (each IMU sample)
Nominal: a = R(a_m − a_b) + g, ω = ω_m − ω_b
    p ← p + v dt + ½ a dt², v ← v + a dt, q ← q ⊗ Exp(ω dt)
Error covariance: P ← F_x P F_xᵀ + F_i Q_i F_iᵀ, where F_x has the blocks
    δv ← −R[a_m − a_b]ₓ δθ dt − R δa_b dt
    δθ ← R(ω dt)ᵀ δθ − δω_b dt

## Update (each GPS fix)
    y = z − p,  H = [I 0 0 0 0],  K = P Hᵀ (H P Hᵀ + R)⁻¹,  δx = K y
    inject:  p += δp, v += δv, q ← q ⊗ Exp(δθ), biases += δ
    reset:   δx ← 0, P ← G P Gᵀ (G ≈ I)

## Observability: what can GPS position tell us?
- Position and velocity: directly.
- Roll and pitch and the accelerometer bias: through gravity coupling.
- **Yaw: only when the vehicle accelerates horizontally** (−R[a]ₓ δθ needs a ≠ g direction).
- Gyro bias: through the slowly accumulating attitude error.

## Pitfalls
1. Mixing up the local (right) and global (left) δθ convention. Pick local, as in Solà.
2. Forgetting to normalise q.
3. Discretising Q wrongly: white noise gives σ² dt² on velocity and angle, random walks give σ² dt.
4. Computing R with the *new* q in Fx (use the old one).

## Check yourself
1. Why is P 15×15 while the nominal state has 16 numbers?
2. Derive the δv row of Fx from v_true = v + δv and a_true = R Exp(δθ)(a_m − a_b − δa_b) + g.
3. During the outage, which error grows fastest and why?

Read: Solà (arXiv:1711.02508) §5 (essential: this file follows it), §7 (global δθ variant).
