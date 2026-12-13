/-
Copyright (c) 2026 Jonathan Pyles. All rights reserved.
Released under MIT license as described in the file LICENSE.
Authors: Jonathan Pyles
-/
import Mathlib.Tactic

/-!
# Proof A: Polynomial Near-Miss Valley Non-Existence & Reciprocal-Sum Bound

Formalizes the algebraic and arithmetic components of Theorem `thm:valleys` (SVH Series X):
1. The Beal reciprocal-sum bound `1/x + 1/y + 1/z ≤ 1` for all `x, y, z ≥ 3`.
2. The Mason–Stothers degree contradiction (given the Mason–Stothers degree inequality
   as an explicit hypothesis, with zero custom axioms).
3. Exact polynomial-valley residual expansions for `(3, 4, 11)` and `(3, 5, 7)`:
   - `(u^3 + 3k)^4 - (u^4 + 4ku)^3 = 6k^2 u^6 + 44k^3 u^3 + 81k^4`,
     with strictly negative quadratic discriminant `Δ_v = -8k^6 < 0` for `k ≠ 0`.
   - `(u^5 + 5k)^7 - (u^7 + 7ku^2)^5 = 35k^2 u^25 + 945k^3 u^20 + 9870k^4 u^15
     + 48818k^5 u^10 + 109375k^6 u^5 + 78125k^7`.
-/

namespace SvhBeal.ProofA

/-- For all Beal exponents `x, y, z ≥ 3`, the reciprocal sum satisfies `1/x + 1/y + 1/z ≤ 1`. -/
theorem reciprocal_sum_le_one {x y z : ℕ} (hx : 3 ≤ x) (hy : 3 ≤ y) (hz : 3 ≤ z) :
    (1 : ℚ) / x + 1 / y + 1 / z ≤ 1 := by
  have hx' : (3 : ℚ) ≤ x := by exact_mod_cast hx
  have hy' : (3 : ℚ) ≤ y := by exact_mod_cast hy
  have hz' : (3 : ℚ) ≤ z := by exact_mod_cast hz
  have h1 : (1 : ℚ) / x ≤ 1 / 3 := one_div_le_one_div_of_le (by norm_num) hx'
  have h2 : (1 : ℚ) / y ≤ 1 / 3 := one_div_le_one_div_of_le (by norm_num) hy'
  have h3 : (1 : ℚ) / z ≤ 1 / 3 := one_div_le_one_div_of_le (by norm_num) hz'
  linarith

/-- Step 1 of Proof A: combining `x·deg A ≤ D`, `y·deg B ≤ D`, `z·deg C ≤ D` with the
Mason–Stothers polynomial radical inequality `D + 1 ≤ deg A + deg B + deg C` yields a
contradiction for all Beal exponents `x, y, z ≥ 3`. -/
theorem mason_stothers_beal_contradiction {x y z dA dB dC D : ℕ}
    (hx : 3 ≤ x) (hy : 3 ≤ y) (hz : 3 ≤ z)
    (hA : x * dA ≤ D) (hB : y * dB ≤ D) (hC : z * dC ≤ D)
    (hMS : D + 1 ≤ dA + dB + dC) : False := by
  have hA3 : 3 * dA ≤ D := le_trans (Nat.mul_le_mul_right dA hx) hA
  have hB3 : 3 * dB ≤ D := le_trans (Nat.mul_le_mul_right dB hy) hB
  have hC3 : 3 * dC ≤ D := le_trans (Nat.mul_le_mul_right dC hz) hC
  omega

/-- Exact `(3, 4, 11)` polynomial-valley residual canceling both `u^12` and `12k·u^9`. -/
theorem valley_3411_residual {R : Type*} [CommRing R] (u k : R) :
    (u ^ 3 + 3 * k) ^ 4 - (u ^ 4 + 4 * k * u) ^ 3 =
      6 * k ^ 2 * u ^ 6 + 44 * k ^ 3 * u ^ 3 + 81 * k ^ 4 := by
  ring

/-- The quadratic in `v = u^3` for the `(3, 4, 11)` valley has exact discriminant `-8k^6`. -/
theorem valley_3411_discriminant {R : Type*} [CommRing R] (k : R) :
    (44 * k ^ 3) ^ 2 - 4 * (6 * k ^ 2) * (81 * k ^ 4) = -8 * k ^ 6 := by
  ring

/-- For any nonzero real shift `k ≠ 0`, the `(3, 4, 11)` valley residual is strictly positive
everywhere on `ℝ` (confirming the discrete positive bounce floor along real valleys). -/
theorem valley_3411_residual_pos {u k : ℝ} (hk : k ≠ 0) :
    0 < 6 * k ^ 2 * u ^ 6 + 44 * k ^ 3 * u ^ 3 + 81 * k ^ 4 := by
  have hsq :
      6 * (6 * k ^ 2 * u ^ 6 + 44 * k ^ 3 * u ^ 3 + 81 * k ^ 4) =
        (6 * k * u ^ 3 + 22 * k ^ 2) ^ 2 + 2 * k ^ 4 := by
    ring
  have hk4 : 0 < k ^ 4 := by positivity
  nlinarith [sq_nonneg (6 * k * u ^ 3 + 22 * k ^ 2)]

/-- Exact `(3, 5, 7)` polynomial-valley residual canceling both `u^35` and `35k·u^30`. -/
theorem valley_357_residual {R : Type*} [CommRing R] (u k : R) :
    (u ^ 5 + 5 * k) ^ 7 - (u ^ 7 + 7 * k * u ^ 2) ^ 5 =
      35 * k ^ 2 * u ^ 25 + 945 * k ^ 3 * u ^ 20 + 9870 * k ^ 4 * u ^ 15 +
        48818 * k ^ 5 * u ^ 10 + 109375 * k ^ 6 * u ^ 5 + 78125 * k ^ 7 := by
  ring

/-- Superelliptic genus arithmetic for `A^3 = Q_k(v)` (degree 5 in `v = u^5`, genus 4) and
`C^11 = P_k(u)` (degree 6 in `u`, genus 25 ≥ 15). -/
theorem valley_superelliptic_genera :
    (3 - 1) * (5 - 1) / 2 = 4 ∧ (11 - 1) * (6 - 1) / 2 = 25 := by
  norm_num

end SvhBeal.ProofA
