# Day 6 — Derivatives, Taylor series, Jacobians

## 1. Derivative
f'(x) = lim (f(x + h) − f(x)) / h is the slope of f at x. The rules you need are the chain rule
(f(g(x)))' = f'(g(x)) g'(x) and the derivatives of sin, cos, atan2 and sqrt.
Numerically, the central difference (f(x + h) − f(x − h)) / 2h has error O(h²).

## 2. Partial derivatives
For f(x, y), ∂f/∂x is the derivative with respect to x while y is held fixed.

## 3. Taylor series (linearisation)
    f(x) ≈ f(x₀) + f'(x₀)(x − x₀) + ½ f''(x₀)(x − x₀)² + …
The **EKF keeps only the first-order term**. That approximation is accurate near x₀ and fails
when the uncertainty is wide or f bends a lot. This failure is why the UKF and PF exist.

## 4. Jacobian
For f: ℝⁿ → ℝᵐ, the Jacobian J (m×n) has Jᵢⱼ = ∂fᵢ/∂xⱼ. One **row per output** and one
**column per input**. The multivariate Taylor series is f(x) ≈ f(x₀) + J (x − x₀).
Combine this with Day 5: if x ~ N(x₀, Σ), then f(x) ≈ N(f(x₀), J Σ Jᵀ). **This is the EKF.**

Example (polar → Cartesian):
    f(r, φ) = [r cos φ, r sin φ]   →   J = [[cos φ, −r sin φ], [sin φ, r cos φ]]

## Your task
- `common/numdiff.hpp`: implement the central-difference Jacobian.
- `00_math/day06_jacobian.cpp`: Taylor functions, the polar Jacobian, and the range-bearing Jacobian.
  Analytic and numeric results must agree to < 1e-6.

## Check yourself
1. Derive ∂/∂x atan2(y, x) and ∂/∂y atan2(y, x).
2. What sizes are the Jacobians of h: ℝ³ → ℝ² and f: ℝ³ × ℝ² → ℝ³ (with respect to the state and to the control)?
3. Why would a numerical Jacobian of a bearing be wrong near ±π without wrapping?
