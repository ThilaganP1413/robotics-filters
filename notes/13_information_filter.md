# Day 13 — Information Filter (IF)

## Canonical parameterisation
A Gaussian can be stored as moments (μ, Σ) or in information form:

    Ω = Σ⁻¹         (information matrix: "how much I know")
    ξ = Σ⁻¹ μ       (information vector)

Expand the exponent −½(x − μ)ᵀΣ⁻¹(x − μ) = −½ xᵀΩx + xᵀξ + const to see why these are natural.

## Equations
    Update:   Ω = Ω⁻ + Hᵀ R⁻¹ H
              ξ = ξ⁻ + Hᵀ R⁻¹ z
    Predict:  Ω⁻ = (F Ω⁻¹ Fᵀ + Q)⁻¹,   ξ⁻ = Ω⁻ F Ω⁻¹ ξ

## KF vs IF: a duality
| | KF (moments) | IF (information) |
|---|---|---|
| Predict | cheap (multiplies) | expensive (inversions) |
| Update | needs S⁻¹ | cheap, **additive** |
| No prior at all | can't write Σ = ∞ | Ω = 0 works fine |
| Many sensors | sequential updates | just sum their Hᵀ R⁻¹ H terms |

Where it is used: multi-sensor and decentralised fusion (each node adds its own term), and the
sparse information matrices of graph-SLAM (SEIF, factor graphs).

## Check yourself
1. Show that the IF update equals the KF update (use the matrix inversion lemma, or check numerically).
2. Fuse three scalar sensors with σ = 2, 4, 1. What is the fused σ?
3. Why is "start with no knowledge" easy in the IF but awkward in the KF?

Read: Thrun 3.5 (Information Filter); Labbe ch. 7 (Information filter section).
