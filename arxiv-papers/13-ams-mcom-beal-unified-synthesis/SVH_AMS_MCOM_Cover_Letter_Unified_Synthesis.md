# Cover Letter — AMS *Mathematics of Computation* Submission (Beal Conjecture Unified Synthesis & Bridges)

**To:** Editorial Board, *Mathematics of Computation* (American Mathematical Society)  
**Subject:** Manuscript Submission — *Beal's Conjecture, Hypergeometric Motives, and Classical-Law Algebraic Bridges: A 104-Theorem Lean 4, PWZ (A=B), and NIST DLMF Chapter 16 Unified Synthesis*  
**Author:** Jonathan Pyles (Independent Researcher, SVH — Silver Horses)  
**Date:** December 25, 2026  
**MSC (2020):** Primary `11D41`, `11Y50`; Secondary `11F80`, `11G05`, `11G30`, `11M26`, `33C20`, `33F10`, `68V15`  
**Primary Foundations Repository:** https://github.com/svh-silverhorses/svh-beal-conjecture  
**Unified Synthesis & Bridges Repository:** https://github.com/svh-silverhorses/svh-beal-hypergeometric-synthesis  
**Permanent Zenodo Open-Access Archival DOIs:** https://doi.org/10.5281/zenodo.25588205 *(Unified Synthesis)* &nbsp;|&nbsp; https://doi.org/10.5281/zenodo.25140123 *(Foundations)* &nbsp;|&nbsp; https://doi.org/10.5281/zenodo.25589062 *(Textbook & Euler ζ(4))* &nbsp;|&nbsp; https://doi.org/10.5281/zenodo.25589549 *(Comparative Atlas)*

---

Dear Editors,

I am pleased to submit the revised and expanded unified synthesis manuscript, *"Beal's Conjecture, Hypergeometric Motives, and Classical-Law Algebraic Bridges: A 104-Theorem Lean 4, PWZ (A=B), and NIST DLMF Chapter 16 Unified Synthesis,"* for consideration in *Mathematics of Computation*.

**Explicit Scope & Scientific Honesty Statement:** This manuscript makes **zero claim** of an unconditional proof of the classical integer Beal Conjecture ($A^x + B^y = C^z$ in coprime positive integers with $x, y, z \ge 3$), an unconditional closure of signature `(3, 4, 13)`, or a proof of the classical Riemann Hypothesis over $\mathbb{Q}$. All three remain open. Recent 2025–2026 preprints on `(3, 4, p)`, `(3, 5, 7)`, and `(3, 3, p)` are explicitly marked as preprints pending peer review. Rather, this submission consolidates and advances our December 2026 computational, formal, and symbolic program through **six machine-checked, publicly reproducible contributions**:

1. **Kernel-Verified Infinite-Family Mathlib4 Pillar 3 PR (`A03_Halberstadt_Symplectic_PR.lean`) & Structural Laws (`AtlasAndTextbookLaws.lean`):**
   Upgrades single-prime `ZMod 11` and `ZMod 13` checks into an upstream-ready Lean 4 + Mathlib4 module compiling cleanly via `lake env lean` (`0` errors, `0` warnings, `0 sorryAx`). Using Mathlib4's `legendreSym` quadratic reciprocity, it proves $\left(\frac{2}{p}\right) = -1 \neq +1 = \left(\frac{3}{p}\right)$ eliminating Frey twist `864a1^(-3)` across **every prime $p \equiv 11, 13 \pmod{24}$**, proves via multiplicative-order induction that every Window-2 solution satisfies $C \equiv 9 \pmod{16}$ across **every odd exponent $p \ge 1$**, formalizes the universal $4 \mid A$ good-at-2 model and Halberstadt $\mathrm{III}^{\ast}$ mod-8 root-number table, and kernel-verifies all `8` Comparative Atlas (`M.1`–`S.3`) and Unified Textbook structural laws.
2. **Joint Non-GRH `(3, 4, 13)` Frontier Architecture:**
   Composes Balakrishnan–Dogra–Müller–Tuitman–Vonk's (2019 *Annals of Mathematics*) unconditional `7`-point closure of $`X_{\mathrm{ns}}^+(13)`$ directly with our kernel-verified `6 → 3` twist halving and Rank-3 Eisenstein motive trace sparsity (`20.7%` at $q = 37$, `56.8%` at $q = 157$), isolating the exact three surviving non-CM twists (`864a1^(+2)`, `864b1^(-6)`, `864c1^(+2)`) without GRH.
3. **AM–GM Sharpened Proof-Collision Landing Strip vs. Pasten (2024):**
   Couples our `482T+` check ARM64 NEON CRT mesh with our new pure-integer weighted AM–GM + Eisenstein norm theorem (`beal_amgm_integer_radical_sharpener`), unconditionally lifting certified Modified Szpiro closure ceilings at $K = 6 + \eta = 8$ by **`11.95×` to `24.56×` at zero extra compute**: `(3, 5, 7)` from $10^{21.15} \to 10^{22.40}$, `(3, 4, 13)` from $10^{27.14} \to 10^{28.53}$, `(3, 4, 23)` from $10^{41.29} \to 10^{42.68}$, and `(4, 5, 23)` from $10^{109.24} \to \mathbf{10^{110.32}}$ (at $M \gt 10^{54.0}$), mapped transparently against Pasten's (2024 *Inventiones*) subexponential $abc$ advances.
4. **Exact $\mathbb{Q}$ PWZ (*A=B*) Engine & NIST DLMF Chapter 16 Unification (`19/19` Live Certs):**
   Delivers a zero-dependency exact-`Rational` engine (`svh_pwz_dlmf_engine.rb`, `< 0.2 s`) unifying Gosper indefinite summation (including provable harmonic non-summability), four pointwise WZ 1-line rational certificates (including balanced Pfaff–Saalschütz $`{}_3F_2(1)`$), and NIST DLMF Chapter 16 directly on SVH's Rank-3 factor $`G(t) = {}_3F_2(\frac{2}{3}, \frac{11}{12}, \frac{17}{12};\thinspace 1, 1;\thinspace t)`$ — proving exact excess $s = -1 \implies K = 0.7892164650\dots$, exact third-order Picard–Fuchs ODE (`0/1` residual for $m = 1 \dots 25$), exact origin slope $G'(0) = 187/216$, Clausen's exact square lift, stochastic Arrow–Harris–Marschak quantiles, and Simpson–DFT equivalence (`2.22e-16` error).
5. **`17 U.S.C. § 102(b)` Public-Commons Attribution & Two Machine-Checked Algebraic Bridge Suites (`A3` & `A4`):**
   Under an explicit **`17 U.S.C. § 102(b)` copyright and attribution boundary** — treating classical mathematical laws and historical operations formulas as uncopyrightable public-commons facts derived in original prose with primary historical attribution, cleanly separated from MIT-licensed original Lean 4 code, Ruby/C++ engines, custom editorial graphics, DigiCert RFC 3161 timestamps, and open-access archival deposits on Zenodo (CERN/OpenAIRE's general-purpose repository) — we present two new kernel-verified Lean 4 bridge suites:
   - **Suite A3 — Five Classical-Laws-to-Diophantine-Frontiers Bridges (`ClassicalToFrontierBridges.lean`, `6` theorems, `5` standalone papers):** Weighted AM–GM + Eisenstein Szpiro lift (`11.95×`–`24.56×`); Harris EOQ Joukowsky $J(k)$ & Newsvendor $\phi(k)$ giving exact Beal–Frey $`j(E_{\mathrm{Frey}}) = 128(2J+1)^3/(J+1) = 256(1-\phi+\phi^2)^3/[\phi(1-\phi)]^2 \ge 1728`$; $`\mathrm{SL}_2(\mathbb{Z})`$ unipotent inverse duality $`M_\phi \cdot M_\mu = I`$ straightening SVH's Rank-3 Planck corridor onto $(0, \infty)$; Cardano depressed cubic $\iff$ DLMF §16.2 excess $s = -1$ plus universal Vieta multiplier reciprocity $`g'(z_1)g'(z_2) = 1`$ over any field $K$; and Simpson $H = 1$ decimation $(1 - \frac{1}{16})\zeta(4) = \frac{\pi^4}{96}$ unifying $2$-adic box parity with Dirichlet's Eisenstein class-number identity $`L(1, \chi_{-3}) = \frac{\pi}{3\sqrt{3}}`$ ($h(\mathbb{Z}[\omega]) = 1$).
   - **Suite A4 — Four Riemann Hypothesis Argand-Clock & SL₂(ℤ) Bridges (`RiemannHypothesisClockBridges.lean`, `4` theorems, `31/31` live certs):** Proves the critical-line clock equivalence $\mathrm{Re}(s) = \frac{1}{2} \iff \lvert 1 - 1/s \rvert = 1$, exact $`\mathrm{SL}_2(\mathbb{Z})`$ Eisenstein order-3 factorization $`M_g = S \cdot M_\mu`$ ($`M_g^2 - M_g + I = 0`$) and circle inversion $g(1 - s)g(s) = 1$, EOQ Joukowsky off-line divergence $J(r) \gt 1$ in Li's (1997) criterion, and Cardano depressed-cubic degree-3 Jensen hyperbolicity — paired transparently with the three open analytic walls to RH over $\mathbb{Q}$.
6. **Strict Anti-Double-Counting Audited Ecosystem Census (`104 / 104` Machine-Verified):**
   Reports deduplicated totals across all four repositories with explicit domain separation: **A1 (Beal / Number Theory Lean 4) = `67` unique theorems** (`69` gross, `+ 2` helper lemmas), **A2 (Atlas `5` + Textbook `3` Lean 4) = `8`**, **A3 (Classical-to-Frontier Bridges Lean 4) = `6`**, and **A4 (RH Argand-Clock & $\mathrm{SL}_2(\mathbb{Z})$ Bridges Lean 4) = `4`**, totaling **`85` unique Lean 4 theorems** (`#print axioms` audited in `AXIOM_AUDIT_LOG.txt`, `0 sorryAx`, standard axioms only) plus **B = `19` live exact $\mathbb{Q}$ PWZ/DLMF certificates** = **`104 / 104` (`100%` machine-verified)** (`106` incl. `2` helper lemmas), while keeping Category D (`4,444` Argand clocks and `65` Gen-8 floors) strictly separate.

### Included Submission Artifacts
- `SVH_Beal_Conjecture_Unified_Synthesis_AMS_MCOM.tex` — Complete `amsart` LaTeX manuscript (33-entry bibliography, MSC 2020)
- `SVH_Beal_Conjecture_Unified_Synthesis_AMS_MCOM.pdf` — Natural-flow full-proof typeset journal PDF with embedded bold vector figures
- `SVH_Beal_Conjecture_Unified_Synthesis_Illustrated_Article.md` — GitHub-native illustrated companion article
- `SVH_Beal_Conjecture_Unified_Synthesis_AMS_MCOM_Source.tar.gz` — Self-contained AMS/arXiv source & verification archive
- `MANIFEST_All_Synthesis_Artifacts.csv` — Complete master manifest of all synthesis code, proofs, bridge papers, and ledgers
- Four Lean 4 modules (`A03_Halberstadt_Symplectic_PR.lean`, `AtlasAndTextbookLaws.lean`, `ClassicalToFrontierBridges.lean`, `RiemannHypothesisClockBridges.lean`), `AXIOM_AUDIT_LOG.txt`, exact ℚ verifier scripts, and verified CSV ledgers

This manuscript is original, has not been published in a peer-reviewed journal, and is not under concurrent submission elsewhere. Thank you for your time, editorial stewardship, and consideration.

Sincerely,

**Jonathan Pyles**  
Independent Researcher (SVH — Silver Horses)  
GitHub (Foundations Edition): https://github.com/svh-silverhorses/svh-beal-conjecture  
GitHub (Unified Synthesis & Bridges): https://github.com/svh-silverhorses/svh-beal-hypergeometric-synthesis  
Zenodo Open-Access Archival DOIs: https://doi.org/10.5281/zenodo.25588205 (Unified Synthesis) | https://doi.org/10.5281/zenodo.25140123 (Foundations) | https://doi.org/10.5281/zenodo.25589062 (Textbook & Euler ζ(4)) | https://doi.org/10.5281/zenodo.25589549 (Comparative Atlas)
