# Day 5 — Covariance and the multivariate Gaussian

## 1. Covariance
    Cov(X, Y) = E[(X − μx)(Y − μy)]
For a vector x: **Σ = E[(x − μ)(x − μ)ᵀ]**. The diagonal holds the variances and the
off-diagonals hold the covariances.
Correlation ρ = Cov(X, Y) / (σx σy) ∈ [−1, 1]. A covariance matrix is always symmetric and
positive (semi-)definite: vᵀΣv ≥ 0 for every v.

## 2. Multivariate Gaussian
    N(x; μ, Σ) = det(2πΣ)^(−1/2) · exp(−½ (x − μ)ᵀ Σ⁻¹ (x − μ))
d² = (x − μ)ᵀ Σ⁻¹ (x − μ) is the squared **Mahalanobis distance**, which is distance measured
in "sigmas". The points with d = k form the k-σ **ellipse**. Its axes are the eigenvectors of
Σ and its half-lengths are k√λᵢ.

## 3. The most important identity in Kalman filtering
If x ~ N(μ, Σ) and y = A x + b, then

    y ~ N(A μ + b,  A Σ Aᵀ)

KF predict is exactly this with A = F (the motion model), plus Q for the noise.
**Prove it:** Cov(Ax) = E[A(x − μ)(x − μ)ᵀAᵀ] = A Σ Aᵀ.

## 4. Cholesky and sampling
Every SPD matrix Σ can be written Σ = L Lᵀ with L lower-triangular (like a square root).
If z ~ N(0, I), then μ + L z ~ N(μ, L I Lᵀ) = N(μ, Σ). That is how you sample. The UKF
uses L's columns to place its sigma points.

## Check yourself
1. Σ = [[4, 2.4], [2.4, 2]]: what are σx, σy and ρ?
2. Why must Σ be symmetric? What would a negative diagonal entry mean?
3. In 2-D, about 39% / 86% / 99% of samples fall inside the 1/2/3-σ ellipse, not 68/95/99.7%. Why?
4. Rotate x by R: what is the new covariance? Does det change?

Watch: 3Blue1Brown episodes 5–6 (determinant), 14 (eigenvectors). Read: Labbe ch. 5 (Multivariate Gaussians).
