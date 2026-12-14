# Day 12 — Eigen, Joseph form, consistency, alpha-beta = steady-state KF

## 1. Port to Eigen
Use fixed-size types (Matrix4d, Matrix<double, 2, 4>) so the compiler checks sizes.
Your own-Matrix version and the Eigen version run on the same seed, so their outputs should
agree to about 1e-12:
`python3 tools/compare_csv.py out/03_kf_cv_own.csv out/03_kf_cv_eigen.csv`

## 2. Numerical robustness
- P = (I − KH)P is exact algebraically but can lose symmetry and positivity in floating point.
- **Joseph form**: P = (I − KH) P (I − KH)ᵀ + K R Kᵀ is always symmetric PSD. Use it.
- Prefer `S.ldlt().solve(...)` to `S.inverse()`.

## 3. Is my filter honest? (consistency)
- **NEES** εₓ = (x̂ − x)ᵀ P⁻¹ (x̂ − x) needs the truth (simulation only). If the filter is
  consistent, εₓ follows a chi-square distribution with n = dim(x) = 4 degrees of freedom,
  so its **mean ≈ 4**.
- **NIS** ε_z = yᵀ S⁻¹ y needs no truth, so it works on real data. Mean ≈ dim(z) = 2.
- Mean much larger means overconfident (Q or R too small). Much smaller means too pessimistic.
- Experiment: halve Q in the filter only and watch NEES grow.

## 4. Alpha-beta is a steady-state KF
Once P converges, K is constant. For one axis, K = [α, β/dt]ᵀ, which is exactly the
Day 9 filter. The KF *derives* α and β from σa and σz instead of you guessing them.

## Check yourself
1. Why can NIS be used on a real robot but NEES cannot?
2. The average NEES is 12. List three possible causes.
3. Show that Joseph form reduces to (I − KH)P when K is the optimal gain.

Read: Labbe ch. 7 (Kalman Filter Math), ch. 8 (Designing Kalman Filters: NEES section).
