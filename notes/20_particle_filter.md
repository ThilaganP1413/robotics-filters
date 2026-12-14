# Days 20–21 — Particle filter and Monte Carlo Localization

## 1. Monte Carlo
Represent a distribution by samples: E[g(x)] ≈ (1/N) Σ g(xᵢ). The error shrinks like 1/√N,
**independent of dimension** in principle. In practice you need enough particles near the truth.

## 2. Importance sampling
You want samples from the posterior p, but you can only sample from a proposal q. Sample
from q and weight each sample by wᵢ ∝ p(xᵢ)/q(xᵢ). In the bootstrap PF, q is the motion
model, so the weight reduces to **the likelihood p(z | xᵢ)**.

## 3. Bootstrap particle filter (= MCL in robotics)
    for each particle:  xᵢ ~ p(x | xᵢ, u)        (sample the motion model: add noise!)
                        wᵢ ∝ wᵢ · p(z | xᵢ)       (measurement likelihood)
    normalise weights
    if N_eff = 1/Σwᵢ² < N/2:  resample

## 4. Resampling
- Without it, after a few steps one particle carries all the weight (**degeneracy**).
- **Low-variance / systematic** resampling: a single random number and N evenly spaced
  pointers. It is O(N), has low variance, and keeps the particle set if all weights are equal.
- Resampling too often loses diversity (**sample impoverishment**). Too little motion noise
  makes all particles collapse onto one wrong pose (**particle deprivation**).

## 5. Things a KF can't do and MCL can
- **Global localisation**: start uniform over the map.
- **Multimodal belief**: symmetric places in the map give several clusters.
- **Kidnapped robot**: add a few random particles (augmented MCL, Thrun Table 8.3) so it can recover.

## 6. Estimate
The weighted mean (circular for θ) is fine once the belief is unimodal. For a multimodal
belief, report the best cluster instead.

## Check yourself
1. Why is the weight just the likelihood when the proposal is the motion model?
2. Why compute weights in the log domain?
3. Is the PF consistent (NEES ≈ 3) with N = 100? With N = 5000?
4. Why does dimension hurt particle filters in practice (think 15-D ESKF)?

Read: Thrun ch. 4.3 (particle filter), ch. 8.3 (MCL). Labbe ch. 12 (Particle Filters).
