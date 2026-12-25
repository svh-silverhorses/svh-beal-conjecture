/-
Copyright (c) 2026 Jonathan Pyles (SVH — Silver Horses). All rights reserved.
Released under MIT license as described in the file LICENSE.md.
Authors: Jonathan Pyles

SVH Unified Hypergeometric & Mathlib4 Synthesis — Formal Verification of the
4 Riemann Hypothesis Argand-Clock, SL₂(ℤ) / Eisenstein, Joukowsky, and
Cardano–Jensen Bridge Theorems (Lifting Audited Census 100/100 → 104/104):

  1. `argand_clock_critical_line_iff`
       Exact Möbius Argand clock equivalence for g(s) = (s - 1) / s = 1 - 1/s:
       ‖(s - 1)/s‖² = 1 + (1 - 2 Re(s)) / ‖s‖², so
         Re(s) = 1/2  ↔  ‖g(s)‖ = 1  (unit Argand clock rim),
         Re(s) > 1/2  ↔  ‖g(s)‖ < 1  (clock interior),
         Re(s) < 1/2  ↔  ‖g(s)‖ > 1  (clock exterior).

  2. `li_mobius_sl2z_eisenstein_planck_factorization`
       Proves Li's Möbius matrix M_g = [[1, -1], [1, 0]] ∈ SL₂(ℤ) satisfies:
         det(M_g) = 1,
         M_g = S * M_μ (Modular Inversion × Proof 3 Little's Law / Planck matrix),
         M_φ * M_μ = I  and  M_g * M_φ = S,
         M_g^3 = -I  and  M_g^2 - M_g + I = 0 (exact Eisenstein minimal polynomial),
         g(s) = -1 / (s/(1-s))  and  g(1-s) * g(s) = 1 (functional-equation inversion).

  3. `off_line_zero_eoq_joukowsky_growth`
       Connects Proof 2's Harris EOQ Joukowsky curve J(r) = (r + r⁻¹)/2 to Li's
       criterion on off-line zero pairs {ρ, 1 - ρ}: J(r) ≥ 1 with equality iff r = 1,
       r^n + r^{-n} - 2 = (r^n - 1)^2 / r^n > 0 for every r ≠ 1 and n ≥ 1, and
       1 + n*(r - 1) ≤ r^n for r > 1 (unbounded off-line divergence).

  4. `cardano_depressed_cubic_jensen_shift`
       Proves the exact Cardano depression shift Y = X + a₂/a₃ on any degree-3
       Jensen polynomial a₃ X³ + 3 a₂ X² + 3 a₁ X + a₀ (a₃ ≠ 0), its exact
       discriminant scaling -4p³ - 27q², and the universal real-rootedness identity
       -4p³ - 27q² = ((y₁ - y₂)(y₂ - y₃)(y₃ - y₁))² ≥ 0 when y₁ + y₂ + y₃ = 0.

HONEST MATHEMATICAL BOUNDARY:
  These four theorems are unconditional algebraic and geometric bridge laws
  connecting the SVH corpus to peer-reviewed equivalences of the Riemann Hypothesis
  (Li 1997, Zagier 1981, Sarnak 1981, Pólya 1927, Griffin–Ono–Rolen–Zagier 2019).
  They do NOT claim an unconditional proof of the Riemann Hypothesis over ℚ.
-/
import Mathlib.Tactic
import Mathlib.Analysis.Complex.Basic
import Mathlib.LinearAlgebra.Matrix.Determinant.Basic

namespace SvhUnified.RiemannHypothesisClockBridges

/-! ## Theorem 1 — Rational Argand Clock Critical-Line Equivalence -/

/-- **RH Bridge Theorem 1 (Rational Argand Clock = Critical Line):**
For every nonzero complex number `s : ℂ`, the Möbius Argand clock `g(s) = (s - 1) / s`
satisfies `‖(s - 1) / s‖^2 = 1 + (1 - 2 * s.re) / ‖s‖^2`. Consequently:
- `‖(s - 1) / s‖ = 1 ↔ s.re = 1 / 2` (critical line maps onto the unit Argand circle),
- `‖(s - 1) / s‖ < 1 ↔ 1 / 2 < s.re` (right half of critical strip maps inside the disk),
- `1 < ‖(s - 1) / s‖ ↔ s.re < 1 / 2` (left half of critical strip maps outside the disk). -/
theorem argand_clock_critical_line_iff (s : ℂ) (hs : s ≠ 0) :
    ‖(s - 1) / s‖ ^ 2 = 1 + (1 - 2 * s.re) / ‖s‖ ^ 2 ∧
    (‖(s - 1) / s‖ = 1 ↔ s.re = 1 / 2) ∧
    (‖(s - 1) / s‖ < 1 ↔ (1 / 2 : ℝ) < s.re) ∧
    (1 < ‖(s - 1) / s‖ ↔ s.re < (1 / 2 : ℝ)) := by
  have hnorm_pos : (0 : ℝ) < ‖s‖ := norm_pos_iff.mpr hs
  have hnorm_sq_pos : (0 : ℝ) < ‖s‖ ^ 2 := sq_pos_of_pos hnorm_pos
  have hnorm_sq_ne : ‖s‖ ^ 2 ≠ 0 := ne_of_gt hnorm_sq_pos
  have hsq : ‖(s - 1) / s‖ ^ 2 = 1 + (1 - 2 * s.re) / ‖s‖ ^ 2 := by
    rw [norm_div, div_pow, Complex.sq_norm, Complex.sq_norm]
    simp only [Complex.normSq_apply, Complex.sub_re, Complex.sub_im,
               Complex.one_re, Complex.one_im]
    have hns1 : s.re * s.re + s.im * s.im ≠ 0 := by
      have h1 : Complex.normSq s = ‖s‖ ^ 2 := (Complex.sq_norm s).symm
      rw [Complex.normSq_apply] at h1
      linarith
    have hns2 : s.re ^ 2 + s.im ^ 2 ≠ 0 := by
      intro h
      apply hns1
      nlinarith
    field_simp [hns1, hns2]
    ring
  have hnonneg : (0 : ℝ) ≤ ‖(s - 1) / s‖ := norm_nonneg _
  refine ⟨hsq, ?_, ?_, ?_⟩
  · constructor
    · intro heq
      have h1 : ‖(s - 1) / s‖ ^ 2 = 1 := by rw [heq]; norm_num
      rw [hsq] at h1
      have h2 : (1 - 2 * s.re) / ‖s‖ ^ 2 = 0 := by linarith
      have h3 : 1 - 2 * s.re = 0 := (div_eq_zero_iff.mp h2).resolve_right hnorm_sq_ne
      linarith
    · intro hre
      have h1 : ‖(s - 1) / s‖ ^ 2 = 1 := by
        rw [hsq, hre]
        ring
      nlinarith
  · constructor
    · intro hlt
      have h1 : ‖(s - 1) / s‖ ^ 2 < 1 := by nlinarith
      rw [hsq] at h1
      have h2 : (1 - 2 * s.re) / ‖s‖ ^ 2 < 0 := by linarith
      have h3 : 1 - 2 * s.re < 0 := by
        have hm := (div_lt_iff₀ hnorm_sq_pos).mp h2
        linarith
      linarith
    · intro hre
      have h1 : ‖(s - 1) / s‖ ^ 2 < 1 := by
        rw [hsq]
        have hnum : 1 - 2 * s.re < 0 := by linarith
        have hdiv : (1 - 2 * s.re) / ‖s‖ ^ 2 < 0 := div_neg_of_neg_of_pos hnum hnorm_sq_pos
        linarith
      nlinarith
  · constructor
    · intro hgt
      have h1 : 1 < ‖(s - 1) / s‖ ^ 2 := by nlinarith
      rw [hsq] at h1
      have h2 : 0 < (1 - 2 * s.re) / ‖s‖ ^ 2 := by linarith
      have h3 : 0 < 1 - 2 * s.re := by
        have hm := (lt_div_iff₀ hnorm_sq_pos).mp h2
        linarith
      linarith
    · intro hre
      have h1 : 1 < ‖(s - 1) / s‖ ^ 2 := by
        rw [hsq]
        have hnum : 0 < 1 - 2 * s.re := by linarith
        have hdiv : 0 < (1 - 2 * s.re) / ‖s‖ ^ 2 := div_pos hnum hnorm_sq_pos
        linarith
      nlinarith

/-! ## Theorem 2 — SL₂(ℤ) Factorization: Li's Clock = Modular Inversion × Little's Law / Planck -/

/-- **RH Bridge Theorem 2 (SL₂(ℤ) Eisenstein–Planck Factorization & Functional-Equation Inversion):**
Li's Argand clock matrix `M_g = Matrix.of ![![1, -1], ![1, 0]]` lies in `SL₂(ℤ)`, factors identically
as `M_g = S * M_μ` (Modular Inversion × Proof 3 Little's Law / Bose–Einstein Planck matrix),
satisfies the exact order-3 Eisenstein minimal polynomial `M_g^2 - M_g + I = 0` (`M_g^3 = -I`),
and maps the Riemann functional-equation reflection `s ↦ 1 - s` to exact circle inversion
`g(1 - s) * g(s) = 1`. -/
theorem li_mobius_sl2z_eisenstein_planck_factorization :
    let M_g   : Matrix (Fin 2) (Fin 2) ℤ := Matrix.of ![![1, -1], ![1, 0]]
    let S     : Matrix (Fin 2) (Fin 2) ℤ := Matrix.of ![![0, -1], ![1, 0]]
    let M_mu  : Matrix (Fin 2) (Fin 2) ℤ := Matrix.of ![![1, 0], ![-1, 1]]
    let M_phi : Matrix (Fin 2) (Fin 2) ℤ := Matrix.of ![![1, 0], ![1, 1]]
    M_g.det = 1 ∧
    M_g = S * M_mu ∧
    M_phi * M_mu = 1 ∧
    M_g * M_phi = S ∧
    M_g ^ 3 = -(1 : Matrix (Fin 2) (Fin 2) ℤ) ∧
    M_g ^ 2 - M_g + 1 = 0 ∧
    (∀ s : ℂ, s ≠ 0 → s ≠ 1 →
      (s - 1) / s = -1 / (s / (1 - s)) ∧
      (((1 - s) - 1) / (1 - s)) * ((s - 1) / s) = 1) := by
  intro M_g S M_mu M_phi
  refine ⟨?_, ?_, ?_, ?_, ?_, ?_, ?_⟩
  · simp [M_g, Matrix.det_fin_two]
  · ext i j; fin_cases i <;> fin_cases j <;> decide
  · ext i j; fin_cases i <;> fin_cases j <;> decide
  · ext i j; fin_cases i <;> fin_cases j <;> decide
  · rw [pow_succ, pow_two]
    ext i j; fin_cases i <;> fin_cases j <;> decide
  · rw [pow_two]
    ext i j; fin_cases i <;> fin_cases j <;> decide
  · intro s hs0 hs1
    have h1s : 1 - s ≠ 0 := sub_ne_zero.mpr hs1.symm
    constructor
    · field_simp [hs0, h1s]
      ring
    · field_simp [hs0, h1s]
      ring

/-! ## Theorem 3 — EOQ Joukowsky Radial Gap & Off-Line Zero Divergence Envelope -/

/-- **RH Bridge Theorem 3 (EOQ Joukowsky Radial Gap & Off-Line Divergence Envelope):**
For any positive radius `r = ‖g(ρ)‖ > 0` of a paired zero `{ρ, 1 - ρ}` under Li's clock:
1. Harris's EOQ Joukowsky cost function `J(r) = (r + r⁻¹) / 2` satisfies `1 ≤ J(r)` with
   exact equality `J(r) = 1 ↔ r = 1`.
2. For every integer `n ≥ 1`, `r^n + (r^n)⁻¹ - 2 = (r^n - 1)^2 / r^n`.
3. Whenever `r ≠ 1` and `n ≥ 1`, `2 < r^n + (r^n)⁻¹`, and for `1 < r`, Bernoulli's bound
   `1 + n * (r - 1) ≤ r^n` enforces unbounded growth as `n → ∞`. -/
theorem off_line_zero_eoq_joukowsky_growth (r : ℝ) (hr : 0 < r) :
    (1 ≤ (r + r⁻¹) / 2 ∧ ((r + r⁻¹) / 2 = 1 ↔ r = 1)) ∧
    (∀ n : ℕ, r ^ n + (r ^ n)⁻¹ - 2 = (r ^ n - 1) ^ 2 / r ^ n) ∧
    (∀ n : ℕ, 1 ≤ n → r ≠ 1 → 2 < r ^ n + (r ^ n)⁻¹) ∧
    (1 < r → ∀ n : ℕ, 1 + (n : ℝ) * (r - 1) ≤ r ^ n) := by
  have hr_ne : r ≠ 0 := ne_of_gt hr
  have h1 : (r + r⁻¹) / 2 - 1 = (r - 1) ^ 2 / (2 * r) := by
    field_simp [hr_ne]
    ring
  refine ⟨⟨?_, ?_⟩, ?_, ?_, ?_⟩
  · have hnn : 0 ≤ (r - 1) ^ 2 / (2 * r) := div_nonneg (sq_nonneg _) (by linarith)
    linarith
  · constructor
    · intro heq
      have h0 : (r - 1) ^ 2 / (2 * r) = 0 := by linarith
      have hsq0 : (r - 1) ^ 2 = 0 := (div_eq_zero_iff.mp h0).resolve_right (by linarith)
      have hr1 : r - 1 = 0 := sq_eq_zero_iff.mp hsq0
      linarith
    · intro hr1; rw [hr1]; norm_num
  · intro n
    have hpn : r ^ n ≠ 0 := ne_of_gt (pow_pos hr n)
    field_simp [hpn]
    ring
  · intro n hn hne
    have hpn_pos : 0 < r ^ n := pow_pos hr n
    have hpn_ne : r ^ n ≠ 1 := by
      rcases lt_or_gt_of_ne hne with hlt | hgt
      · exact ne_of_lt (pow_lt_one₀ (le_of_lt hr) hlt (by omega))
      · exact ne_of_gt (one_lt_pow₀ hgt (by omega))
    have hgap : 0 < (r ^ n - 1) ^ 2 / r ^ n :=
      div_pos (sq_pos_of_ne_zero (sub_ne_zero.mpr hpn_ne)) hpn_pos
    have hid : r ^ n + (r ^ n)⁻¹ - 2 = (r ^ n - 1) ^ 2 / r ^ n := by
      field_simp [ne_of_gt hpn_pos]
      ring
    linarith
  · intro hgt n
    induction n with
    | zero => simp
    | succ k ih =>
      rw [pow_succ, Nat.cast_succ]
      have hk : (0 : ℝ) ≤ (k : ℝ) := Nat.cast_nonneg k
      have hdiff : (0 : ℝ) < r - 1 := by linarith
      have hmul : (1 + (k : ℝ) * (r - 1)) * r ≤ r ^ k * r :=
        mul_le_mul_of_nonneg_right ih (le_of_lt hr)
      have hexp : 1 + ((k : ℝ) + 1) * (r - 1) ≤ (1 + (k : ℝ) * (r - 1)) * r := by
        nlinarith
      linarith

/-! ## Theorem 4 — Cardano Depressed Cubic Shift & Degree-3 Jensen Hyperbolicity Discriminant -/

/-- **RH Bridge Theorem 4 (Cardano Depressed Cubic Shift & Degree-3 Jensen Hyperbolicity):**
1. Over any field `K` of characteristic zero, the Cardano shift `Y = X + a₂ / a₃` converts
   every degree-3 Jensen polynomial `a₃ X³ + 3 a₂ X² + 3 a₁ X + a₀` (`a₃ ≠ 0`) into the exact
   depressed cubic `a₃ (Y³ + p Y + q)` with `p = 3(a₁ a₃ - a₂²)/a₃²` and
   `q = (a₀ a₃² - 3 a₁ a₂ a₃ + 2 a₂³)/a₃³`, scaling the Cardano discriminant `-4p³ - 27q²`
   directly to the cubic discriminant divided by `a₃⁴`.
2. Over `ℝ`, whenever a depressed cubic `Y³ + p Y + q` is hyperbolic (all three real roots
   `y₁, y₂, y₃ ∈ ℝ` with `y₁ + y₂ + y₃ = 0`), its Cardano discriminant equals the non-negative
   square `((y₁ - y₂)(y₂ - y₃)(y₃ - y₁))² ≥ 0`. -/
theorem cardano_depressed_cubic_jensen_shift :
    (∀ {K : Type*} [Field K] [CharZero K] (a0 a1 a2 a3 X : K), a3 ≠ 0 →
      let p : K := 3 * (a1 * a3 - a2 ^ 2) / a3 ^ 2;
      let q : K := (a0 * a3 ^ 2 - 3 * a1 * a2 * a3 + 2 * a2 ^ 3) / a3 ^ 3;
      (a3 * X ^ 3 + 3 * a2 * X ^ 2 + 3 * a1 * X + a0 =
        a3 * ((X + a2 / a3) ^ 3 + p * (X + a2 / a3) + q) ∧
      -4 * p ^ 3 - 27 * q ^ 2 =
        27 * (3 * a1 ^ 2 * a2 ^ 2 - 4 * a0 * a2 ^ 3 - 4 * a1 ^ 3 * a3 +
              6 * a0 * a1 * a2 * a3 - a0 ^ 2 * a3 ^ 2) / a3 ^ 4)) ∧
    (∀ y1 y2 y3 : ℝ, y1 + y2 + y3 = 0 →
      let p : ℝ := y1 * y2 + y2 * y3 + y3 * y1;
      let q : ℝ := -(y1 * y2 * y3);
      (-4 * p ^ 3 - 27 * q ^ 2 = ((y1 - y2) * (y2 - y3) * (y3 - y1)) ^ 2 ∧
      0 ≤ -4 * p ^ 3 - 27 * q ^ 2)) := by
  constructor
  · intro K _ _ a0 a1 a2 a3 X ha3
    dsimp only
    constructor
    · field_simp [ha3]
      ring
    · field_simp [ha3]
      ring
  · intro y1 y2 y3 hsum
    dsimp only
    have hy3 : y3 = -(y1 + y2) := by linarith
    have hdisc :
        -4 * (y1 * y2 + y2 * y3 + y3 * y1) ^ 3 - 27 * (-(y1 * y2 * y3)) ^ 2 =
        ((y1 - y2) * (y2 - y3) * (y3 - y1)) ^ 2 := by
      rw [hy3]
      ring
    exact ⟨hdisc, (by rw [hdisc]; exact sq_nonneg _)⟩

end SvhUnified.RiemannHypothesisClockBridges
