/-
Copyright (c) 2026 Jonathan Pyles. All rights reserved.
Released under MIT license as described in the file LICENSE.
Authors: Jonathan Pyles
-/
import Mathlib.Tactic
import Mathlib.Analysis.SpecialFunctions.Pow.Real
import Mathlib.Analysis.SpecialFunctions.Log.Base

/-!
# Proof D: Proof-Collision Inversion & Tier-3 / Tier-4 Analytic Thresholds

Formalizes Theorem `thm:inversion` (SVH Series X) and the zero-`O(·)` constant propagation
engine (SVH Series VII & VIII):
1. Exact AM–GM lower bound `Q = a^2 + ab + b^2 ≥ (3/4)(a + b)^2` and cubed bound
   `Q^3 ≥ (27/64) M^6`.
2. Exact `2^12` cancellation in the tightest surviving 2-adic branch (`k = 3`: `c_4 = 16Q`,
   `N = 4R`), yielding `M^6 ≤ (64/27) · 4^η · C_0 · R^(6 + η)`.
3. Proof-Collision Inversion: combining `R < M^S_max` with restricted Modified Szpiro forces
   `M^(6 - S_max(6 + η)) < (64/27) · 4^η · C_0`, and both multiplicative and `log_10` closure
   criteria forcing every counterexample below `M_floor`.
4. Exact rational Tier-3 / Tier-4 / Post-`(3,3,p)` thresholds (`71/105`, `630/71`, `176/71`,
   `62/105`, `103/156`, `28/39`) and an exact integer-power certification of the Tier-3 closure
   threshold `C_0 ≤ 7.2 · 10^20` at `6 + η = 8`, `M_floor = 10^38`.
-/

namespace SvhBeal.ProofD

/-- Exact AM–GM lower bound `Q = a^2 + ab + b^2 ≥ (3/4)(a + b)^2` for all reals `a, b`. -/
theorem Q_ge_three_fourths_M_sq (a b : ℝ) :
    (3 / 4 : ℝ) * (a + b) ^ 2 ≤ a ^ 2 + a * b + b ^ 2 := by
  nlinarith [sq_nonneg (a - b)]

/-- Exact cubed bound `Q^3 ≥ (27/64) M^6` feeding the lower vise jaw of Proof D. -/
theorem Q_cube_ge (a b : ℝ) :
    (27 / 64 : ℝ) * (a + b) ^ 6 ≤ (a ^ 2 + a * b + b ^ 2) ^ 3 := by
  have hQ : (3 / 4 : ℝ) * (a + b) ^ 2 ≤ a ^ 2 + a * b + b ^ 2 := Q_ge_three_fourths_M_sq a b
  have hM : 0 ≤ (3 / 4 : ℝ) * (a + b) ^ 2 := by positivity
  have hpow : ((3 / 4 : ℝ) * (a + b) ^ 2) ^ 3 ≤ (a ^ 2 + a * b + b ^ 2) ^ 3 :=
    pow_le_pow_left₀ hM hQ 3
  have hlhs : ((3 / 4 : ℝ) * (a + b) ^ 2) ^ 3 = (27 / 64 : ℝ) * (a + b) ^ 6 := by ring
  linarith

/-- Exact `2^12` cancellation in the tightest surviving 2-adic branch (`k = 3`: `c_4 = 16Q`,
`N = 4R`) under restricted Modified Szpiro `c_4^3 ≤ C_0 · N^(6 + η)`. -/
theorem exact_2_pow_12_cancellation {M Q R C0 η : ℝ}
    (hR : 0 < R)
    (hQ : (27 / 64 : ℝ) * M ^ 6 ≤ Q ^ 3)
    (hSzpiro : (16 * Q) ^ 3 ≤ C0 * (4 * R) ^ (6 + η)) :
    M ^ 6 ≤ (64 / 27 : ℝ) * (4 : ℝ) ^ η * C0 * R ^ (6 + η) := by
  have h4pos : (0 : ℝ) < 4 := by norm_num
  have hmul : (4 * R) ^ (6 + η) = (4 : ℝ) ^ (6 + η) * R ^ (6 + η) :=
    Real.mul_rpow h4pos.le hR.le
  have h4add : (4 : ℝ) ^ (6 + η) = (4 : ℝ) ^ (6 : ℝ) * (4 : ℝ) ^ η :=
    Real.rpow_add h4pos 6 η
  have h4six : (4 : ℝ) ^ (6 : ℝ) = 4096 := by norm_num
  have hc4 : (16 * Q) ^ 3 = 4096 * Q ^ 3 := by ring
  rw [hc4, hmul, h4add, h4six] at hSzpiro
  nlinarith

/-- Core Proof-Collision Inversion inequality: combining `R < M^S_max` with exact `2^12`
cancellation yields `M^(6 - S_max(6 + η)) < (64/27) · 4^η · C_0`. -/
theorem proof_collision_inversion {M Q R C0 η Smax : ℝ}
    (hM : 0 < M) (hR : 0 < R) (hC0 : 0 < C0) (hExp : 0 < 6 + η)
    (hQ : (27 / 64 : ℝ) * M ^ 6 ≤ Q ^ 3)
    (hSzpiro : (16 * Q) ^ 3 ≤ C0 * (4 * R) ^ (6 + η))
    (hRad : R < M ^ Smax) :
    M ^ (6 - Smax * (6 + η)) < (64 / 27 : ℝ) * (4 : ℝ) ^ η * C0 := by
  have hstep := exact_2_pow_12_cancellation hR hQ hSzpiro
  have hRpow : R ^ (6 + η) < (M ^ Smax) ^ (6 + η) :=
    Real.rpow_lt_rpow hR.le hRad hExp
  have hMpow : (M ^ Smax) ^ (6 + η) = M ^ (Smax * (6 + η)) :=
    (Real.rpow_mul hM.le Smax (6 + η)).symm
  rw [hMpow] at hRpow
  have hcoeff : 0 < (64 / 27 : ℝ) * (4 : ℝ) ^ η * C0 := by positivity
  have hstrict : M ^ 6 < (64 / 27 : ℝ) * (4 : ℝ) ^ η * C0 * M ^ (Smax * (6 + η)) := by
    calc
      M ^ 6 ≤ (64 / 27 : ℝ) * (4 : ℝ) ^ η * C0 * R ^ (6 + η) := hstep
      _ < (64 / 27 : ℝ) * (4 : ℝ) ^ η * C0 * M ^ (Smax * (6 + η)) :=
        mul_lt_mul_of_pos_left hRpow hcoeff
  have hM6 : M ^ (6 : ℝ) = M ^ 6 := by norm_num
  have hsplit : M ^ (6 - Smax * (6 + η)) * M ^ (Smax * (6 + η)) = M ^ 6 := by
    rw [← Real.rpow_add hM]
    have hex : 6 - Smax * (6 + η) + Smax * (6 + η) = (6 : ℝ) := by ring
    rw [hex, hM6]
  have hposM : 0 < M ^ (Smax * (6 + η)) := Real.rpow_pos_of_pos hM _
  have hmul_lt : M ^ (6 - Smax * (6 + η)) * M ^ (Smax * (6 + η)) <
      ((64 / 27 : ℝ) * (4 : ℝ) ^ η * C0) * M ^ (Smax * (6 + η)) := by
    linarith
  exact lt_of_mul_lt_mul_right hmul_lt hposM.le

/-- Multiplicative Proof-Collision Closure: if `6 - S_max(6 + η) > 0` and
`(64/27) · 4^η · C_0 ≤ M_floor^(6 - S_max(6 + η))`, every solution lies below `M_floor`. -/
theorem proof_collision_forces_below_floor {M Q R C0 η Smax Mfloor : ℝ}
    (hM : 0 < M) (hR : 0 < R) (hC0 : 0 < C0) (hFloor : 0 < Mfloor)
    (hExp : 0 < 6 + η) (hGap : 0 < 6 - Smax * (6 + η))
    (hQ : (27 / 64 : ℝ) * M ^ 6 ≤ Q ^ 3)
    (hSzpiro : (16 * Q) ^ 3 ≤ C0 * (4 * R) ^ (6 + η))
    (hRad : R < M ^ Smax)
    (hCollide : (64 / 27 : ℝ) * (4 : ℝ) ^ η * C0 ≤ Mfloor ^ (6 - Smax * (6 + η))) :
    M < Mfloor := by
  have hinv := proof_collision_inversion hM hR hC0 hExp hQ hSzpiro hRad
  have hlt : M ^ (6 - Smax * (6 + η)) < Mfloor ^ (6 - Smax * (6 + η)) :=
    lt_of_lt_of_le hinv hCollide
  by_contra hnot
  push Not at hnot
  have hge : Mfloor ^ (6 - Smax * (6 + η)) ≤ M ^ (6 - Smax * (6 + η)) :=
    Real.rpow_le_rpow hFloor.le hnot hGap.le
  linarith

/-- Logarithmic (`log_10`) Proof-Collision Inversion formula (`eq:invert` in SVH Series X):
`log_10 C_0 ≤ (6 - S_max(6 + η)) log_10 M_floor - log_10((64/27) · 4^η)` forces `M < M_floor`. -/
theorem proof_collision_log10_closure {M Q R C0 η Smax Mfloor : ℝ}
    (hM : 0 < M) (hR : 0 < R) (hC0 : 0 < C0) (hFloor : 0 < Mfloor)
    (hExp : 0 < 6 + η) (hGap : 0 < 6 - Smax * (6 + η))
    (hQ : (27 / 64 : ℝ) * M ^ 6 ≤ Q ^ 3)
    (hSzpiro : (16 * Q) ^ 3 ≤ C0 * (4 * R) ^ (6 + η))
    (hRad : R < M ^ Smax)
    (hLog : Real.logb 10 C0 ≤
      (6 - Smax * (6 + η)) * Real.logb 10 Mfloor -
        Real.logb 10 ((64 / 27 : ℝ) * (4 : ℝ) ^ η)) :
    M < Mfloor := by
  have h10 : (1 : ℝ) < 10 := by norm_num
  have hKpos : 0 < (64 / 27 : ℝ) * (4 : ℝ) ^ η := by positivity
  have hLHS : Real.logb 10 ((64 / 27 : ℝ) * (4 : ℝ) ^ η * C0) =
      Real.logb 10 ((64 / 27 : ℝ) * (4 : ℝ) ^ η) + Real.logb 10 C0 :=
    Real.logb_mul hKpos.ne' hC0.ne'
  have hRHS : Real.logb 10 (Mfloor ^ (6 - Smax * (6 + η))) =
      (6 - Smax * (6 + η)) * Real.logb 10 Mfloor :=
    Real.logb_rpow_eq_mul_logb_of_pos hFloor
  have hlog_le : Real.logb 10 ((64 / 27 : ℝ) * (4 : ℝ) ^ η * C0) ≤
      Real.logb 10 (Mfloor ^ (6 - Smax * (6 + η))) := by
    linarith
  have hCollide : (64 / 27 : ℝ) * (4 : ℝ) ^ η * C0 ≤ Mfloor ^ (6 - Smax * (6 + η)) := by
    rwa [Real.logb_le_logb h10 (by positivity) (Real.rpow_pos_of_pos hFloor _)] at hlog_le
  exact proof_collision_forces_below_floor hM hR hC0 hFloor hExp hGap hQ hSzpiro hRad hCollide

/-- Exact rational Tier-3 (`(3, 5, 7)`), Tier-4 (`(3, 3, p)` boundary), and Post-`(3, 3, p)`
(`(3, 4, 13)`) thresholds appearing in SVH Series VIII–X. -/
theorem exact_tier_thresholds :
    ((1 : ℚ) / 3 + 1 / 5 + 1 / 7 = 71 / 105) ∧
    ((6 : ℚ) / (71 / 105) = 630 / 71) ∧
    ((630 : ℚ) / 71 > 88732 / 10000) ∧
    ((176 : ℚ) / 71 > 24788 / 10000) ∧
    ((6 : ℚ) - 8 * (71 / 105) = 62 / 105) ∧
    ((6 : ℚ) / (2 / 3) = 9) ∧
    ((1 : ℚ) / 3 + 1 / 4 + 1 / 13 = 103 / 156) ∧
    ((6 : ℚ) - 8 * (103 / 156) = 28 / 39) := by
  norm_num

/-- Exact certified numeric bound for Tier 3 at `6 + η = 8` (`η = 2`), `S_max = 71/105`,
`M_floor = 10^38`: any constant `C_0 ≤ 7.2 · 10^20` (matching `10^20.8592 ≈ 7.23 × 10^20`)
satisfies `(64/27) · 4^2 · C_0 ≤ (10^38)^(62/105)` with zero floating-point approximation. -/
theorem tier3_at_eta_2_certified_bound :
    (1024 * (72 * 10 ^ 19 : ℕ)) ^ 105 ≤ 27 ^ 105 * (10 ^ 38) ^ 62 := by
  norm_num

end SvhBeal.ProofD
