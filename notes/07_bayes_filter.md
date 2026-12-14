# Day 7 — The recursive Bayes filter (write this from memory!)

Fill in every blank yourself first. Only then compare with Thrun ch. 2.4 / Labbe ch. 2.

## 1. State-space model
- State x_k: ______________________
- Control u_k: ______________________
- Measurement z_k: ______________________
- Motion model p(x_k | x_{k−1}, u_k): ______________________
- Measurement model p(z_k | x_k): ______________________
- Additive-noise form: x_k = f(x_{k−1}, u_k) + w_k,   z_k = h(x_k) + v_k

## 2. Markov assumptions
1. Given x_{k−1} and u_k, x_k does not depend on __________.
2. Given x_k, z_k does not depend on __________.
Why do these let us keep only one belief instead of the whole history? ______________

## 3. Belief
bel(x_k) = p(x_k | z_{1:k}, u_{1:k})

## 4. The two steps
**Predict** (uses the law of total probability, Day 1):

    bel⁻(x_k) = ∫ p(x_k | x_{k−1}, u_k) · bel(x_{k−1}) dx_{k−1}

**Update** (uses Bayes' theorem, Day 2):

    bel(x_k) = η · p(z_k | x_k) · bel⁻(x_k)

## 5. Every filter in this course is this algorithm with a different way to represent bel
| Filter | Belief representation | Predict | Update |
|---|---|---|---|
| Histogram | ______ | ______ | ______ |
| KF | ______ | ______ | ______ |
| EKF | ______ | ______ | ______ |
| UKF | ______ | ______ | ______ |
| Particle | ______ | ______ | ______ |
| Information | ______ | ______ | ______ |

(Come back and fill rows in as you learn each filter.)

## Check yourself
1. Derive the predict equation from the sum rule plus Markov assumption 1.
2. Derive the update equation from Bayes plus Markov assumption 2.
3. What breaks if the sensor noise at step k is correlated with the noise at step k−1?
