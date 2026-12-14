# Day 8 — Histogram (discrete Bayes) filter

## Idea
Split the state space into N cells. The belief is an array bel[i] = P(robot in cell i), and
it can have **any shape**: several peaks, flat, skewed.

## Algorithm (Day 7 with sums instead of integrals)
    predict:  bel⁻[i] = Σⱼ P(xₖ = i | xₖ₋₁ = j, u) · bel[j]      (convolution with the motion kernel)
    update:   bel[i]  = η · P(z | xₖ = i) · bel⁻[i]

- Predict **blurs and shifts** the belief, so entropy goes up.
- Update **sharpens** it where the reading matches the map, so entropy goes down.

## Things to notice when you run it
- At k = 1, every door cell is equally likely: **multimodal**. A KF can't represent that.
- After a few door/wall patterns, a single peak survives and **global localization** succeeds.
- Cost is O(N) per update and O(N·kernel) per predict. With a 2-D or 3-D grid, N explodes
  (**curse of dimensionality**). This motivates Gaussians (KF) and particles (PF).

## Check yourself
1. Which line of code is the law of total probability? Which one is Bayes?
2. Why must the motion kernel sum to 1 but the likelihood need not?
3. A uniform prior and a sensor that's always 50/50: what is the posterior? Why?
4. How would you make this 2-D (x, y)? What happens to memory with heading added?

Read: Labbe ch. 2 (Discrete Bayes), Thrun 4.1 (Histogram filter).
