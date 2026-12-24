# Cover Letter — AMS *Mathematics of Computation* Submission (Hypergeometric & Mathlib4 Edition)

**To:** Editorial Board, *Mathematics of Computation* (American Mathematical Society)  
**Subject:** Hypergeometric & Mathlib4 Edition Manuscript Submission — *Infinite-Family Machine-Checked Obstructions, Proof-Collision Ceilings, and Petkovšek–Wilf–Zeilberger / NIST DLMF Chapter 16 Unification for the Beal Conjecture*  
**Author:** Jonathan Pyles (Independent Researcher, SVH — Silver Horses)  
**Date:** December 23, 2026  
**MSC (2020):** Primary `11D41`, `11Y50`; Secondary `11F80`, `11G05`, `11G30`, `33C20`, `33F10`, `68V15`  
**Primary Repository (Foundations Edition + AMS Editions):** https://github.com/svh-silverhorses/svh-beal-conjecture  
**Unified Hypergeometric & Mathlib4 Synthesis Repository:** https://github.com/svh-silverhorses/svh-beal-hypergeometric-synthesis  
**Permanent Zenodo DOIs:** https://doi.org/10.5281/zenodo.25588205 *(Hypergeometric & Mathlib4 Edition, v2026.12.23.1)* &nbsp;|&nbsp; https://doi.org/10.5281/zenodo.25140123 *(Foundations Edition)*  

---

Dear Editors,

I am pleased to submit the Hypergeometric & Mathlib4 Edition research article, *"Infinite-Family Machine-Checked Obstructions, Proof-Collision Ceilings, and Petkovšek–Wilf–Zeilberger / NIST DLMF Chapter 16 Unification for the Beal Conjecture,"* for consideration in *Mathematics of Computation*.

**Explicit Scope & Scientific Honesty Statement:** This manuscript does **not** claim an unconditional resolution of the classical integer Beal Conjecture ($A^x + B^y = C^z$ in coprime positive integers with $x, y, z \ge 3$), nor an unconditional closure of signature `(3, 4, 13)`. Both remain open over $\mathbb{Z}$. Recent 2025–2026 preprints on `(3, 4, p)`, `(3, 5, 7)`, and `(3, 3, p)` are explicitly labeled as preprints pending peer review. Rather, this Hypergeometric & Mathlib4 Edition article extends our December 14, 2026 Foundations Edition consolidated manuscript with five substantial, fully reproducible formal, Diophantine, and symbolic-analytic advances:

1. **Kernel-Verified Infinite-Family Mathlib4 Pillar 3 PR (`A03_Halberstadt_Symplectic_PR.lean`):**
   Upgrades Foundations Edition's single-prime `ZMod 11` and `ZMod 13` checks into an upstream-ready Lean 4 + Mathlib4 module compiling cleanly via `lake env lean` (`0` errors, `0` warnings, `0` `sorry`). Using Mathlib's `legendreSym` quadratic reciprocity, it proves the global symplectic contradiction $\left(\frac{2}{p}\right) = -1 \neq +1 = \left(\frac{3}{p}\right)$ eliminating Frey twist `864a1^(-3)` across **every prime $p \equiv 11, 13 \pmod{24}$**, and proves via multiplicative-order induction that every Window-2 solution satisfies $C \equiv 9 \pmod{16}$ across **every odd exponent $p \ge 1$**, alongside the universal $4 \mid A$ good-at-2 model and Halberstadt Kodaira $\mathrm{III}^{\ast}$ mod-8 root-number table — directly targeting Pillar 3 of our 8,762-module Mathlib4 audit.
2. **Joint Non-GRH `(3, 4, 13)` Frontier Architecture:**
   Composes Balakrishnan–Dogra–Müller–Tuitman–Vonk's (2019 *Annals of Mathematics*) unconditional `7`-point closure of $`X_{\mathrm{ns}}^+(13)`$ directly with our kernel-verified `6 → 3` twist halving and Rank-3 Eisenstein motive trace sparsity (`20.7%` at $q = 37$, `56.8%` at $q = 157$), isolating the exact three surviving non-CM twists (`864a1^(+2)`, `864b1^(-6)`, `864c1^(+2)`) without GRH.
3. **Expanded Zero $O(\cdot)$ Proof-Collision Ladder vs. Pasten (2024):**
   Certifies exact Modified Szpiro closure ceilings at $K = 6 + \eta = 8$ across our `482T+` check ARM64 NEON CRT mesh, spanning $`C_0^{\max} = 10^{21.15}`$ on `(3, 5, 7)` ($M \gt 10^{38.5}$) and $10^{27.14}$ on `(3, 4, 13)` ($M \gt 10^{40.0}$) up to $10^{41.29}$ on `(3, 4, 23)` ($M \gt 10^{43.5}$) and **$10^{109.24}$** on `(4, 5, 23)` ($M \gt 10^{54.0}$), quantitatively charting the remaining exponential-to-polynomial gap relative to Pasten's (2024 *Inventiones*) subexponential $abc$ advances.
4. **Petkovšek–Wilf–Zeilberger (*A=B*) Exact $\mathbb{Q}$ Engine & NIST DLMF Chapter 16 Unification:**
   Delivers a zero-dependency exact-`Rational` verification engine (`svh_pwz_dlmf_engine.rb`, `19/19` live certificates in `< 0.2 s`) unifying Gosper indefinite summation (and harmonic non-summability), four pointwise WZ 1-line rational certificates (including balanced Pfaff–Saalschütz $`{}_3F_2(1)`$), and NIST DLMF Chapter 16 directly on SVH's Rank-3 factor $`G(t) = {}_3F_2(\frac{2}{3}, \frac{11}{12}, \frac{17}{12};\enspace 1, 1;\enspace t)`$. We prove that DLMF §16.2 parametric excess $s = -1$ produces SVH's exact lower Planck residue $K = 0.7892164650\dots$ and mirrors SVH's zero-wall monodromy law $\gamma \in \mathbb{Z}$; DLMF §16.8 yields its exact third-order Picard–Fuchs ODE (`0/1` residual across $m = 1 \dots 25$) with `MUM(0)` exponents and three non-logarithmic outer branches; DLMF §16.3.1 gives exact slope $G'(0) = 187/216$ and curvature $G''(0) = 623645/373248$; and DLMF §16.12.2 lifts $`{}_2F_1(\frac{1}{3}, \frac{1}{4};\enspace \frac{13}{12};\enspace z)^2`$ exactly into $`{}_3F_2`$.
5. **Strict Anti-Double-Counting Ecosystem Census & Complete `94 / 94` Machine Verification (`AtlasAndTextbookLaws.lean` + `AXIOM_AUDIT_LOG.txt`):**
   Reports audited, deduplicated totals across all four public repositories with explicit domain separation: **A1 (Beal / Number Theory Lean 4) = `67` unique theorems** (`69` gross, `+ 2` helper lemmas), **A2 (Comparative Atlas `5` + Unified Textbook `3` Lean 4) = `8` unique theorems** (`AtlasAndTextbookLaws.lean`, `#print axioms` audited with `0 sorryAx`, standard axioms only, and zero axioms on `S.1` & `S.2`), totaling **`75` unique Lean 4 theorems** (`77` gross) plus **B = `19` exact $\mathbb{Q}$ symbolic certificates** = **`94 / 94` (`100%` machine-verified)** (`96` incl. `2` Lean helper lemmas), while keeping Category D (`4,444` verified Argand clocks and `65` Gen-8 signature floors) strictly separate.

### Included Submission Artifacts
- `Beal_Hypergeometric_Mathlib4_Edition_AMS_MCOM.tex` — Complete `amsart` LaTeX manuscript (with 25-entry bibliography and MSC2020 classifications)
- `Beal_Hypergeometric_Mathlib4_Edition_AMS_MCOM.pdf` — Typeset journal PDF edition with embedded figures
- `Beal_Hypergeometric_Mathlib4_Illustrated_Article.md` — Illustrated Markdown companion edition
- `SVH_Beal_Hypergeometric_Mathlib4_AMS_Source.tar.gz` — Complete arXiv / AMS source & verification bundle
- `A03_Halberstadt_Symplectic_PR.lean`, `AtlasAndTextbookLaws.lean`, `AXIOM_AUDIT_LOG.txt`, `svh_pwz_dlmf_engine.rb`, and three verified CSV ledgers (`SVH_PWZ_DLMF_Verified_Certificates.csv`, `SVH_Ecosystem_Theorem_Census.csv`, `beal_conjecture_status_ledger.csv`)

This manuscript is original, has not been published elsewhere, and is not under concurrent submission to another journal. Thank you for your time, editorial stewardship, and consideration.

Sincerely,

**Jonathan Pyles**  
Independent Researcher (SVH — Silver Horses)  
GitHub (Foundations Edition): https://github.com/svh-silverhorses/svh-beal-conjecture  
GitHub (Hypergeometric & Mathlib4 Edition): https://github.com/svh-silverhorses/svh-beal-hypergeometric-synthesis  
Zenodo DOIs: https://doi.org/10.5281/zenodo.25588205 (Synthesis v2026.12.23.1) | https://doi.org/10.5281/zenodo.25140123 (Foundations) | https://doi.org/10.5281/zenodo.25586298 (Atlas) | https://doi.org/10.5281/zenodo.25586302 (Textbook)
