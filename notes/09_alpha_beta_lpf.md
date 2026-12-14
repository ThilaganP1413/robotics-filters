# Day 9 — Low-pass, alpha-beta, alpha-beta-gamma

These filters are not probabilistic: they have fixed gains and no covariance. They are cheap,
they are everywhere in embedded code, and they turn out to be the **steady-state Kalman
filter** (Day 12).

## 1. EMA / first-order low-pass
    y_k = y_{k−1} + a (z_k − y_{k−1})  =  (1 − a) y_{k−1} + a z_k
- It is a weighted average with exponentially decaying weights. Its "memory" is about 1/a samples.
- As an RC circuit: a = dt / (RC + dt) with RC = 1/(2π f_c). Signals slower than f_c pass;
  noise faster than f_c is attenuated.
- **Trade-off**: less noise means more **lag**. On a ramp with slope v it stays a constant
  v·dt·(1 − a)/a behind.

## 2. Alpha-beta (g-h filter)
Add a model: the target moves at constant velocity.
    predict:   x̂⁻ = x̂ + v̂ dt
    residual:  r = z − x̂⁻
    correct:   x̂ = x̂⁻ + α r,     v̂ = v̂ + (β/dt) r
Because velocity is in the model, **a ramp is tracked with zero steady-state lag**.
It still lags on acceleration. Alpha-beta-gamma adds acceleration to the model.

Choosing α and β: a larger α trusts the measurement more. Stability needs 0 < α < 1 and
0 < β < 4 − 2α. Benedict–Bordner tuning sets β = α²/(2 − α).

## 3. The big lesson
Every filter is **prediction from a model + correction from data**, weighted by trust.
The KF computes that weight (the gain) from the noise levels instead of you guessing it.

## Check yourself
1. Show that the EMA is the alpha-beta filter with β = 0 and v = 0.
2. Why can't any EMA track a ramp without lag?
3. Your sensor noise doubles. Should α go up or down?

Read: Labbe ch. 1 (The g-h Filter). It is exactly this chapter.
