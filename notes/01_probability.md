# Day 1 — Probability basics

## 1. Random variable
A **random variable** X is a quantity whose value is uncertain.
- **Discrete**: finitely many values (die face, which corridor cell the robot is in).
  Described by a **PMF**: p(x) = P(X = x), with p(x) ≥ 0 and Σₓ p(x) = 1.
- **Continuous**: real values (robot position in metres).
  Described by a **PDF** p(x): P(a ≤ X ≤ b) = ∫ₐᵇ p(x) dx, with ∫ p(x) dx = 1.
  Note: p(x) is a *density*, so it can be > 1. Only areas are probabilities.

## 2. Joint, marginal, conditional
- **Joint**: p(x, y) = P(X = x AND Y = y)
- **Conditional**: p(x | y) = p(x, y) / p(y), i.e. "probability of x *given that* y is known"
- **Product rule**: p(x, y) = p(x | y) · p(y) = p(y | x) · p(x)
- **Sum rule (marginalisation)**: p(x) = Σ_y p(x, y) = Σ_y p(x | y) · p(y)
  (continuous: ∫ p(x | y) p(y) dy). This is the **law of total probability**.
- **Independence**: p(x, y) = p(x) · p(y), which is the same as p(x | y) = p(x).
- **Conditional independence**: p(x, y | z) = p(x | z) · p(y | z).
  Filters lean on this heavily: "given the current state, the new measurement
  does not depend on the old ones" (the Markov assumption, Day 7).

## 3. Worked example (two dice)
S = sum of two fair dice. There are 36 equally likely ordered pairs.
- P(S = 7) = 6/36 because (1,6),(2,5),(3,4),(4,3),(5,2),(6,1).
- In general P(S = s) = (6 − |s − 7|)/36 for s = 2..12.

A = "first die even", B = "S ≥ 9".
- P(A) = 1/2. P(B) = (4+3+2+1)/36 = 10/36.
- A and B: first ∈ {2,4,6} and sum ≥ 9 → (4,5),(4,6),(6,3),(6,4),(6,5),(6,6) = 6/36.
- P(B | A) = (6/36) / (1/2) = 12/36 = 1/3 ≠ P(B) ≈ 0.278 → **not independent**:
  knowing the first die is even makes a big sum more likely.

## 4. Why this matters for filters
| Rule | Becomes, later |
|---|---|
| Product rule → Bayes' theorem (Day 2) | Measurement **update** |
| Sum rule / total probability | Motion **predict** |
| Conditional independence | Lets the filter be *recursive* (keep only the latest belief) |

## Check yourself (answer in this file)
1. Why can a PDF value be 5 but a PMF value can't?
2. Roll a die. P(roll > 4 | roll is even) = ?
3. Prove P(B | A) = P(A | B)·P(B)/P(A) from the product rule alone. (This is Day 2!)

Watch: 3Blue1Brown "Bayes theorem, the geometry of changing beliefs" (preview for Day 2).
Read: Labbe, *Kalman and Bayesian Filters in Python*, ch. 2 (skim, it's tomorrow's topic).
Plot: `python3 tools/plot.py out/day01_two_dice.csv -x sum`
