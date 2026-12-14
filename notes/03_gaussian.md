# Day 3 — Expectation, variance, Gaussians

## 1. Expectation and variance
- E[X] = Σ x p(x)  (continuous: ∫ x p(x) dx): the mean μ.
- Var[X] = E[(X − μ)²] = E[X²] − μ²: the spread. σ = √Var is the standard deviation.
- Rules: E[aX + b] = aE[X] + b,  Var[aX + b] = a² Var[X].
- If X, Y are independent: Var[X + Y] = Var[X] + Var[Y].
- Sample estimates: mean = Σx/N, variance = Σ(x − mean)²/(N − 1). We use N − 1 because the
  mean was estimated from the same data, which makes the deviations a bit too small.

## 2. The Gaussian (normal) distribution
    N(x; μ, σ²) = 1/√(2πσ²) · exp(−(x − μ)² / (2σ²))
About 68% of samples fall within ±1σ, 95% within ±2σ, 99.7% within ±3σ. We use Gaussians
because (a) many small errors add up to one (central limit theorem), and (b) the two
operations below keep a Gaussian Gaussian, so a filter only has to store μ and σ².

## 3. Product of two Gaussians → KF **update**
N(μ₁, σ₁²) · N(μ₂, σ₂²) ∝ N(μ, σ²) with

    μ  = (σ₂² μ₁ + σ₁² μ₂) / (σ₁² + σ₂²)
    σ² = σ₁² σ₂² / (σ₁² + σ₂²)          ⇔   1/σ² = 1/σ₁² + 1/σ₂²

**Derive it:** multiply the exponents, collect the x² and x terms, and complete the square.
Rewrite it with K = σ₁² / (σ₁² + σ₂²):

    μ = μ₁ + K (μ₂ − μ₁),     σ² = (1 − K) σ₁²

This is the Kalman filter update: K is the **Kalman gain** and μ₂ − μ₁ is the **innovation**.

## 4. Sum of Gaussians → KF **predict**
If X ~ N(μ₁, σ₁²) and the motion U ~ N(μ₂, σ₂²) are independent, then X + U ~ N(μ₁ + μ₂, σ₁² + σ₂²).
Moving adds uncertainty. Measuring removes it.

## Check yourself
1. Var[3X + 7] if Var[X] = 2?
2. Fuse N(10, 4) with N(12, 1) by hand. Which input is the result closer to, and why?
3. What happens to the fused mean if σ₂² → ∞? If σ₂² → 0?
4. Why is the fused variance always smaller than *both* inputs?

Read: Labbe ch. 3 (Probabilities, Gaussians) and ch. 4 (One-Dimensional Kalman Filters, intro).
