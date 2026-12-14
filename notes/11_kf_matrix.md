# Day 11 — The matrix Kalman filter

## Model
    x_k = F x_{k−1} + B u_k + w_k,   w ~ N(0, Q)
    z_k = H x_k + v_k,               v ~ N(0, R)

## Equations (memorise these)
    Predict:   x⁻ = F x + B u
               P⁻ = F P Fᵀ + Q                ← Day 5: A Σ Aᵀ, plus noise
    Update:    y  = z − H x⁻                  innovation
               S  = H P⁻ Hᵀ + R               innovation covariance
               K  = P⁻ Hᵀ S⁻¹                 Kalman gain
               x  = x⁻ + K y
               P  = (I − K H) P⁻

The 1-D version is the special case F = H = 1, P = σ², Q = q, R = r.

## Constant-velocity model (this exercise)
    x = [px, py, vx, vy]ᵀ, F = [[I, dt·I], [0, I]], H = [I 0]
Only **positions** are measured, but the filter **estimates velocity** anyway, through the
correlation that F builds into P (the off-diagonal terms). This is the "hidden state" magic.

## Process noise Q (discrete white-noise acceleration)
Unknown acceleration a enters as x += G a with G = [[dt²/2·I], [dt·I]], so Q = G Gᵀ σa².
Write out the 4×4 matrix by hand and check that it is symmetric.

## Check yourself
1. Give the size of every matrix (x, P, F, Q, H, R, y, S, K).
2. Why does velocity uncertainty shrink even though velocity is never measured?
3. What does K look like if R → 0? If R → ∞?

Read: Labbe ch. 6 (Multivariate Kalman Filters); Thrun 3.2.
