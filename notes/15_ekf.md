# Days 15–16 — Extended Kalman Filter (EKF)

## Problem
Real models are nonlinear: x_k = f(x_{k−1}, u_k) and z = h(x). Pushing a Gaussian through a
nonlinear function does **not** give a Gaussian.

## EKF idea: linearise at the current estimate (Day 6, Taylor to 1st order)
    f(x) ≈ f(μ) + G (x − μ),   G = ∂f/∂x |_μ
    h(x) ≈ h(μ⁻) + H (x − μ⁻),  H = ∂h/∂x |_μ⁻
Then apply the KF equations, using the nonlinear f and h for the **means** and the
Jacobians for the **covariances**:

    μ⁻ = f(μ, u)                     Σ⁻ = G Σ Gᵀ + V M Vᵀ
    y = z − h(μ⁻)                    S = H Σ⁻ Hᵀ + R
    K = Σ⁻ Hᵀ S⁻¹                    μ = μ⁻ + K y,   Σ = (I − K H) Σ⁻

**V M Vᵀ**: the noise is on the *control* (odometry), M = diag(σv², σw²), so V = ∂f/∂u maps
it into the state.

## Unicycle Jacobians (derive them yourself, then check with numdiff)
    f = [px + v cosθ dt, py + v sinθ dt, θ + w dt]
    G = [[1, 0, −v sinθ dt], [0, 1, v cosθ dt], [0, 0, 1]]
    V = [[cosθ dt, 0], [sinθ dt, 0], [0, dt]]
Derive H for range-bearing (Day 6) and write it here: ______

## Pitfalls
1. **Angle wrapping** of the bearing innovation and of θ after every change.
2. Evaluate G and V at the **old** μ, before moving it.
3. Large uncertainty or strong curvature makes the linearisation wrong and the filter
   **overconfident** (NEES ≫ 3). It may diverge.
4. Wrong Jacobians are silent killers. Always check them numerically.
5. Process each landmark as its own update (sequential), or stack them all. Both are valid.

## Check yourself
1. What is EKF on a linear f, h? Prove it.
2. Why is the mean propagated through f, not through G?
3. What would make you choose the UKF over the EKF here?

Read: Thrun 3.3 and 7.4 (EKF localisation, known correspondences); Labbe ch. 11 (EKF).
