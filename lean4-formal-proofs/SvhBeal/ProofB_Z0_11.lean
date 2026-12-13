/-
Copyright (c) 2026 Jonathan Pyles. All rights reserved.
Released under MIT license as described in the file LICENSE.
Authors: Jonathan Pyles
-/
import Mathlib.Tactic

/-!
# Proof B: `(3, 4, 11)` Modular Cover Genera, Local Signs, and Exact `Z_0(11) → E_396` Collapse

Formalizes the exact algebraic and arithmetic theorems of SVH Series IX & X (`thm:3411-geom`,
`thm:signs`, and `thm:z011`):
1. Exact Riemann–Hurwitz cover genera: `g(X(11)) = 26`, `g(Y_E(11)) = 246`,
   `g(X_0(11)) = 1`, `g(Z_0(11)) = 2`, `g(Y_0(11)) = 5`, `g(X_ns^+(11)) = 1`,
   `g(Z_ns^+(11)) = 7`, and `g(Y_ns^+(11)) = 43`.
2. Rational 5-torsion points on `11a1 : y^2 + y = x^3 - x^2 - 10x - 20`, tangent line
   `y - 5x + 20 = 0`, exact coordinate `s = (y - 5x + 20)/(x - 16)`, scaling at `(5, -6)`,
   exact quadratic factorization, discriminant `Δ_x(s) = s(s^3 + 20s^2 + 56s + 44)`, and
   substitution `s = u^2 / 3` yielding `Z_0(11) : W^2 = u^6 + 60u^4 + 504u^2 + 1188`.
3. Torsion points `(-8, ±22)` of exact order 3 on `E_396`, irrationality of `√1188` over `ℚ`,
   and the conditional-on-Kolyvagin collapse proving `Z_0(11)(ℚ)` has no affine rational points.
4. Forced local mod-3 and mod-16 congruence signs for non-CM `(3, 4, 11)` triples.
-/

namespace SvhBeal.ProofB

/-- Exact Riemann–Hurwitz genus equations for the level-11 modular tower in Proof B. -/
theorem riemann_hurwitz_level11_genera :
    (2 * 26 - 2 : ℤ) = 660 * (-2) + 220 * 2 + 330 * 1 + 60 * 10 ∧
    (2 * 246 - 2 : ℤ) = 2 * (2 * 26 - 2) + (330 + 60) ∧
    (2 * 1 - 2 : ℤ) = 12 * (-2) + 4 * 2 + 6 * 1 + 0 + 10 ∧
    (2 * 2 - 2 : ℤ) = 2 * (2 * 1 - 2) + 2 ∧
    (2 * 5 - 2 : ℤ) = 2 * (2 * 1 - 2) + (6 + 2) ∧
    (2 * 1 - 2 : ℤ) = 55 * (-2) + 18 * 2 + 24 * 1 + 5 * 10 ∧
    (2 * 7 - 2 : ℤ) = 2 * (2 * 1 - 2) + (7 + 5) ∧
    (2 * 43 - 2 : ℤ) = 2 * (2 * 7 - 2) + (2 * 24 + 7 + 5) := by
  norm_num

/-- Weierstrass equation of Cremona `11a1 ≅ X_0(11)`. -/
def On11a1 (x y : ℚ) : Prop :=
  y ^ 2 + y = x ^ 3 - x ^ 2 - 10 * x - 20

/-- All four finite rational 5-torsion points of `X_0(11)` lie on `11a1`. -/
theorem rational_5torsion_on_11a1 :
    On11a1 16 (-61) ∧ On11a1 16 60 ∧ On11a1 5 5 ∧ On11a1 5 (-6) := by
  unfold On11a1
  norm_num

/-- Tangent line `y = 5x - 20` at `Q = (5, 5)` intersects `11a1` with multiplicity 2 at `Q`
and multiplicity 1 at `-P_0 = (16, 60)`. -/
theorem tangent_line_11a1_divisor (x : ℚ) :
    (5 * x - 20) ^ 2 + (5 * x - 20) - (x ^ 3 - x ^ 2 - 10 * x - 20) =
      -(x - 5) ^ 2 * (x - 16) := by
  ring

/-- Exact scaling constants at `(5, -6)` establishing `(1728 - j)/1728 = (4973/24)^2 · (s/3)`. -/
theorem scaling_at_neg_Q :
    (((-6 : ℚ) - 5 * 5 + 20) / (5 - 16) = 1) ∧
    (1728 - (-24729001 : ℤ) = 4973 ^ 2) ∧
    (1728 : ℤ) = 24 ^ 2 * 3 := by
  norm_num

/-- Substituting `y = 5x - 20 + s(x - 16)` into `11a1` factors out `-(x - 16)` cleanly. -/
theorem tangent_pencil_factorization {R : Type*} [CommRing R] (x s : R) :
    (5 * x - 20 + s * (x - 16)) ^ 2 + (5 * x - 20 + s * (x - 16)) -
        (x ^ 3 - x ^ 2 - 10 * x - 20) =
      -(x - 16) * (x ^ 2 - (s ^ 2 + 10 * s + 10) * x + (16 * s ^ 2 + 39 * s + 25)) := by
  ring

/-- Exact discriminant `Δ_x(s) = s(s^3 + 20s^2 + 56s + 44)` of the pencil quadratic. -/
theorem pencil_quadratic_discriminant {R : Type*} [CommRing R] (s : R) :
    (s ^ 2 + 10 * s + 10) ^ 2 - 4 * (16 * s ^ 2 + 39 * s + 25) =
      s * (s ^ 3 + 20 * s ^ 2 + 56 * s + 44) := by
  ring

/-- Substituting `s = u^2 / 3` clears denominators to the exact bi-elliptic equation
`Z_0(11) : W^2 = u^6 + 60u^4 + 504u^2 + 1188`. -/
theorem z0_11_bielliptic_substitution (u : ℚ) :
    81 * (u ^ 2 / 3) * ((u ^ 2 / 3) ^ 3 + 20 * (u ^ 2 / 3) ^ 2 + 56 * (u ^ 2 / 3) + 44) =
      u ^ 2 * (u ^ 6 + 60 * u ^ 4 + 504 * u ^ 2 + 1188) := by
  ring

/-- Affine equation of the quotient elliptic curve `E_396`. -/
def OnE396 (X W : ℚ) : Prop :=
  W ^ 2 = X ^ 3 + 60 * X ^ 2 + 504 * X + 1188

/-- Affine equation of the bi-elliptic genus-2 cover `Z_0(11)`. -/
def OnZ011 (u W : ℚ) : Prop :=
  W ^ 2 = u ^ 6 + 60 * u ^ 4 + 504 * u ^ 2 + 1188

/-- The points `(-8, ±22)` lie on `E_396` and satisfy the exact doubling formula
`2·(-8, 22) = (-8, -22)`, confirming exact order 3 in `E_396(ℚ)`. -/
theorem e396_order3_torsion :
    OnE396 (-8) 22 ∧ OnE396 (-8) (-22) ∧
    let lam : ℚ := (3 * (-8) ^ 2 + 2 * 60 * (-8) + 504) / (2 * 22)
    let x2 : ℚ := lam ^ 2 - 60 - 2 * (-8)
    let y2 : ℚ := -(lam * (x2 - (-8)) + 22)
    x2 = -8 ∧ y2 = -22 := by
  unfold OnE396
  norm_num

/-- Unconditionally, `1188` is not a rational square (ruling out `u = 0` on `Z_0(11)`). -/
theorem not_rat_sq_1188 : ¬ ∃ q : ℚ, q ^ 2 = 1188 := by
  rintro ⟨q, hq⟩
  have h1 : (q.num : ℤ) ^ 2 = 1188 * (q.den : ℤ) ^ 2 := by
    have hq' := congrArg (fun r : ℚ => r * (q.den : ℚ) ^ 2) hq
    have hnum : q * (q.den : ℚ) = q.num := Rat.mul_den_eq_num q
    have h2 : (q.num : ℚ) ^ 2 = 1188 * (q.den : ℚ) ^ 2 := by
      calc
        (q.num : ℚ) ^ 2 = (q * q.den) ^ 2 := by rw [hnum]
        _ = q ^ 2 * (q.den : ℚ) ^ 2 := by ring
        _ = 1188 * (q.den : ℚ) ^ 2 := hq'
    exact_mod_cast h2
  have h11 : (11 : ℤ) ∣ q.num ^ 2 := ⟨108 * (q.den : ℤ) ^ 2, by linarith⟩
  have hp11 : Prime (11 : ℤ) := Int.prime_iff_natAbs_prime.mpr (by decide)
  have h11n : (11 : ℤ) ∣ q.num := hp11.dvd_of_dvd_pow h11
  rcases h11n with ⟨k, hk⟩
  have h11d2 : (11 : ℤ) ∣ (q.den : ℤ) ^ 2 := by
    have h108 : 108 * (q.den : ℤ) ^ 2 = 11 * k ^ 2 := by
      rw [hk] at h1
      linarith
    have h11_mul : (11 : ℤ) ∣ 108 * (q.den : ℤ) ^ 2 := ⟨k ^ 2, h108⟩
    rcases hp11.dvd_or_dvd h11_mul with h108' | hd'
    · omega
    · exact hd'
  have h11d : (11 : ℤ) ∣ (q.den : ℤ) := hp11.dvd_of_dvd_pow h11d2
  have h11n_nat : 11 ∣ q.num.natAbs :=
    ⟨k.natAbs, by rw [hk, Int.natAbs_mul]; norm_num⟩
  have h11d_nat : 11 ∣ q.den := Int.ofNat_dvd.mp h11d
  have hcop : Nat.Coprime q.num.natAbs q.den := q.reduced
  have hdvd1 : 11 ∣ 1 := hcop ▸ Nat.dvd_gcd h11n_nat h11d_nat
  omega

/-- No rational point on `Z_0(11)` has `u = 0`. -/
theorem z0_11_no_u_zero : ¬ ∃ W : ℚ, OnZ011 0 W := by
  rintro ⟨W, hW⟩
  unfold OnZ011 at hW
  apply not_rat_sq_1188
  exact ⟨W, by linarith⟩

/-- Step 5 of `thm:z011`: given Kolyvagin's rank-0 determination that every finite rational point
on `E_396` has `X = -8` (passed explicitly as `hE396`), the genus-2 cover `Z_0(11)` has NO
affine rational points (`Z_0(11)(ℚ) = {∞+, ∞-}`). -/
theorem z0_11_no_affine_rational_points
    (hE396 : ∀ X W : ℚ, OnE396 X W → X = -8) :
    ¬ ∃ u W : ℚ, OnZ011 u W := by
  rintro ⟨u, W, hW⟩
  have hpt : OnE396 (u ^ 2) W := by
    unfold OnE396
    unfold OnZ011 at hW
    linarith
  have hx : u ^ 2 = -8 := hE396 (u ^ 2) W hpt
  nlinarith [sq_nonneg u]

/-- Helper: power modulo `m` equals remainder's power modulo `m`. -/
private lemma int_pow_emod (a m : ℤ) (n : ℕ) : a ^ n % m = (a % m) ^ n % m :=
  ((Int.mod_modEq a m).pow n).symm

/-- Forced mod-3 congruence (`thm:signs` (i)): for `B^4 + A^3 = C^11` with `3 ∣ A` and `3 ∤ B`,
we must have `C ≡ 1 [ZMOD 3]`. -/
theorem signs_3_div_A {A B C : ℤ} (heq : B ^ 4 + A ^ 3 = C ^ 11)
    (hA : 3 ∣ A) (hB : ¬ (3 ∣ B)) : C ≡ 1 [ZMOD 3] := by
  have hmod : (B ^ 4 + A ^ 3) % 3 = C ^ 11 % 3 := by rw [heq]
  have hA0 : A % 3 = 0 := Int.emod_eq_zero_of_dvd hA
  have hBne : B % 3 ≠ 0 := fun h => hB (Int.dvd_of_emod_eq_zero h)
  have hB1 : B % 3 = 1 ∨ B % 3 = 2 := by omega
  have hCcases : C % 3 = 0 ∨ C % 3 = 1 ∨ C % 3 = 2 := by omega
  rw [Int.add_emod, int_pow_emod B 3 4, int_pow_emod A 3 3, int_pow_emod C 3 11, hA0] at hmod
  have hLHS : (C % 3) ^ 11 % 3 = 1 := by
    rcases hB1 with hb | hb <;> (rw [hb] at hmod; norm_num at hmod; omega)
  rw [Int.ModEq]
  rcases hCcases with hc | hc | hc
  · rw [hc] at hLHS; norm_num at hLHS
  · rw [hc]; norm_num
  · rw [hc] at hLHS; norm_num at hLHS

/-- Forced mod-3 congruence (`thm:signs` (ii)): if `B^4 + A^3 = C^11` with `3 ∤ A, B, C`,
then `A ≡ 1 [ZMOD 3]` and `C ≡ -1 [ZMOD 3]`. -/
theorem signs_3_ndiv_ABC {A B C : ℤ} (heq : B ^ 4 + A ^ 3 = C ^ 11)
    (hA : ¬ (3 ∣ A)) (hB : ¬ (3 ∣ B)) (hC : ¬ (3 ∣ C)) :
    A ≡ 1 [ZMOD 3] ∧ C ≡ -1 [ZMOD 3] := by
  have hmod : (B ^ 4 + A ^ 3) % 3 = C ^ 11 % 3 := by rw [heq]
  have hAne : A % 3 ≠ 0 := fun h => hA (Int.dvd_of_emod_eq_zero h)
  have hBne : B % 3 ≠ 0 := fun h => hB (Int.dvd_of_emod_eq_zero h)
  have hCne : C % 3 ≠ 0 := fun h => hC (Int.dvd_of_emod_eq_zero h)
  have hAc : A % 3 = 1 ∨ A % 3 = 2 := by omega
  have hBc : B % 3 = 1 ∨ B % 3 = 2 := by omega
  have hCc : C % 3 = 1 ∨ C % 3 = 2 := by omega
  rw [Int.add_emod, int_pow_emod B 3 4, int_pow_emod A 3 3, int_pow_emod C 3 11] at hmod
  rw [Int.ModEq, Int.ModEq]
  rcases hAc with ha | ha <;> rcases hBc with hb | hb <;> rcases hCc with hc | hc <;>
    (rw [ha, hb, hc] at hmod; norm_num at hmod)
  · exact ⟨by rw [ha]; norm_num, by rw [hc]; norm_num⟩
  · exact ⟨by rw [ha]; norm_num, by rw [hc]; norm_num⟩

/-- Forced mod-16 / mod-8 congruence (`thm:signs` (iii)): if `B^4 + A^3 = C^11` with
`2 ‖ A` and `2 ∤ B`, then `C^11 ≡ 9 [ZMOD 16]` and `C ≡ 1 [ZMOD 8]`. -/
theorem signs_2_exact_A {A B C : ℤ} (heq : B ^ 4 + A ^ 3 = C ^ 11)
    (hA2 : 2 ∣ A) (hA4 : ¬ (4 ∣ A)) (hB2 : ¬ (2 ∣ B)) :
    C ^ 11 ≡ 9 [ZMOD 16] ∧ C ≡ 1 [ZMOD 8] := by
  rcases hA2 with ⟨a, rfl⟩
  have ha_odd : a % 2 = 1 := by
    have : ¬ (2 ∣ a) := fun ⟨m, hm⟩ => hA4 ⟨m, by linarith⟩
    omega
  have hB_odd : B % 2 = 1 := by
    have : B % 2 ≠ 0 := fun h => hB2 (Int.dvd_of_emod_eq_zero h)
    omega
  have hA3_mod16 : (2 * a) ^ 3 % 16 = 8 := by
    set qa := a / 2
    have ha_rep : a = 2 * qa + 1 := by omega
    have h1 : (2 * a) ^ 3 = 16 * (4 * qa ^ 3 + 6 * qa ^ 2 + 3 * qa) + 8 := by
      rw [ha_rep]; ring
    omega
  have hB4_mod16 : B ^ 4 % 16 = 1 := by
    set qb := B / 2
    have hB_rep : B = 2 * qb + 1 := by omega
    have hev : 2 ∣ qb * (qb + 1) := (Int.even_mul_succ_self qb).two_dvd
    rcases hev with ⟨t, ht⟩
    have h1 : B ^ 4 = 16 * (qb ^ 4 + 2 * qb ^ 3 + qb ^ 2 + t) + 1 := by
      rw [hB_rep]
      linear_combination 8 * ht
    omega
  have hC11 : C ^ 11 % 16 = 9 := by
    have hsum : (B ^ 4 + (2 * a) ^ 3) % 16 = C ^ 11 % 16 := by rw [heq]
    omega
  have hC8 : C % 8 = 1 := by
    have hC11_mod8 : C ^ 11 % 8 = 1 := by omega
    rw [int_pow_emod C 8 11] at hC11_mod8
    have hcases : C % 8 = 0 ∨ C % 8 = 1 ∨ C % 8 = 2 ∨ C % 8 = 3 ∨
        C % 8 = 4 ∨ C % 8 = 5 ∨ C % 8 = 6 ∨ C % 8 = 7 := by omega
    rcases hcases with h | h | h | h | h | h | h | h
    · rw [h] at hC11_mod8; norm_num at hC11_mod8
    · exact h
    · rw [h] at hC11_mod8; norm_num at hC11_mod8
    · rw [h] at hC11_mod8; norm_num at hC11_mod8
    · rw [h] at hC11_mod8; norm_num at hC11_mod8
    · rw [h] at hC11_mod8; norm_num at hC11_mod8
    · rw [h] at hC11_mod8; norm_num at hC11_mod8
    · rw [h] at hC11_mod8; norm_num at hC11_mod8
  exact ⟨by rw [Int.ModEq]; omega, by rw [Int.ModEq]; omega⟩

end SvhBeal.ProofB
