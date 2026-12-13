/-
Copyright (c) 2026 Jonathan Pyles. All rights reserved.
Released under MIT license as described in the file LICENSE.
Authors: Jonathan Pyles
-/
import Mathlib.Tactic

/-!
# Series I & VII: Eisenstein Ring `ℤ[ω]` Arithmetic, `λ = 1 - ω` Ramification, and `k ≥ 3` Parity

Formalizes foundational algebraic and 2-adic lemmas used across SVH Series I, VII, and X:
1. Self-contained Eisenstein integers `ℤ[ω]` (`ω^2 + ω + 1 = 0`), multiplicative norm
   `N(a + bω) = a^2 - ab + b^2`, positive definiteness, `N(λ) = 3` for `λ = 1 - ω`,
   exact ramification `λ^2 = -3ω`, and exact cubic splitting `(a+b)(a+bω)(a+bω^2) = a^3 + b^3`.
2. Unconditional Beal 2-adic parity lemma (`Series VII / Proof D`): for any pairwise coprime
   integer triple `A^x + B^y = C^z` with `x, y, z ≥ 3`, exactly one of `A, B, C` is even,
   forcing `8 ∣ A^x · B^y · C^z` (`k = v_2(A^x B^y C^z) ≥ 3`, excluding `k ∈ {1, 2}`).
-/

namespace SvhBeal.SeriesI

/-- An Eisenstein integer `a + b·ω` where `ω^2 + ω + 1 = 0`. -/
@[ext]
structure EisensteinInt where
  /-- Rational integer coordinate `a`. -/
  a : ℤ
  /-- Coefficient `b` of `ω = (-1 + i√3)/2`. -/
  b : ℤ

namespace EisensteinInt

/-- Addition in `ℤ[ω]`. -/
def add (z w : EisensteinInt) : EisensteinInt :=
  ⟨z.a + w.a, z.b + w.b⟩

/-- Multiplication in `ℤ[ω]` using `ω^2 = -1 - ω`. -/
def mul (z w : EisensteinInt) : EisensteinInt :=
  ⟨z.a * w.a - z.b * w.b, z.a * w.b + z.b * w.a - z.b * w.b⟩

/-- Norm `N(a + bω) = a^2 - ab + b^2`. -/
def norm (z : EisensteinInt) : ℤ :=
  z.a ^ 2 - z.a * z.b + z.b ^ 2

/-- Embedding of rational integers `n ↦ n + 0·ω`. -/
def ofInt (n : ℤ) : EisensteinInt := ⟨n, 0⟩

/-- Primitive cube root of unity `ω`. -/
def omega : EisensteinInt := ⟨0, 1⟩

/-- Square `ω^2 = -1 - ω`. -/
def omegaSq : EisensteinInt := ⟨-1, -1⟩

/-- Ramified prime `λ = 1 - ω` above `3` in `ℤ[ω]`. -/
def lam : EisensteinInt := ⟨1, -1⟩

/-- Multiplicativity of the Eisenstein norm: `N(z·w) = N(z)·N(w)`. -/
theorem norm_mul (z w : EisensteinInt) : norm (mul z w) = norm z * norm w := by
  unfold norm mul
  dsimp
  ring

/-- The Eisenstein norm is everywhere non-negative. -/
theorem norm_nonneg (z : EisensteinInt) : 0 ≤ norm z := by
  unfold norm
  nlinarith [sq_nonneg (2 * z.a - z.b), sq_nonneg z.b]

/-- `N(z) = 0` if and only if `z = 0`. -/
theorem norm_eq_zero_iff (z : EisensteinInt) : norm z = 0 ↔ z = ⟨0, 0⟩ := by
  constructor
  · intro h
    unfold norm at h
    have h1 : (2 * z.a - z.b) ^ 2 + 3 * z.b ^ 2 = 0 := by linarith
    have hb : z.b = 0 := by nlinarith [sq_nonneg (2 * z.a - z.b), sq_nonneg z.b]
    have ha : z.a = 0 := by nlinarith [sq_nonneg (2 * z.a - z.b)]
    ext <;> assumption
  · rintro rfl
    unfold norm
    norm_num

/-- `ω^2 = -1 - ω` and `ω^3 = 1` inside `ℤ[ω]`. -/
theorem omega_identities :
    mul omega omega = omegaSq ∧ mul omegaSq omega = ofInt 1 := by
  unfold mul omega omegaSq ofInt
  constructor <;> (ext <;> norm_num)

/-- Exact ramification of `3` in `ℤ[ω]`: `N(λ) = 3` and `λ^2 = -3ω`. -/
theorem lambda_ramification :
    norm lam = 3 ∧ mul lam lam = mul (ofInt (-3)) omega := by
  unfold norm mul lam ofInt omega
  constructor
  · norm_num
  · ext <;> norm_num

/-- Exact cubic splitting `(a + b)(a + bω)(a + bω^2) = a^3 + b^3` in `ℤ[ω]` (Series I). -/
theorem cubic_factorization (a b : ℤ) :
    mul (mul ⟨a + b, 0⟩ ⟨a, b⟩) ⟨a - b, -b⟩ = ofInt (a ^ 3 + b ^ 3) := by
  unfold mul ofInt
  ext <;> dsimp <;> ring

end EisensteinInt

/-- Helper: if `2 ∣ n` and `3 ≤ e`, then `8 ∣ n^e`. -/
private lemma eight_dvd_pow_of_even {n : ℤ} {e : ℕ} (hn : 2 ∣ n) (he : 3 ≤ e) :
    8 ∣ n ^ e := by
  rcases hn with ⟨m, rfl⟩
  have hpow : (2 * m) ^ e = 2 ^ e * m ^ e := mul_pow 2 m e
  rw [hpow]
  have h8 : (8 : ℤ) ∣ (2 : ℤ) ^ e := by
    have : e = 3 + (e - 3) := by omega
    rw [this, pow_add]
    exact ⟨2 ^ (e - 3), by norm_num⟩
  exact dvd_mul_of_dvd_left h8 (m ^ e)

/-- Series VII / Proof D 2-adic parity lemma: for any pairwise coprime Beal triple
`A^x + B^y = C^z` with `x, y, z ≥ 3`, exactly one of `A, B, C` is even, and consequently
`8 ∣ A^x · B^y · C^z` (`v_2 ≥ 3`, excluding `k ∈ {1, 2}` unconditionally). -/
theorem beal_parity_and_k_ge_3 {A B C : ℤ} {x y z : ℕ}
    (hx : 3 ≤ x) (hy : 3 ≤ y) (hz : 3 ≤ z)
    (heq : A ^ x + B ^ y = C ^ z)
    (hAB : ¬ (2 ∣ A ∧ 2 ∣ B))
    (hBC : ¬ (2 ∣ B ∧ 2 ∣ C))
    (hAC : ¬ (2 ∣ A ∧ 2 ∣ C)) :
    ((2 ∣ A ∧ ¬ 2 ∣ B ∧ ¬ 2 ∣ C) ∨
     (¬ 2 ∣ A ∧ 2 ∣ B ∧ ¬ 2 ∣ C) ∨
     (¬ 2 ∣ A ∧ ¬ 2 ∣ B ∧ 2 ∣ C)) ∧
    8 ∣ A ^ x * B ^ y * C ^ z := by
  have hodd_pow : ∀ (u : ℤ) (e : ℕ), ¬ (2 ∣ u) → (u ^ e) % 2 = 1 := by
    intro u e hu
    have hu1 : u % 2 = 1 := by
      have : u % 2 ≠ 0 := fun h => hu (Int.dvd_of_emod_eq_zero h)
      omega
    induction e with
    | zero => norm_num
    | succ k ih =>
      rw [pow_succ, Int.mul_emod, ih, hu1]
      norm_num
  have hparity : (2 ∣ A ∧ ¬ 2 ∣ B ∧ ¬ 2 ∣ C) ∨
      (¬ 2 ∣ A ∧ 2 ∣ B ∧ ¬ 2 ∣ C) ∨
      (¬ 2 ∣ A ∧ ¬ 2 ∣ B ∧ 2 ∣ C) := by
    by_cases hA : 2 ∣ A
    · left
      exact ⟨hA, fun hB => hAB ⟨hA, hB⟩, fun hC => hAC ⟨hA, hC⟩⟩
    · by_cases hB : 2 ∣ B
      · right; left
        exact ⟨hA, hB, fun hC => hBC ⟨hB, hC⟩⟩
      · by_cases hC : 2 ∣ C
        · right; right
          exact ⟨hA, hB, hC⟩
        · exfalso
          have h1 := hodd_pow A x hA
          have h2 := hodd_pow B y hB
          have h3 := hodd_pow C z hC
          have hmod : (A ^ x + B ^ y) % 2 = (C ^ z) % 2 := by rw [heq]
          omega
  refine ⟨hparity, ?_⟩
  rcases hparity with ⟨hA, _, _⟩ | ⟨_, hB, _⟩ | ⟨_, _, hC⟩
  · have h8 := eight_dvd_pow_of_even hA hx
    exact dvd_mul_of_dvd_left (dvd_mul_of_dvd_left h8 _) _
  · have h8 := eight_dvd_pow_of_even hB hy
    exact dvd_mul_of_dvd_left (dvd_mul_of_dvd_right h8 _) _
  · have h8 := eight_dvd_pow_of_even hC hz
    exact dvd_mul_of_dvd_right h8 _

end SvhBeal.SeriesI
