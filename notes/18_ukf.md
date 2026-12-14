# Days 18–19 — Unscented Kalman Filter (UKF)

## Idea
"It is easier to approximate a probability distribution than a nonlinear function" (Julier & Uhlmann).
Pick 2n + 1 deterministic **sigma points** that have exactly mean μ and covariance P. Push
each one through the true nonlinear function, then compute the weighted mean and covariance
of the results. This needs no Jacobians, and it is accurate to 2nd order (the EKF is 1st order).

## Sigma points (Van der Merwe scaled)
    λ = α²(n + κ) − n,   L = chol((n + λ) P)
    X₀ = μ,  Xᵢ = μ + Lᵢ,  Xₙ₊ᵢ = μ − Lᵢ
    Wm₀ = λ/(n + λ),  Wc₀ = Wm₀ + 1 − α² + β,  Wᵢ = 1/(2(n + λ))
- α (spread): 1e-3 to 1. β = 2 is optimal for Gaussians. κ = 0 or 3 − n.
- Wm₀ can be negative. That is fine, but P can then lose positive-definiteness, so watch for it.

## Unscented transform
    Yᵢ = g(Xᵢ),  ȳ = Σ Wmᵢ Yᵢ,  P_y = Σ Wcᵢ (Yᵢ − ȳ)(Yᵢ − ȳ)ᵀ (+ noise)

## UKF
- **Predict**: UT through f. Here the noise sits on the control, so augment the state with
  [n_v, n_w] and propagate f(x, u + n).
- **Update**: UT through h gives ẑ and S. The cross-covariance is Pxz = Σ Wc (X − μ)(Z − ẑ)ᵀ.
  Then K = Pxz S⁻¹, μ += K(z − ẑ), P −= K S Kᵀ.
  (For a linear h, Pxz = P Hᵀ, so this is exactly the KF.)

## Angles (again)
The mean of the angles {179°, −179°} is 180°, not 0°. Use the circular mean
atan2(Σw sin, Σw cos) and wrap every difference.

## Check yourself
1. Show that the sigma points reproduce μ and P exactly.
2. Why does the UKF capture the mean shift that a curved function causes, while the EKF misses it?
3. What is the cost per step compared with the EKF, for n = 3? For n = 15?

Read: Labbe ch. 10 (UKF), the best treatment of this topic. Wan & van der Merwe (2000), "The UKF for nonlinear estimation".
