# Day 4 — Linear algebra I

## 1. Vectors and matrices
- A column vector x ∈ ℝⁿ stacks the numbers of a state, e.g. x = [position, velocity]ᵀ.
- An m×n matrix A maps ℝⁿ → ℝᵐ: y = A x.
- **Product** (AB)ᵢⱼ = Σₖ Aᵢₖ Bₖⱼ. The inner sizes must match: (m×n)(n×p) = m×p.
  It is **not commutative** (AB ≠ BA in general), but it is associative: (AB)C = A(BC).
- **Transpose**: (Aᵀ)ᵢⱼ = Aⱼᵢ, and (AB)ᵀ = BᵀAᵀ.
- **Identity** I: AI = IA = A.
- **Inverse**: A⁻¹A = I. It exists only for square matrices with det(A) ≠ 0.
  For 2×2: [[a, b], [c, d]]⁻¹ = 1/(ad − bc) · [[d, −b], [−c, a]].
- **Symmetric**: A = Aᵀ. Every covariance matrix is symmetric.

## 2. Gauss-Jordan elimination (how to invert any n×n)
Write [A | I]. Use row operations (swap rows, scale a row, add a multiple of one row to
another) to turn the left half into I. The right half is then A⁻¹. Partial pivoting
means always using the row with the largest |value| in the current column as the pivot.
It avoids dividing by 0 or by tiny numbers.

Do one 3×3 example by hand before coding it.

## 3. Why we need this
A KF state with position and velocity in 2-D is a 4-vector, and its uncertainty is a 4×4
matrix. Every KF equation is just +, ×, ᵀ and ⁻¹ on these matrices.

## Your task
Implement everything marked TODO in `common/matrix.hpp` until
`./build/00_math_day04_matrix_test` prints PASS for every non-[Day5] line.

## Check yourself
1. If A is 2×3 and B is 3×4, what is the size of AB? Does BA exist?
2. Show (AB)⁻¹ = B⁻¹A⁻¹.
3. Why does Gauss-Jordan need pivoting for [[0, 1], [1, 0]]?

Watch: 3Blue1Brown "Essence of Linear Algebra", episodes 1–4 and 7 (inverse).
