# Day 22 — Rotations and quaternions

## 1. Rotation matrices (SO(3))
R is 3×3 with RᵀR = I and det R = +1. It maps body → world: v_w = R v_b, and its inverse is Rᵀ.
Composition is multiplication: R_ac = R_ab R_bc. Order matters.

## 2. Euler angles (ZYX: yaw ψ, pitch θ, roll φ)
R = Rz(ψ) Ry(θ) Rx(φ). They are intuitive but have a singularity at θ = ±90°, where roll and yaw
rotate about the same axis: **gimbal lock**. The Euler-angle rates blow up there (look for the
1/cos θ term in complementary.cpp).

## 3. Axis-angle and the rotation vector
A rotation by angle α about the unit axis u gives the rotation vector φ = α u (3 numbers).
**Exp** turns φ into R (Rodrigues' formula), and Log goes back. The ESKF uses φ as its small
"error angle" δθ.

## 4. Quaternions
q = (w, x, y, z) = (cos(α/2), sin(α/2) u), with |q| = 1.
- Product (Hamilton): (p ⊗ q) has w = p_w q_w − p_v·q_v and v = p_w q_v + q_w p_v + p_v × q_v
- Conjugate q* = (w, −v) is the inverse for unit q.
- Rotating a vector: (0, v') = q ⊗ (0, v) ⊗ q*
- q and −q are the same rotation (the **double cover**).
- Kinematics: q̇ = ½ q ⊗ (0, ω_body), so over one step q ← q ⊗ Exp(ω dt).
- Advantages: no singularity, 4 numbers, cheap to normalise. Renormalise after integrating.

## 5. Conventions bite
Hamilton vs JPL ordering, body→world vs world→body, and ZYX vs XYZ Euler. **This course
uses Hamilton, body→world, ZYX** (the same as Eigen and Solà). Write them on a sticky note.

## Your task
Implement `Quat` in `08_attitude/quat_basics.cpp` until every test passes.

## Check yourself
1. Why α/2 in the quaternion?
2. Show q ⊗ (0, v) ⊗ q* gives a pure quaternion (w = 0).
3. Find two different (roll, yaw) pairs with pitch = 90° that give the same R.

Read: Solà, "Quaternion kinematics for the ESKF", §1–2 and §4.1. 3Blue1Brown/Ben Eater "Visualizing quaternions" (interactive).
