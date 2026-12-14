# Day 17 — Extended Information Filter (EIF)

This is the EKF written in information form (Ω, ξ). It needs the mean to linearise, so it
recovers μ = Ω⁻¹ ξ every step.

    Predict:  μ = Ω⁻¹ξ;  Ω⁻ = (G Ω⁻¹ Gᵀ + V M Vᵀ)⁻¹;  ξ⁻ = Ω⁻ f(μ, u)
    Update:   Ω = Ω⁻ + Hᵀ R⁻¹ H
              ξ = ξ⁻ + Hᵀ R⁻¹ (z − h(μ⁻) + H μ⁻)     (wrap the bearing in z − h)

With exact arithmetic it gives the same answer as the EKF. Check this with compare_csv.
Why it matters: in SLAM, Ω is (nearly) **sparse**, because each measurement only links a few
variables. That sparsity leads to SEIF, graph-SLAM and factor graphs (GTSAM, g2o, Ceres).

## Check yourself
1. Derive the ξ update from "linearised h, then the linear IF update".
2. Count the matrix inversions per step for the EIF and the EKF. Which is cheaper here?
3. In landmark SLAM, which Ω entries does one range-bearing measurement touch?

Read: Thrun 3.5.4, 12.1–12.3 (skim).
