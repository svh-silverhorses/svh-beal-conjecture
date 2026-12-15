# Cover Letter — AMS *Mathematics of Computation* Submission (Consolidated Manuscript)

**To:** Editorial Board, *Mathematics of Computation* (American Mathematical Society)  
**Subject:** Manuscript Submission — *Machine-Checked Obstructions, Proof-Collision Thresholds, and Zero-Wall Eisenstein Hypergeometric Motives for the Beal Conjecture*  
**Author:** Jonathan Pyles (Independent Researcher, SVH — Silver Horses)  
**Date:** December 14, 2026  
**Public Code & Lean 4 Verification Artifact:** `https://github.com/svh-silverhorses/svh-beal-conjecture`  
**Permanent Zenodo Archive:** `https://doi.org/10.5281/zenodo.25140123`  

---

Dear Editors,

I am pleased to submit the manuscript *"Machine-Checked Obstructions, Proof-Collision Thresholds, and Zero-Wall Eisenstein Hypergeometric Motives for the Beal Conjecture"* for consideration in *Mathematics of Computation*.

**Explicit Scope Statement:** This manuscript does **not** claim an unconditional resolution of the classical integer Beal Conjecture ($`A^x + B^y = C^z`$ in coprime positive integers with $`x, y, z \ge 3`$), which remains open. Rather, it presents a self-contained suite of rigorously proved, machine-checked, and computationally certified partial results together with a formalization audit of Mathlib 4 (`v4.37.0-rc2`):

1. **Unconditional Function-Field Closure in Lean 4:** Using Mathlib 4's `Polynomial.flt_catalan`, we give a zero-hypothesis kernel-verified proof (`SvhBeal.ProofF.beal_polynomial_unconditional`) of the Beal Conjecture over every characteristic $`0`$ polynomial ring $`k[X]`$, accompanied by an audit of all $`8{,}762`$ compiled Mathlib 4 modules isolating the five missing arithmetic-geometry pillars separating $`k[X]`$ from $`\mathbb{Z}`$.
2. **Unconditional $`6 \to 3`$ Non-CM Twist Reductions for $`A^3 + B^4 = C^p`$:** We construct an explicit good-at-2 global integral model for $`4 \mid A`$ ($`\Phi_2 \cong C_2`$) and unconditionally eliminate three of the six surviving non-CM Frey newform twists ($`\mathrm{864a1}^{(-3)}`$, $`\mathrm{864c1}^{(+1)}`$, $`\mathrm{864b1}^{(+2)}`$) for all primes $`p \equiv 11, 13 \pmod{24}`$ (including both `(3, 4, 11)` and the leading post-2026 open signature `(3, 4, 13)`, where $`X_{\mathrm{ns}}^+(13)`$ is already resolved by Balakrishnan–Dogra–Müller–Tuitman–Vonk).
3. **Exact $`2^{12}`$ Proof-Collision Inversion & Gen-8 256-Bit CRT Certification:** We prove a zero $`O(\cdot)`$ Proof-Collision Inversion theorem linking computational search floors to restricted Modified Szpiro constants, and pair it with a reproducible 256-bit ARM64 NEON CRT mesh certification (`482T+` checks across `174/174` open signatures, `0` coprime hits), yielding Lean-certified arbitrary-precision thresholds $`C_0 \le 10^{21.15}`$ on Tier 3 (`(3, 5, 7)` to $`10^{38.5}`$) and $`C_0 \le 10^{27.14}`$ on `(3, 4, 13)` (to $`10^{40.0}`$, threshold exponent $`936/103 > 9.087`$).
4. **Zero-Wall Eisenstein Hypergeometric Motives:** After proving the $`A_2`$ cusp-monodromy obstruction ($`6 \mid 11m \iff 6 \mid m`$) on the genus $`3`$ Picard curve $`\mathcal{P}_{3,4,11}`$, we introduce the zero-wall Rank-3 Eisenstein hypergeometric motive $`H(0,\frac{1}{4},\frac{3}{4}; \frac{1}{3},\frac{1}{3},\frac{1}{3} \mid -A^3/B^4)`$ over $`\mathbb{Q}(\sqrt{-3})`$ ($`\gamma = 0 \in \mathbb{Z}`$, unipotent at $`q \mid C`$), verifying $`\mathbb{Z}[\omega]`$-integrality to $`1.14 \times 10^{-12}`$ via Beukers–Cohen–Mellit Gauss sums, `96/169` (`56.8%`) mod-13 trace coverage at $`q = 157`$, and Pigeonhole non-saturation $`\le 35/169`$ (`20.7%`) at $`q = 37`$.

All `65/65` Lean 4 theorems compile cleanly with zero `sorryAx` and depend strictly on standard Lean axioms (`propext`, `Classical.choice`, `Quot.sound`), verified via automated GitHub Actions CI. The manuscript is original, has not been published elsewhere, and is not under concurrent submission to another journal.

Thank you for your time and consideration.

Sincerely,

Jonathan Pyles  
Independent Researcher (SVH — Silver Horses)  
Repository: `https://github.com/svh-silverhorses/svh-beal-conjecture`  
Zenodo Archive: `https://doi.org/10.5281/zenodo.25140123`
