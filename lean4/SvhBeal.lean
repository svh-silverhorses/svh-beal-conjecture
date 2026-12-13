/-
Copyright (c) 2026 Jonathan Pyles. All rights reserved.
Released under MIT license as described in the file LICENSE.
Authors: Jonathan Pyles
-/
import SvhBeal.ProofA_Valleys
import SvhBeal.ProofB_Z0_11
import SvhBeal.ProofC_DarmonC5
import SvhBeal.ProofD_Collision
import SvhBeal.SeriesI_Eisenstein
import SvhBeal.ProofE_A03_EisensteinPicard
import SvhBeal.ProofF_MathlibFLT_Hypergeometric

/-!
# SVH Beal Conjecture — Lean 4 Formal Verification Root

Imports all six complete, axiom-clean proof modules covering SVH Monograph Series I–X
and the Approach A03 / Eisenstein Picard / A08 discoveries:
- `SvhBeal.ProofA_Valleys` — Polynomial near-miss valleys & Mason–Stothers contradiction
- `SvhBeal.ProofB_Z0_11` — `(3, 4, 11)` Riemann–Hurwitz genera, local signs & `Z_0(11) → E_396`
- `SvhBeal.ProofC_DarmonC5` — Binary radical leakage, Darmon `C_(3,5,7)` & `C_7` Node-Thickness Wall
- `SvhBeal.ProofD_Collision` — Proof-Collision Inversion (`2^12` cancellation & `log_10` closure)
- `SvhBeal.SeriesI_Eisenstein` — `ℤ[ω]` Eisenstein norm/splitting & `k ≥ 3` Beal parity lemma
- `SvhBeal.ProofE_A03_EisensteinPicard` — A03 symplectic/root-number kills (`6 → 3`), Eisenstein Picard curves & `X_ns^+(11)` cusp polynomial
-/
