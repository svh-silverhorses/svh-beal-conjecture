/-
Copyright (c) 2026 Jonathan Pyles (SVH — Silver Horses). All rights reserved.
Released under MIT license as described in the file LICENSE.md.
Authors: Jonathan Pyles

SVH Unified Hypergeometric & Mathlib4 Synthesis — Formal Verification of the
8 Named Comparative Atlas & Unified Textbook Structural Laws (Category C → Category A):

  Part I — Comparative Theorem Benchmark Atlas (5 Theorems: M.1, M.2, S.1, S.2, S.3)
    1. `atlas_M1_parsability_gradient`
    2. `atlas_M2_weighted_am_gm_balance_penalty`
    3. `atlas_S1_2d_pareto_frontier`
    4. `atlas_S2_3d_pareto_frontier`
    5. `atlas_S3_complementarity_multiplier`

  Part II — Unified Textbook on Rational Argand Clocks (3 Structural Laws)
    6. `textbook_asymptote_midpoint_tangent_law`
    7. `textbook_newsvendor_scale_unification_and_reciprocal_mirror`
    8. `textbook_dual_scale_clock_and_countability_law`
-/
import Mathlib.Tactic
import Mathlib.Analysis.SpecialFunctions.Log.Deriv
import Mathlib.Analysis.SpecialFunctions.Pow.Real
import Mathlib.Analysis.MeanInequalities
import Mathlib.Algebra.Polynomial.Basic

namespace SvhUnified.AtlasAndTextbookLaws

/-! ## Part I — Five Metamathematical Theorems of the Comparative Benchmark Atlas -/

/-- **Atlas Theorem M.1 (Parsability Gradient Law):**
Holding verification and traceability fixed:
1. The prerequisite-tier contribution `30 * ((6 - D) / 5)` has exact constant derivative `-6`.
2. For all `α > 0`, `L₀ > 0`, and `L > 0`, the logarithmic compactness contribution
   `20 / (1 + α * log (1 + L / L₀))` has exact strictly negative derivative
   `-20 * α / ((1 + α * log (1 + L / L₀))^2 * (L₀ + L)) < 0`. -/
theorem atlas_M1_parsability_gradient (α L₀ L D : ℝ)
    (hα : 0 < α) (hL₀ : 0 < L₀) (hL : 0 < L) :
    HasDerivAt (fun d : ℝ => 30 * ((6 - d) / 5)) (-6) D ∧
    HasDerivAt (fun x : ℝ => 20 / (1 + α * Real.log (1 + x / L₀)))
      (-(20 * α) / ((1 + α * Real.log (1 + L / L₀)) ^ 2 * (L₀ + L))) L ∧
    (-(20 * α) / ((1 + α * Real.log (1 + L / L₀)) ^ 2 * (L₀ + L)) < 0) := by
  have hL₀_ne : L₀ ≠ 0 := ne_of_gt hL₀
  have harg_pos : 0 < 1 + L / L₀ := by positivity
  have harg_ne : 1 + L / L₀ ≠ 0 := ne_of_gt harg_pos
  have hlog_nonneg : 0 ≤ Real.log (1 + L / L₀) :=
    Real.log_nonneg (by linarith [div_pos hL hL₀])
  have hdenom_pos : 0 < 1 + α * Real.log (1 + L / L₀) := by nlinarith
  have hdenom_ne : 1 + α * Real.log (1 + L / L₀) ≠ 0 := ne_of_gt hdenom_pos
  have hsum_pos : 0 < L₀ + L := by linarith
  have hsum_ne : L₀ + L ≠ 0 := ne_of_gt hsum_pos
  refine ⟨?_, ?_, ?_⟩
  · have h1 : HasDerivAt (fun d : ℝ => 6 - d) (-1) D := (hasDerivAt_id D).const_sub (6 : ℝ)
    have h2 : HasDerivAt (fun d : ℝ => (6 - d) / 5) (-1 / 5) D := h1.div_const 5
    have h3 : HasDerivAt (fun d : ℝ => 30 * ((6 - d) / 5)) (30 * (-1 / 5)) D := h2.const_mul 30
    convert h3 using 1; norm_num
  · have h_lin : HasDerivAt (fun x : ℝ => 1 + x / L₀) (1 / L₀) L :=
      ((hasDerivAt_id L).div_const L₀).const_add (1 : ℝ)
    have h_log : HasDerivAt (fun x : ℝ => Real.log (1 + x / L₀))
        ((1 / L₀) / (1 + L / L₀)) L := h_lin.log harg_ne
    have h_den : HasDerivAt (fun x : ℝ => 1 + α * Real.log (1 + x / L₀))
        (α * ((1 / L₀) / (1 + L / L₀))) L :=
      (h_log.const_mul α).const_add (1 : ℝ)
    have h_inv : HasDerivAt (fun x : ℝ => (1 + α * Real.log (1 + x / L₀))⁻¹)
        (-(α * ((1 / L₀) / (1 + L / L₀))) / (1 + α * Real.log (1 + L / L₀)) ^ 2) L :=
      h_den.inv hdenom_ne
    have h_mul : HasDerivAt (fun x : ℝ => 20 * (1 + α * Real.log (1 + x / L₀))⁻¹)
        (20 * (-(α * ((1 / L₀) / (1 + L / L₀))) / (1 + α * Real.log (1 + L / L₀)) ^ 2)) L :=
      h_inv.const_mul 20
    have h_fun : (fun x : ℝ => 20 / (1 + α * Real.log (1 + x / L₀))) =
        (fun x : ℝ => 20 * (1 + α * Real.log (1 + x / L₀))⁻¹) := by
      funext x; ring
    rw [h_fun]
    convert h_mul using 1
    field_simp [hL₀_ne, harg_ne, hdenom_ne, hsum_ne]
  · have hnum : 0 < 20 * α := by linarith
    have hden : 0 < (1 + α * Real.log (1 + L / L₀)) ^ 2 * (L₀ + L) := by positivity
    exact div_neg_of_neg_of_pos (neg_lt_zero.mpr hnum) hden

/-- **Atlas Theorem M.2 (Weighted AM–GM Balance Penalty):**
For every strictly positive pillar triple `(P, R, T)` and interior simplex weights
`(wP, wR, wT)` (`wP, wR, wT > 0`, `wP + wR + wT = 1`), the Nash/Cobb–Douglas geometric
utility never exceeds linear weighted utility:
`P^wP * R^wR * T^wT ≤ wP * P + wR * R + wT * T`,
with exact equality if and only if `P = R ∧ R = T`. -/
theorem atlas_M2_weighted_am_gm_balance_penalty (P R T wP wR wT : ℝ)
    (hP : 0 < P) (hR : 0 < R) (hT : 0 < T)
    (hwP : 0 < wP) (hwR : 0 < wR) (hwT : 0 < wT)
    (hw : wP + wR + wT = 1) :
    P ^ wP * R ^ wR * T ^ wT ≤ wP * P + wR * R + wT * T ∧
    (P ^ wP * R ^ wR * T ^ wT = wP * P + wR * R + wT * T ↔ P = R ∧ R = T) := by
  set M := wP * P + wR * R + wT * T
  have hM : 0 < M := by positivity
  have hP_div : 0 < P / M := div_pos hP hM
  have hR_div : 0 < R / M := div_pos hR hM
  have hT_div : 0 < T / M := div_pos hT hM
  have hG_pos : 0 < P ^ wP * R ^ wR * T ^ wT := by positivity
  have hlogG : Real.log (P ^ wP * R ^ wR * T ^ wT) =
      wP * Real.log P + wR * Real.log R + wT * Real.log T := by
    rw [Real.log_mul (by positivity) (by positivity),
        Real.log_mul (by positivity) (by positivity),
        Real.log_rpow hP, Real.log_rpow hR, Real.log_rpow hT]
  have hlog_ratio : Real.log ((P ^ wP * R ^ wR * T ^ wT) / M) =
      wP * Real.log (P / M) + wR * Real.log (R / M) + wT * Real.log (T / M) := by
    rw [Real.log_div (ne_of_gt hG_pos) (ne_of_gt hM), hlogG,
        Real.log_div (ne_of_gt hP) (ne_of_gt hM),
        Real.log_div (ne_of_gt hR) (ne_of_gt hM),
        Real.log_div (ne_of_gt hT) (ne_of_gt hM)]
    have h1 : wP * Real.log M + wR * Real.log M + wT * Real.log M = Real.log M := by
      calc wP * Real.log M + wR * Real.log M + wT * Real.log M
          = (wP + wR + wT) * Real.log M := by ring
        _ = 1 * Real.log M := by rw [hw]
        _ = Real.log M := one_mul _
    linarith
  have h1 : Real.log (P / M) ≤ P / M - 1 := Real.log_le_sub_one_of_pos hP_div
  have h2 : Real.log (R / M) ≤ R / M - 1 := Real.log_le_sub_one_of_pos hR_div
  have h3 : Real.log (T / M) ≤ T / M - 1 := Real.log_le_sub_one_of_pos hT_div
  have hsum_zero : wP * (P / M - 1) + wR * (R / M - 1) + wT * (T / M - 1) = 0 := by
    have hM_ne : M ≠ 0 := ne_of_gt hM
    have : wP * (P / M) + wR * (R / M) + wT * (T / M) = 1 := by
      calc wP * (P / M) + wR * (R / M) + wT * (T / M)
          = (wP * P + wR * R + wT * T) / M := by ring
        _ = M / M := rfl
        _ = 1 := div_self hM_ne
    linarith
  have hlog_le : Real.log ((P ^ wP * R ^ wR * T ^ wT) / M) ≤ 0 := by
    rw [hlog_ratio]
    have hm1 : wP * Real.log (P / M) ≤ wP * (P / M - 1) := mul_le_mul_of_nonneg_left h1 (le_of_lt hwP)
    have hm2 : wR * Real.log (R / M) ≤ wR * (R / M - 1) := mul_le_mul_of_nonneg_left h2 (le_of_lt hwR)
    have hm3 : wT * Real.log (T / M) ≤ wT * (T / M - 1) := mul_le_mul_of_nonneg_left h3 (le_of_lt hwT)
    linarith
  have hle : P ^ wP * R ^ wR * T ^ wT ≤ M := by
    have hdiv_le : (P ^ wP * R ^ wR * T ^ wT) / M ≤ 1 := by
      have := Real.exp_le_exp.mpr hlog_le
      rwa [Real.exp_log (div_pos hG_pos hM), Real.exp_zero] at this
    exact (div_le_one hM).mp hdiv_le
  refine ⟨hle, ?_⟩
  constructor
  · intro heq
    have hlog0 : Real.log ((P ^ wP * R ^ wR * T ^ wT) / M) = 0 := by
      rw [heq, div_self (ne_of_gt hM), Real.log_one]
    rw [hlog_ratio] at hlog0
    have hm1 : wP * Real.log (P / M) ≤ wP * (P / M - 1) := mul_le_mul_of_nonneg_left h1 (le_of_lt hwP)
    have hm2 : wR * Real.log (R / M) ≤ wR * (R / M - 1) := mul_le_mul_of_nonneg_left h2 (le_of_lt hwR)
    have hm3 : wT * Real.log (T / M) ≤ wT * (T / M - 1) := mul_le_mul_of_nonneg_left h3 (le_of_lt hwT)
    have he1 : Real.log (P / M) = P / M - 1 := by
      have : wP * Real.log (P / M) = wP * (P / M - 1) := by linarith
      exact mul_left_cancel₀ (ne_of_gt hwP) this
    have he2 : Real.log (R / M) = R / M - 1 := by
      have : wR * Real.log (R / M) = wR * (R / M - 1) := by linarith
      exact mul_left_cancel₀ (ne_of_gt hwR) this
    have he3 : Real.log (T / M) = T / M - 1 := by
      have : wT * Real.log (T / M) = wT * (T / M - 1) := by linarith
      exact mul_left_cancel₀ (ne_of_gt hwT) this
    have hPM : P / M = 1 := by
      by_contra hne
      linarith [Real.log_lt_sub_one_of_pos hP_div hne]
    have hRM : R / M = 1 := by
      by_contra hne
      linarith [Real.log_lt_sub_one_of_pos hR_div hne]
    have hTM : T / M = 1 := by
      by_contra hne
      linarith [Real.log_lt_sub_one_of_pos hT_div hne]
    have hPeq : P = M := (div_eq_one_iff_eq (ne_of_gt hM)).mp hPM
    have hReq : R = M := (div_eq_one_iff_eq (ne_of_gt hM)).mp hRM
    have hTeq : T = M := (div_eq_one_iff_eq (ne_of_gt hM)).mp hTM
    exact ⟨by linarith, by linarith⟩
  · rintro ⟨hPR, hRT⟩
    subst hPR; subst hRT
    have hM_eq : M = P := by
      dsimp [M]
      calc wP * P + wR * P + wT * P = (wP + wR + wT) * P := by ring
        _ = 1 * P := by rw [hw]
        _ = P := one_mul _
    rw [hM_eq]
    rw [← Real.rpow_add hP, ← Real.rpow_add hP, hw, Real.rpow_one]

/-- Exact integer-scaled `(100 * P, 100 * R, 100 * T)` coordinates for all 20 frameworks
from `SVH_vs_Literature_Theorem_Comparison_Matrix.csv` (`Fin 20`). -/
def atlasCatalog (i : Fin 20) : ℕ × ℕ × ℕ :=
  match i.val with
  | 0  => (9030, 8750, 7210) -- P1A-SVH (3D Pareto)
  | 1  => (6220, 8875, 9690) -- P1A-EXT
  | 2  => (8254, 8250, 6415) -- P1B-SVH
  | 3  => (4544, 4950, 8965) -- P1B-EXT
  | 4  => (7818, 8600, 6970) -- P2A-SVH
  | 5  => (5554, 6925, 8890) -- P2A-EXT
  | 6  => (7542, 7950, 6210) -- P2B-SVH
  | 7  => (4993, 6900, 9580) -- P2B-EXT
  | 8  => (8852, 9200, 6550) -- P3A-SVH
  | 9  => (4423, 4525, 9585) -- P3A-EXT
  | 10 => (8397, 9325, 5710) -- P3B-SVH
  | 11 => (6589, 8050, 7870) -- P3B-EXT
  | 12 => (6594, 7950, 6550) -- P4A-SVH
  | 13 => (4990, 7450, 9135) -- P4A-EXT
  | 14 => (9282, 9250, 7180) -- P4B-SVH (3D Pareto)
  | 15 => (7254, 9550, 9765) -- P4B-EXT (2D & 3D Pareto)
  | 16 => (9419, 9425, 6970) -- P5A-SVH (2D & 3D Pareto)
  | 17 => (7624, 8250, 9380) -- P5A-EXT (3D Pareto)
  | 18 => (8513, 9175, 6720) -- P5B-SVH
  | 19 => (7241, 9350, 9630) -- P5B-EXT
  | _  => (0, 0, 0)

def dom2D (y x : ℕ × ℕ × ℕ) : Prop :=
  x.1 ≤ y.1 ∧ x.2.1 ≤ y.2.1 ∧ (x.1 < y.1 ∨ x.2.1 < y.2.1)

def dom3D (y x : ℕ × ℕ × ℕ) : Prop :=
  x.1 ≤ y.1 ∧ x.2.1 ≤ y.2.1 ∧ x.2.2 ≤ y.2.2 ∧
    (x.1 < y.1 ∨ x.2.1 < y.2.1 ∨ x.2.2 < y.2.2)

instance : DecidableRel dom2D := fun _ _ => inferInstanceAs (Decidable (_ ∧ _ ∧ (_ ∨ _)))
instance : DecidableRel dom3D := fun _ _ => inferInstanceAs (Decidable (_ ∧ _ ∧ _ ∧ (_ ∨ _ ∨ _)))

/-- **Atlas Theorem S.1 (Exact 2D `(P, R)` Pareto Frontier):**
Across all 20 benchmarked frameworks, a framework `i : Fin 20` is 2D `(P, R)` Pareto-optimal
if and only if `i` is `P4B-EXT` (index 15: PWZ/DLMF) or `P5A-SVH` (index 16: SVH 4,444 Atlas). -/
theorem atlas_S1_2d_pareto_frontier (i : Fin 20) :
    (∀ j : Fin 20, ¬ dom2D (atlasCatalog j) (atlasCatalog i)) ↔
    (i = ⟨15, by decide⟩ ∨ i = ⟨16, by decide⟩) := by
  revert i
  decide

/-- **Atlas Theorem S.2 (Exact 3D `(P, R, T)` Pareto Frontier):**
Across all 20 benchmarked frameworks, a framework `i : Fin 20` is 3D `(P, R, T)` Pareto-optimal
if and only if `i ∈ {0 (P1A-SVH), 14 (P4B-SVH), 15 (P4B-EXT), 16 (P5A-SVH), 17 (P5A-EXT)}`. -/
theorem atlas_S2_3d_pareto_frontier (i : Fin 20) :
    (∀ j : Fin 20, ¬ dom3D (atlasCatalog j) (atlasCatalog i)) ↔
    (i = ⟨0, by decide⟩ ∨ i = ⟨14, by decide⟩ ∨ i = ⟨15, by decide⟩ ∨
     i = ⟨16, by decide⟩ ∨ i = ⟨17, by decide⟩) := by
  revert i
  decide

/-- **Atlas Theorem S.3 (Complementarity Multiplier Law):**
For positive scores `P_S, P_E, R_S, R_E, T_S, T_E > 0`, bridge overhead `ε ∈ (0, 1)`,
and positive weights `wP, wR, wT > 0`, let the joint composite pipeline have
`P_C = (1 - ε) * P_S`, `R_C = max R_S R_E`, and `T_C = T_E`.
1. If `(T_E / T_S)^wT > (1 - ε)^(-wP)`, then `U_geo(C) > U_geo(S)`.
2. If `(1 - ε)^wP * (P_S / P_E)^wP * (R_C / R_E)^wR > 1`, then `U_geo(C) > U_geo(E)`. -/
theorem atlas_S3_complementarity_multiplier
    (PS PE RS RE TS TE ε wP wR wT : ℝ)
    (hPS : 0 < PS) (hPE : 0 < PE) (hRS : 0 < RS) (hRE : 0 < RE)
    (hTS : 0 < TS) (hTE : 0 < TE) (hε1 : ε < 1)
    (_hwP : 0 < wP) (hwR : 0 < wR) (_hwT : 0 < wT) :
    let PC := (1 - ε) * PS
    let RC := max RS RE
    let TC := TE
    let US := PS ^ wP * RS ^ wR * TS ^ wT
    let UE := PE ^ wP * RE ^ wR * TE ^ wT
    let UC := PC ^ wP * RC ^ wR * TC ^ wT
    ((TE / TS) ^ wT > (1 - ε) ^ (-wP) → UC > US) ∧
    ((1 - ε) ^ wP * (PS / PE) ^ wP * (RC / RE) ^ wR > 1 → UC > UE) := by
  intro PC RC TC US UE UC
  have h1ε : 0 < 1 - ε := by linarith
  have hRC_pos : 0 < RC := lt_of_lt_of_le hRS (le_max_left RS RE)
  have hUS_pos : 0 < US := by positivity
  have hUE_pos : 0 < UE := by positivity
  constructor
  · intro hcond
    have hR_ge : 1 ≤ (RC / RS) ^ wR := by
      have h1 : 1 ≤ RC / RS := (one_le_div hRS).mpr (le_max_left RS RE)
      exact Real.one_le_rpow h1 (le_of_lt hwR)
    have h_prod_gt : 1 < (1 - ε) ^ wP * (TE / TS) ^ wT := by
      have hpos_wp : 0 < (1 - ε) ^ wP := Real.rpow_pos_of_pos h1ε wP
      have hmul := mul_lt_mul_of_pos_left hcond hpos_wp
      have hcancel : (1 - ε) ^ wP * (1 - ε) ^ (-wP) = 1 := by
        rw [← Real.rpow_add h1ε, add_neg_cancel, Real.rpow_zero]
      rwa [hcancel] at hmul
    have h_ratio_gt : 1 < UC / US := by
      have h_eq : UC / US = (1 - ε) ^ wP * (RC / RS) ^ wR * (TE / TS) ^ wT := by
        dsimp [UC, US, PC, TC]
        rw [Real.mul_rpow (le_of_lt h1ε) (le_of_lt hPS),
            Real.div_rpow (le_of_lt hRC_pos) (le_of_lt hRS),
            Real.div_rpow (le_of_lt hTE) (le_of_lt hTS)]
        field_simp [ne_of_gt (Real.rpow_pos_of_pos hPS wP),
                    ne_of_gt (Real.rpow_pos_of_pos hRS wR),
                    ne_of_gt (Real.rpow_pos_of_pos hTS wT)]
      rw [h_eq]
      have hpos_t : 0 < (1 - ε) ^ wP * (TE / TS) ^ wT := by positivity
      calc (1 : ℝ) < (1 - ε) ^ wP * (TE / TS) ^ wT := h_prod_gt
        _ = ((1 - ε) ^ wP * (TE / TS) ^ wT) * 1 := (mul_one _).symm
        _ ≤ ((1 - ε) ^ wP * (TE / TS) ^ wT) * (RC / RS) ^ wR :=
            mul_le_mul_of_nonneg_left hR_ge (le_of_lt hpos_t)
        _ = (1 - ε) ^ wP * (RC / RS) ^ wR * (TE / TS) ^ wT := by ring
    exact (one_lt_div hUS_pos).mp h_ratio_gt
  · intro hcond
    have h_ratio_gt : 1 < UC / UE := by
      have h_eq : UC / UE = (1 - ε) ^ wP * (PS / PE) ^ wP * (RC / RE) ^ wR := by
        dsimp [UC, UE, PC, TC]
        rw [Real.mul_rpow (le_of_lt h1ε) (le_of_lt hPS),
            Real.div_rpow (le_of_lt hPS) (le_of_lt hPE),
            Real.div_rpow (le_of_lt hRC_pos) (le_of_lt hRE)]
        field_simp [ne_of_gt (Real.rpow_pos_of_pos hPE wP),
                    ne_of_gt (Real.rpow_pos_of_pos hRE wR),
                    ne_of_gt (Real.rpow_pos_of_pos hTE wT)]
      rw [h_eq]; exact hcond
    exact (one_lt_div hUE_pos).mp h_ratio_gt

/-! ## Part II — Three Structural Laws of the Unified Rational Argand-Clock Textbook -/

/-- **Textbook Structural Law 1 (Asymptote-Piercing Midpoint Tangent Law):**
For every rational hyperbola `g(x) = A + K / (x - p)` (`K ≠ 0`) and every base point `x₀ ≠ p`:
1. `g` has exact derivative `-K / (x₀ - p)^2` at `x₀`.
2. Its tangent line `T(x) = g(x₀) + g'(x₀) * (x - x₀)` hits the horizontal asymptote `y = A`
   if and only if `x = 2 * x₀ - p`, i.e., `x₀` is the exact geometric midpoint `(p + x) / 2`. -/
theorem textbook_asymptote_midpoint_tangent_law (A K p x₀ x : ℝ)
    (hK : K ≠ 0) (hx₀ : x₀ ≠ p) :
    let g : ℝ → ℝ := fun u => A + K / (u - p)
    let gp : ℝ := -K / (x₀ - p) ^ 2
    let T : ℝ → ℝ := fun u => g x₀ + gp * (u - x₀)
    HasDerivAt g gp x₀ ∧ (T x = A ↔ x = 2 * x₀ - p) := by
  intro g gp T
  have hd : x₀ - p ≠ 0 := sub_ne_zero.mpr hx₀
  constructor
  · have hsub : HasDerivAt (fun u : ℝ => u - p) 1 x₀ := (hasDerivAt_id x₀).sub_const p
    have hinv : HasDerivAt (fun u : ℝ => (u - p)⁻¹) (-1 / (x₀ - p) ^ 2) x₀ := hsub.inv hd
    have hmul : HasDerivAt (fun u : ℝ => K * (u - p)⁻¹) (K * (-1 / (x₀ - p) ^ 2)) x₀ :=
      hinv.const_mul K
    have hadd : HasDerivAt (fun u : ℝ => A + K * (u - p)⁻¹) (K * (-1 / (x₀ - p) ^ 2)) x₀ :=
      hmul.const_add A
    have hfun : g = (fun u : ℝ => A + K * (u - p)⁻¹) := by funext u; dsimp [g]; ring
    rw [hfun]
    convert hadd using 1
    dsimp [gp]; ring
  · dsimp [T, g, gp]
    constructor
    · intro hEq
      have hzero : K / (x₀ - p) + (-K / (x₀ - p) ^ 2) * (x - x₀) = 0 := by linarith
      have hclear : K * ((x₀ - p) - (x - x₀)) = 0 := by
        have h1 : (K / (x₀ - p) + (-K / (x₀ - p) ^ 2) * (x - x₀)) * (x₀ - p) ^ 2 = 0 := by
          rw [hzero, zero_mul]
        have h2 : (K / (x₀ - p) + (-K / (x₀ - p) ^ 2) * (x - x₀)) * (x₀ - p) ^ 2 =
            K * ((x₀ - p) - (x - x₀)) := by
          field_simp [hd]; ring
        linarith
      have hfac := mul_eq_zero.mp hclear
      rcases hfac with hK0 | hlin
      · exact absurd hK0 hK
      · linarith
    · intro hx
      rw [hx]
      field_simp [hd]; ring

/-- **Textbook Structural Law 2 (Newsvendor Scale-Invariance, Affine Unification & Reciprocal Mirror):**
For all positive costs `c_u, c_o > 0`, scale factor `k > 0`, and cost ratio `x > 0`:
1. Scale-invariance: `(k * c_u) / (k * c_u + k * c_o) = c_u / (c_u + c_o)`.
2. Exact affine unification of `φ(x) = x / (x + 1)` with `g(x) = 1 + 2 / (x + 1)` and
   `f(x) = 1 + 1 / (x + 2)`: `φ(x) = 2 - f(x - 1) = (3 - g(x)) / 2` and `φ'(x) = 1 / (x + 1)^2`.
3. Reciprocal mirror symmetry across the vertical Argand diameter:
   `φ(1 / x) = 1 - φ(x)` and `φ'(1 / x) / φ'(x) = x^2`. -/
theorem textbook_newsvendor_scale_unification_and_reciprocal_mirror
    (c_u c_o k x : ℝ) (hcu : 0 < c_u) (hco : 0 < c_o) (hk : 0 < k) (hx : 0 < x) :
    let φ : ℝ → ℝ := fun u => u / (u + 1)
    let g : ℝ → ℝ := fun u => 1 + 2 / (u + 1)
    let f : ℝ → ℝ := fun u => 1 + 1 / (u + 2)
    let φ' : ℝ → ℝ := fun u => 1 / (u + 1) ^ 2
    ((k * c_u) / (k * c_u + k * c_o) = c_u / (c_u + c_o)) ∧
    (φ x = 2 - f (x - 1) ∧ φ x = (3 - g x) / 2) ∧
    HasDerivAt φ (φ' x) x ∧
    (φ (1 / x) = 1 - φ x ∧ φ' (1 / x) / φ' x = x ^ 2) := by
  intro φ g f φ'
  have hx_ne : x ≠ 0 := ne_of_gt hx
  have hx1_ne : x + 1 ≠ 0 := by linarith
  have hsum_ne : c_u + c_o ≠ 0 := by linarith
  have hk_ne : k ≠ 0 := ne_of_gt hk
  have hinv1_ne : 1 / x + 1 ≠ 0 := by positivity
  refine ⟨?_, ⟨?_, ?_⟩, ?_, ⟨?_, ?_⟩⟩
  · field_simp [hk_ne, hsum_ne]
  · have hx12 : x - 1 + 2 = x + 1 := by ring
    dsimp [φ, f]; rw [hx12]; field_simp [hx1_ne]; ring
  · dsimp [φ, g]; field_simp [hx1_ne]; ring
  · have hnum : HasDerivAt (fun u : ℝ => u) 1 x := hasDerivAt_id x
    have hden : HasDerivAt (fun u : ℝ => u + 1) 1 x := (hasDerivAt_id x).add_const (1 : ℝ)
    have hdiv := hnum.div hden hx1_ne
    convert hdiv using 1
    dsimp [φ']; ring
  · dsimp [φ]; field_simp [hx_ne, hx1_ne, hinv1_ne]; ring
  · dsimp [φ']; field_simp [hx_ne, hx1_ne, hinv1_ne]; ring

/-- **Textbook Structural Law 3 (Dual-Scale Clock Invariance, Fiber Scaling & Countability):**
1. **Tick Integrality & Proportional Lock:** For every rational origin height `a / b` (`b ≠ 0`)
   whose denominator divides tick divisor `d` (`d = q * b`), `d * (a / b) = q * a` is an exact
   integer, and locking inner ring `n = k * h` preserves `n / h = k` identically.
2. **Infinite Fiber Scaling:** Scaling pole and residue jointly `(K, p) ↦ (m * K, m * p)` (`m, p ≠ 0`)
   leaves the origin spoke `A - K / p` unchanged while scaling origin slope `-K / p^2` by `1 / m`.
3. **Bounded Box Volume & Countable Rational Universe (Rungs 2–3):** Integer lattice boxes
   satisfy `(2 * B + 1)^2 * (2 * B) * B = 2 * B^2 * (2 * B + 1)^2`, and the full space of all
   rational-coefficient expressions `Polynomial ℚ × Polynomial ℚ` is countable (`ℵ₀`). -/
theorem textbook_dual_scale_clock_and_countability_law
    (A K p m : ℝ) (a b q k : ℤ) (B : ℕ)
    (hp : p ≠ 0) (hm : m ≠ 0) (hb : (b : ℝ) ≠ 0) (ha : (a : ℝ) ≠ 0) :
    let d : ℤ := q * b
    let h_out : ℝ := (a : ℝ) / (b : ℝ)
    let n_in : ℝ := (k : ℝ) * h_out
    ((d : ℝ) * h_out = ((q * a : ℤ) : ℝ)) ∧
    (n_in / h_out = (k : ℝ)) ∧
    (A - (m * K) / (m * p) = A - K / p) ∧
    (-(m * K) / (m * p) ^ 2 = (1 / m) * (-K / p ^ 2)) ∧
    ((2 * B + 1) ^ 2 * (2 * B) * B = 2 * B ^ 2 * (2 * B + 1) ^ 2) ∧
    Countable (Polynomial ℚ × Polynomial ℚ) := by
  intro d h_out n_in
  have hh_ne : h_out ≠ 0 := div_ne_zero ha hb
  refine ⟨?_, ?_, ?_, ?_, ?_, ?_⟩
  · dsimp [d, h_out]; push_cast; field_simp [hb]
  · dsimp [n_in]; field_simp [hh_ne]
  · field_simp [hm, hp]
  · field_simp [hm, hp]
  · ring
  · have hpoly : Countable (Polynomial ℚ) := by
      have hinj : Function.Injective
          (fun p : Polynomial ℚ => (List.range (p.natDegree + 1)).map p.coeff) := by
        intro p₁ p₂ h
        apply AddMonoidAlgebra.ext
        ext n
        have hlen : p₁.natDegree + 1 = p₂.natDegree + 1 := by
          have := congrArg List.length h
          simpa using this
        by_cases hn : n < p₁.natDegree + 1
        · have hn2 : n < p₂.natDegree + 1 := by omega
          have hget := congrArg (fun l => l[n]?) h
          simp [List.getElem?_map, List.getElem?_range hn, List.getElem?_range hn2] at hget
          exact hget
        · have h1 : p₁.coeff n = 0 := Polynomial.coeff_eq_zero_of_natDegree_lt (by omega)
          have h2 : p₂.coeff n = 0 := Polynomial.coeff_eq_zero_of_natDegree_lt (by omega)
          rw [h1, h2]
      exact hinj.countable
    exact instCountableProd

end SvhUnified.AtlasAndTextbookLaws
