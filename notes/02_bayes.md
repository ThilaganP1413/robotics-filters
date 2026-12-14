# Day 2 — Bayes' theorem

## 1. Derivation (two lines)
Product rule both ways: p(x, z) = p(x | z) p(z) = p(z | x) p(x). Divide by p(z):

    p(x | z) = p(z | x) · p(x) / p(z)

| Term | Name | In a robot |
|---|---|---|
| p(x) | **prior** | belief about the state *before* the measurement |
| p(z \| x) | **likelihood** / sensor model | "if I were at x, how likely is this reading?" |
| p(z) = Σₓ p(z \| x) p(x) | **evidence**, normaliser η⁻¹ | just makes the posterior sum to 1 |
| p(x \| z) | **posterior** | belief *after* the measurement |

Filters usually write it as **p(x | z) = η · p(z | x) · p(x)**: multiply, then normalise.

## 2. Worked example: medical test
Prior P(D) = 0.01, P(+ | D) = 0.9, P(+ | ¬D) = 0.05.

    P(+)     = 0.9·0.01 + 0.05·0.99 = 0.0585
    P(D | +) = 0.009 / 0.0585 ≈ 0.154

Even a good test gives only 15% here, because the prior is tiny (the **base-rate effect**).
A second positive test? Use 0.154 as the new prior → ≈ 0.766. **Yesterday's posterior is
today's prior**. That sentence *is* a recursive filter.

## 3. Worked example: robot door (Thrun ch. 2)
bel(open) = 0.5, P(z=open | open) = 0.6, P(z=open | closed) = 0.2.

    bel'(open) = 0.6·0.5 / (0.6·0.5 + 0.2·0.5) = 0.75

## 4. Many hypotheses (discrete Bayes)
For cells i = 1..N: posterior[i] = likelihood[i] · prior[i] / Σⱼ likelihood[j] · prior[j].
The likelihood vector doesn't need to sum to 1. It isn't a distribution over x.

## 5. Odds form (handy intuition)
posterior odds = likelihood ratio × prior odds. Medical test: (0.01/0.99)·(0.9/0.05) = 0.18
→ P = 0.18/1.18 = 0.154. In log-odds, evidence just **adds** (occupancy grids use this).

## Check yourself
1. Derive Bayes from the product rule without looking.
2. Medical test: what prior would make P(D | +) = 0.5?
3. Why can't the likelihood vector be "normalised over x"? What does it sum over?
4. Door robot: after 10 "open" readings, what's bel(open)? Why does it never reach exactly 1?

Watch: 3Blue1Brown "Bayes theorem". Read: Labbe ch. 2 (Discrete Bayes), Thrun 2.1–2.4.
