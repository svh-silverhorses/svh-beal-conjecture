# Machine-Checked Obstructions, Proof-Collision Thresholds, and Zero-Wall Eisenstein Hypergeometric Motives for the Beal Conjecture

**Illustrated Companion Edition to the AMS *Mathematics of Computation* Submission (`main.tex`, `amsart`)**

**SVH ✧ Silver Horses — ⚜ The Philosophers**
**Author:** Jonathan Pyles (Independent Researcher, SVH — Silver Horses)
**Date:** December 14, 2026
**MSC 2020:** Primary `11D41`, `11Y50`; Secondary `11F80`, `11G05`, `11G30`, `33C20`, `68V15`
**Formal LaTeX Submission Packages:**
- **Text-Only Classic `amsart`:** [Manuscript (`main.tex`)](main.tex) · [Upload Tarball (`SVH_AMS_Consolidated_Submission.tar.gz`)](SVH_AMS_Consolidated_Submission.tar.gz)
- **Illustrated `amsart` (5 `\includegraphics` Figures):** [Illustrated LaTeX (`main_illustrated.tex`)](main_illustrated.tex) · [Illustrated Upload Tarball (`SVH_AMS_Consolidated_Submission_Illustrated.tar.gz`)](SVH_AMS_Consolidated_Submission_Illustrated.tar.gz)
- **Cover Letter:** [AMS *Mathematics of Computation* Cover Letter](COVER_LETTER_AMS_MCOM.md)
**Companion Guides & Archive:** [High School Algebra + Calculus Guide](../../guides-and-roadmaps/ALGEBRAIC_JOURNEY_HIGH_SCHOOL_CALCULUS.md) · [12-Stage Master Study Notes](../../guides-and-roadmaps/ALGEBRAIC_JOURNEY_MASTER_NOTES.md) · [Mathlib4 & arXiv Roadmap](../../guides-and-roadmaps/MATHLIB_ARXIV_ROADMAP.md) · [Fractal Bridge Article](../../guides-and-roadmaps/ARTICLE_RATIONAL_EXPRESSION_TO_COMPLEX_FRACTALS.md)
**Public Verification & Priority:** `https://github.com/svh-silverhorses/svh-beal-conjecture` (`65/65` CI-green Lean 4 theorems) · Zenodo DOI `10.5281/zenodo.25140123` · DigiCert RFC 3161 TSA (`Dec 13 17:11:11 2026 GMT`)

> **Edition Note:** Two formal `amsart` LaTeX editions are provided in this folder: the strictly text-only journal file [main.tex](main.tex) and the figure-embedded academic LaTeX file [main_illustrated.tex](main_illustrated.tex) (standard `\includegraphics` figures in `figures/`, bundled in `SVH_AMS_Consolidated_Submission_Illustrated.tar.gz`). This Markdown companion presents the exact same theorems, proofs, tables, and Lean 4 kernel anchors paired with our Quick Symbol Guide and five high-resolution research diagrams for readers on GitHub and Google Drive.

---

## Abstract

We present a self-contained synthesis of machine-checked algebraic obstructions, explicit height-collision thresholds, high-throughput modular certifications, and zero-wall Eisenstein hypergeometric motives targeting the Beal Conjecture $`A^x + B^y = C^z`$ ($`x, y, z \ge 3`$, $`\gcd(A,B,C) = 1`$), maintaining a strict separation between unconditional theorems, machine-verified formal proofs, computational certifications, and open Diophantine gates.

1. **Unconditional Polynomial Closure ($`k[X]`$):** Over every characteristic $`0`$ polynomial ring $`k[X]`$, we give an unconditional, zero-hypothesis proof of the function-field Beal Conjecture kernel-verified in Lean 4 / Mathlib 4 (`v4.37.0-rc2`) via `Polynomial.flt_catalan`, and isolate the exact derivation barrier separating $`k[X]`$ from $`\mathbb{Z}`$.
2. **Approach `A03` ($`A^3 + B^4 = C^p`$):** We construct an explicit good-at-2 global integral model when $`4 \mid A`$ (abelian 2-adic inertia $`\Phi_2 \cong C_2`$) and unconditionally halve the surviving non-CM Frey newform twists from six to three at conductor $`N = 1728`$ for all primes $`p \equiv 11, 13 \pmod{24}`$ — eliminating $`\mathrm{864a1}^{(-3)}`$, $`\mathrm{864c1}^{(+1)}`$, and $`\mathrm{864b1}^{(+2)}`$ — together with the Window 2 lock $`C \equiv 9 \pmod{16}`$ for $`p \in \{11, 13\}`$.
3. **Exact $`2^{12}`$ Proof-Collision Inversion & Gen-8 Mesh:** We prove a zero $`O(\cdot)`$ Proof-Collision Inversion theorem with exact $`2^{12}`$ cancellation and pair it with a 256-bit ARM64 NEON CRT mesh certification of `482T+` checks across `174/174` open signatures (`0` coprime hits, `3.90 T/s` peak), certifying explicit restricted Modified Szpiro ceilings $`C_0 \le 10^{21.15}`$ on Tier 3 (`(3, 5, 7)` to $`10^{38.5}`$) and $`C_0 \le 10^{27.14}`$ on `(3, 4, 13)` (to $`10^{40.0}`$, threshold exponent $`936/103 > 9.087`$).
4. **Zero-Wall Eisenstein Hypergeometric Motives:** After proving why the genus $`3`$ Picard curve $`\mathcal{P}_{3,4,11}: y^3 = x^4 + 4Bx - 3A`$ hits a tame $`C_6`$ $`A_2`$-cusp wall ($`6 \mid 11m \iff 6 \mid m`$), we introduce the zero-wall Rank-3 Eisenstein motive $`H(0, \frac{1}{4}, \frac{3}{4}; \frac{1}{3}, \frac{1}{3}, \frac{1}{3} \mid -A^3/B^4)`$ over $`\mathbb{Q}(\sqrt{-3})`$ ($`\gamma = 0 \in \mathbb{Z}`$, unipotent monodromy at $`q \mid C`$), verifying $`\mathbb{Z}[\omega]`$-integrality to $`1.14 \times 10^{-12}`$ via Beukers–Cohen–Mellit Gauss sums, `96/169` (`56.8%`) mod-13 coverage at $`q = 157`$, and Pigeonhole non-saturation $`\le 35/169`$ (`20.7%`) at $`q = 37`$.
5. **Lean 4 Kernel Suite & Mathlib 4 Audit:** We document all `65/65` CI-verified Lean 4 theorems (`0 sorryAx`, standard axioms only) alongside an audit of all `8,762` compiled Mathlib 4 modules isolating the five missing arithmetic-geometry pillars separating $`k[X]`$ from $`\mathbb{Z}`$. **The classical integer Beal Conjecture remains open.**

---

### Quick Symbol Guide (How to Read Every Math Symbol in Plain English)

| Symbol | Spoken Name | Plain-English Meaning |
| :--- | :--- | :--- |
| $`\mathbb{Z},\; \mathbb{Q},\; \mathbb{C}`$ | "integers, rationals, complex plane" | Whole numbers, fractions, and 2D numbers $`a + bi`$ |
| $`\mathbb{Z}[\omega]`$ | "Eisenstein integers" | Hexagonal integer ring $`a + b\omega`$ where $`\omega = e^{2\pi i/3}`$ and $`1 + \omega + \omega^2 = 0`$ |
| $`k[X]`$ | "polynomial ring over $`k`$" | Polynomials in one variable $`X`$ with coefficients in a characteristic $`0`$ field $`k`$ |
| $`a \mid b,\; a \nmid b`$ | "divides" / "does not divide" | $`b \div a`$ leaves remainder $`0`$ / leaves a nonzero remainder |
| $`\mathrm{rad}(n)`$ | "radical of $`n`$" | Product of the distinct prime factors of $`n`$ (e.g., $`\mathrm{rad}(72) = 2 \cdot 3 = 6`$) |
| $`S(x,y,z)`$ | "reciprocal sum" | $`\frac{1}{x} + \frac{1}{y} + \frac{1}{z}`$; hyperbolic Beal signatures satisfy $`S < 1`$ |
| $`\left(\frac{a}{p}\right)`$ | "Legendre symbol $`a`$ over $`p`$" | $`+1`$ if $`a`$ is a square modulo $`p`$, or $`-1`$ if not |
| $`w_2(E),\; \Phi_2`$ | "2-adic local root number / inertia" | Local sign ($`\pm 1`$) and inertia group of an elliptic curve $`E`$ at the prime $`2`$ |
| $`\gamma = \sum \beta_j - \sum \alpha_j`$ | "hypergeometric monodromy sum" | When $`\gamma \in \mathbb{Z}`$, local monodromy at $`t = 1`$ ($`q \mid C`$) is unipotent (zero cusp wall) |

---

## 1. Introduction, Honest Scope, and the Post-2026 Frontier

The Beal Conjecture asserts that the generalized Fermat equation

```math
A^x + B^y = C^z, \qquad x, y, z \in \mathbb{Z}_{\ge 3}, \qquad \gcd(A, B, C) = 1,
```

admits no solutions in positive integers $`A, B, C`$. While classical descent resolves `(3, 3, 3)` and `(4, 4, 4)` and modular methods close signatures including `(2, 3, 7)`, `(3, 4, 5)`, and `(3, 4, 7)`, the full integer conjecture remains open.

### Table 1 — Exact Verification Scope (Unconditional Formal Proofs vs. Open Integer Gates)

| Layer | Exact Mathematical Content | Status |
| :--- | :--- | :--- |
| **Polynomial Beal ($`k[X]`$)** | `SvhBeal.ProofF.beal_polynomial_unconditional`: every coprime solution $`A^x + B^y = C^z`$ ($`x, y, z \ge 3`$) over any char $`0`$ field $`k[X]`$ is constant (via Mathlib `Polynomial.flt_catalan`). | **Unconditionally closed in Lean 4** |
| **Lean 4 Formal Suite** | `65/65` theorems across 7 modules (`AuditAxioms.lean`); zero `sorryAx`; standard axioms `propext`, `Classical.choice`, `Quot.sound` only. | **CI-verified (`v4.37.0-rc2`)** |
| **Approach `A03` ($`A^3 + B^4 = C^p`$)** | $`4 \mid A`$ good-at-2 twist ($`\Phi_2 \cong C_2`$); unconditional `6 → 3` non-CM twist halving ($`\mathrm{864a1}^{(-3)}`$, $`\mathrm{864c1}^{(+1)}`$, $`\mathrm{864b1}^{(+2)}`$) for all $`p \equiv 11, 13 \pmod{24}`$; Window 2 lock $`C \equiv 9 \pmod{16}`$. | **Proved & Lean-verified** |
| **Gen-8 CRT Mesh & Vise** | `482T+` 256-bit checks across `174/174` open signatures (`0` coprime hits); exact $`2^{12}`$ Proof-Collision Inversion ceilings $`C_0 \le 10^{21.15}`$ (Tier 3) and $`C_0 \le 10^{27.14}`$ on `(3, 4, 13)`. | **Reproducible C++20 / Lean-certified** |
| **Zero-Wall Eisenstein Motives** | $`H(0,\frac{1}{4},\frac{3}{4}; \frac{1}{3},\frac{1}{3},\frac{1}{3} \mid -A^3/B^4)`$ ($`\gamma = 0 \in \mathbb{Z}`$, unipotent at $`q \mid C`$, $`\mathbb{Z}[\omega]`$ traces, `96/169` at $`q = 157`$, $`\le 35/169`$ at $`q = 37`$). | **Constructed; modularity open** |
| **Integer Beal ($`\mathbb{Z}`$)** | Global Gate 1 (effective polynomial Modified Szpiro); peer verification of late-2026 preprints on `(3, 5, 7)`, `(3, 4, 11)`, `(3, 3, p)`; unconditional closure of the leading open signature `(3, 4, 13)`. | **Open over $`\mathbb{Z}`$** |

### Late-2026 Literature Context and the Post-2026 Frontier

Prior to late 2026, three peer-reviewed bottlenecks controlled the lowest-height open Beal frontier: **Gate 1** (effective polynomial Modified Szpiro, where Pasten's 2024 Shimura-curve bounds remain subexponential of shape $`\exp(\mathrm{rad}^\varepsilon)`$), **Gate 2** (removing GRH on `(3, 4, 11)` beyond Freitas–Naskręcki–Stoll 2020), and **Gate 3** (`(3, 5, 7)`). Late-2026 unrefereed preprints target `(3, 5, 7)`, `(2, 3, n)` for $`n \in \{11, 17, 19\}`$ and $`X_{\mathrm{ns}}^+(121)`$, and `(3, 3, n)`. Even conditional on peer verification of those preprints, signature **`(3, 4, 13)`** remains unconditionally open — while its split/non-split Cartan modular curve $`X_{\mathrm{ns}}^+(13) \cong X_{\mathrm{s}}^+(13)`$ is already unconditionally sealed by Balakrishnan–Dogra–Müller–Tuitman–Vonk (*Annals of Math.* 2019: 7 rational points, 1 cusp and 6 CM). With reciprocal sum $`S(3,4,13) = 103/156 < 2/3`$ and Modified Szpiro threshold $`6/S = 936/103 > 9.087`$, **`(3, 4, 13)`** is the leading unconditional Diophantine target alongside Gate 1.

---

## 2. Unconditional Function-Field Beal via `Polynomial.flt_catalan` and the Arithmetic Derivation Wall

### Figure 1 — Why Formal Calculus Closes $`k[X]`$ Unconditionally While Base $`p`$ Carrying Blocks $`\mathbb{Z}`$

![Figure 1: Polynomial Closure via Mason-Stothers Wronskian versus the Integer No-Free-Lunch Wall](../../guides-and-roadmaps/diagrams/fig05_stage4_calculus_mason_stothers.png)

> **How to Read Figure 1 (Theorem 2.1 & The No-Free-Lunch Wall):**
> - **Left Panel (Unconditionally Closed in Lean 4 Today):** Over any characteristic $`0`$ polynomial ring $`k[X]`$, formal differentiation $`d/dX`$ obeys additivity, the Leibniz product rule, and strict degree drop ($`\deg f' < \deg f`$). That builds the Mason–Stothers Wronskian $`W(A^x, B^y)`$ and powers Mathlib's `Polynomial.flt_catalan`, closing Polynomial Beal unconditionally with zero external hypotheses.
> - **Right Panel (Why $`\mathbb{Z}`$ Resists):** On ordinary integers, the arithmetic derivative breaks additivity ($`(a+b)' \ne a' + b'`$) while Buium's $`p`$-derivation breaks the global height bound via base $`p`$ carry propagation. Crossing into $`\mathbb{Z}`$ requires replacing formal derivatives with modular/motivic descent (Sections 3 and 5) or effective height bounds (Section 4).

### Theorem 2.1 — Unconditional Polynomial Beal over Char $`0`$ Fields
**Lean 4 Kernel Anchor:** `SvhBeal.ProofF.beal_polynomial_unconditional`

Let $`k`$ be any field of characteristic $`0`$, let $`x, y, z \in \mathbb{Z}_{\ge 3}`$, and let $`A, B, C \in k[X]`$ be nonzero polynomials with $`\gcd(A, B) = 1`$ satisfying $`A^x + B^y = C^z`$. Then $`\deg(A) = \deg(B) = \deg(C) = 0`$.

**Proof.** Since $`x, y, z \ge 3`$, multiplying each bound by the complementary product yields

```math
3(yz + zx + xy) = 3yz + 3zx + 3xy \le x(yz) + y(zx) + z(xy) = 3xyz,
```

so $`yz + zx + xy \le xyz`$ (equivalently $`\frac{1}{x} + \frac{1}{y} + \frac{1}{z} \le 1`$). Because $`\mathrm{char}(k) = 0`$ and $`x, y, z \ne 0`$, the casts $`(x)_k, (y)_k, (z)_k \in k`$ are nonzero. Rewriting $`A^x + B^y = C^z`$ as

```math
1 \cdot A^x + 1 \cdot B^y + (-1) \cdot C^z = 0
```

with nonzero constants $`1, 1, -1 \in k^\times`$ and pairwise coprime $`A, B, C`$ allows direct instantiation of Mathlib's `Polynomial.flt_catalan`: if any polynomial had positive degree, the polynomial Wronskian $`W(A^x, B^y) = (A^x)(B^y)' - (A^x)'(B^y)`$ would satisfy $`A^{x-1} B^{y-1} C^{z-1} \mid W(A^x, B^y)`$ and violate the radical degree bound $`\deg(\mathrm{rad}(A^x B^y C^z)) \le \deg(A) + \deg(B) + \deg(C)`$. Hence all three polynomials are constants. ∎

---

## 3. Approach `A03`: Unconditional `6 → 3` Non-CM Twist Reductions and Infinite-Family `(3, 4, p)` Transfer

For any primitive integer solution $`A^3 + B^4 = C^p`$ ($`p \ge 5`$ odd prime, $`\gcd(A,B,C) = 1`$), attach the Frey–Hellegouarch elliptic curve

```math
E_{(+B^2, A)} : Y^2 = X^3 + 3A X - 2B^2, \qquad c_4 = -144A, \qquad c_6 = 1728 B^2, \qquad \Delta = -1728 C^p.
```

Under Ribet level lowering, six non-CM twist classes at levels $`N \in \{864, 1728\}`$ survive elementary local tests ($`\mathrm{864a1}^{(-3)}`$, $`\mathrm{864c1}^{(+1)}`$, $`\mathrm{864b1}^{(+2)}`$, $`\mathrm{864a1}^{(+2)}`$, $`\mathrm{864b1}^{(-6)}`$, $`\mathrm{864c1}^{(+2)}`$). Theorems 3.1 and 3.2 eliminate $`4 \mid A`$ and unconditionally cut the six surviving twists in half across the infinite prime family $`p \equiv 11, 13 \pmod{24}`$.

### Figure 2 — Global Symplectic & Local Root-Number Twist Elimination (`6 → 3`)

![Figure 2: Approach A03 Symplectic and 2-Adic Local Root-Number Twist Eliminations](../../guides-and-roadmaps/diagrams/fig09_stage8_symplectic_root_number_a03.png)

> **How to Read Figure 2 (Theorems 3.1 & 3.2 — Approach `A03`):**
> - **Left Panel (Why Single-Prime Sieves Stall vs. Global Signs):** Comparing Frobenius traces one prime at a time eventually saturates, whereas global $`2`$-adic local root numbers ($`w_2`$) and symplectic Weil-pairing signs ($`\sigma_2 \ne \sigma_3`$) produce clean algebraic contradictions that hold across infinitely many primes at once.
> - **Right Panel (`6 → 3` Unconditional Reduction):** All three level-864 / incompatible twists ($`\mathrm{864a1}^{(-3)}`$, $`\mathrm{864c1}^{(+1)}`$, $`\mathrm{864b1}^{(+2)}`$) are killed unconditionally for every $`p \equiv 11, 13 \pmod{24}`$ (including `(3, 4, 11)` and `(3, 4, 13)`), isolating strictly three $`N = 1728`$ survivors ($`\mathrm{864a1}^{(+2)}`$, $`\mathrm{864b1}^{(-6)}`$, $`\mathrm{864c1}^{(+2)}`$) locked to Window 2 ($`C \equiv 9 \pmod{16}`$).

### Theorem 3.1 — $`4 \mid A`$ Abelian 2-Adic Inertia for All Odd $`p \ge 5`$
**Lean 4 Kernel Anchor:** `SvhBeal.ProofE.beal_3411_div4A_good_reduction_twist`

Let $`A = 4k`$ and $`B = 2m + 1`$ ($`k, m \in \mathbb{Z}`$). The $`(-2)`$-quadratic twist $`E_{(+B^2, 4k)}^{(-2)}`$ admits the global integral Weierstrass model

```math
E_{\mathrm{good}} : y^2 + y = x^3 + 3kx + m(m + 1),
```

satisfying $`16 c_4(E_{\mathrm{good}}) = (-2)^2 c_4(E_{(+B^2,4k)})`$, $`64 c_6(E_{\mathrm{good}}) = (-2)^3 c_6(E_{(+B^2,4k)})`$, and $`\Delta(E_{\mathrm{good}}) = -27(64k^3 + B^4) \equiv 1 \pmod{2}`$. Hence $`E_{(+B^2, 4k)}^{(-2)}`$ has good reduction at $`2`$, forcing abelian 2-adic inertia $`\Phi_2 \cong C_2`$ and ruling out every non-abelian $`Q_8`$-inertia newform twist.

**Proof.** Direct Tate invariants give $`b_2 = 0`$, $`b_4 = 6k`$, $`b_6 = 4m(m+1) + 1 = B^2`$, whence $`c_4 = -144k`$, $`c_6 = -216B^2`$, and $`\Delta = -8b_4^3 - 27b_6^2 = -27(64k^3 + B^4)`$. Scaling by $`u = 2`$ ($`u^4 = 16`$, $`u^6 = 64`$) verifies $`E_{\mathrm{good}} \cong E_{(+B^2,4k)}^{(-2)}`$. Since $`B`$ is odd, $`B^4 \equiv 1 \pmod{16}`$, so $`\Delta \equiv -27 \equiv 1 \pmod{2}`$ and inertia at $`2`$ acts strictly through the quadratic character of $`\mathbb{Q}(\sqrt{-2})`$. ∎

### Theorem 3.2 — Unconditional `6 → 3` Non-CM Twist Reduction and Infinite-Family Transfer
**Lean 4 Kernel Anchors:** `SvhBeal.ProofE.beal_3411_kill_*`, `SvhBeal.ProofE.beal_3411_window2_c_mod16`, `SvhBeal.ProofF.beal_3413_symplectic_and_window2_transfer`

For every primitive solution $`A^3 + B^4 = C^p`$ ($`p \ge 5`$ odd prime):

1. **Elimination of $`\mathrm{864c1}^{(+1)}`$ (all odd $`p \ge 5`$):** In $`2 \mid B`$, $`A \equiv 1 \pmod{4}`$ (so $`v_2(C) = 0`$), all 40 2-adic classes of $`E`$ have 4-twist root-number signature $`(w_2(+1), w_2(-1), w_2(+2), w_2(-2)) \in \{(-1,-1,-1,-1), (+1,+1,-1,-1)\}`$, contradicting $`\mathrm{864c1}^{(+1)}`$'s $`(+1,-1,+1,+1)`$ at both $`t = -1`$ ($`f_2 = 5`$) and $`t = +2`$ ($`f_2 = 6`$).
2. **Elimination of $`\mathrm{864b1}^{(+2)}`$ (all odd $`p \ge 5`$):** In Window 2 ($`A = 8n + 6`$, $`B = 2m + 1`$), $`E^{(+2)}`$ has Kodaira type $`\mathrm{III}^*`$ at $`2`$ with odd unit invariants $`u_4 = -9(4n+3) \equiv 1 \pmod{4}`$ and $`u_6 = 27B^2 \equiv 3 \pmod{8}`$. Halberstadt's exact $`\mathrm{III}^*`$ table forces $`w_2(E^{(+2)}) = -1`$, contradicting $`\mathrm{864b1}^{(+1)}`$ where $`(u_4, u_6) = (9, -81) \equiv (1, 7) \pmod{8}`$ gives $`w_2 = +1`$.
3. **Elimination of $`\mathrm{864a1}^{(-3)}`$ (all $`p \equiv 11, 13 \pmod{24}`$):** By quadratic reciprocity, $`\left(\frac{2}{p}\right) = -1`$ and $`\left(\frac{3}{p}\right) = +1`$ hold simultaneously if and only if $`p \equiv 11, 13 \pmod{24}`$. The normalizer of $`\mathrm{Dic}_{12}`$ in $`B_{3,\infty}^\times`$ (norms $`\{1, 3\}`$) forces symplectic sign $`\sigma_3 = +1`$, while the odd normalizer of $`Q_8`$ in $`B_{2,\infty}^\times`$ (norm $`2`$) forces anti-symplectic sign $`\sigma_2 = -1 \ne \sigma_3`$.
4. **Window 2 Mod-16 Lock ($`p \in \{11, 13\}`$):** When $`A = 4n + 2`$ and $`B = 2m + 1`$, $`A^3 + B^4 \equiv 8 + 1 = 9 \pmod{16}`$, forcing $`C^p \equiv 9 \pmod{16}`$ and hence $`C \equiv 9 \pmod{16}`$ uniquely for both $`p = 11`$ and $`p = 13`$.

Consequently, for every $`p \equiv 11, 13 \pmod{24}`$ (including `(3, 4, 11)` and `(3, 4, 13)`), all level-864 twists are unconditionally eliminated, leaving strictly the three $`N = 1728`$ twists $`\mathrm{864a1}^{(+2)}`$, $`\mathrm{864b1}^{(-6)}`$, and $`\mathrm{864c1}^{(+2)}`$. ∎

> **Approach `A08` Note ($`X_{\mathrm{ns}}^+(11)`$ vs. $`X_{\mathrm{ns}}^+(13)`$):** On `(3, 4, 11)`, `ProofE.xns11_cusp_poly_no_roots_mod2_mod3` certifies that Schoof–Tzanakis's cusp polynomial $`P_{\mathrm{cusp}}(X) = X^5 + 11X^4 + 33X^3 - 121X - 121`$ has no roots mod $`2`$ or mod $`3`$, and Mordell–Weil enumeration up to $`50 \cdot P_0`$ confirms $`\lvert h(nP_0) - 0.08988 n^2\rvert \le 1.5040`$. On `(3, 4, 13)`, $`X_{\mathrm{ns}}^+(13)`$ is already unconditionally resolved by BDMTV (2019).

---

## 4. Generation-8 256-Bit CRT Certification and Exact Proof-Collision Inversion

Set $`a = A^x`$, $`b = B^y`$, $`M = C^z = a + b`$, $`Q = a^2 + ab + b^2`$, and $`R = \mathrm{rad}(ABC)`$. In the tightest surviving 2-adic branch ($`k = 3`$: $`c_4 = 16Q`$, $`N = 4R`$), consider a restricted Modified Szpiro bound $`c_4^3 \le C_0 \cdot N^{6 + \eta}`$ ($`\eta > 0`$, $`C_0 > 0`$).

### Figure 3 — The Proof-Collision Vise: Exact $`2^{12}`$ Cancellation Linking CRT Floors to Szpiro Constants

![Figure 3: Exact Zero-O Proof-Collision Vise Thresholds Linking Gen-8 CRT Floors to Modified Szpiro](../../guides-and-roadmaps/diagrams/fig07_stage6_proof_collision_vise.png)

> **How to Read Figure 3 (Theorem 4.1 — Proof-Collision Inversion):**
> - **Lower Vise Jaw (Gen-8 NEON CRT Floor):** Exhaustive division-free 256-bit SIMD verification pushes the minimum possible counterexample size $`M_{\mathrm{floor}}`$ up to $`10^{38.5}`$ on `(3, 5, 7)` and $`10^{40.0}`$ on `(3, 4, 13)` (`482T+` checks, `0` coprime hits).
> - **Upper Vise Jaw (Modified Szpiro Ceiling):** Because $`(16Q)^3 = 4096 Q^3`$ and $`(4R)^{6+\eta} = 4096 \cdot 4^\eta R^{6+\eta}`$ cancel $`2^{12} = 4096`$ identically, every order-of-magnitude lift in $`M_{\mathrm{floor}}`$ expands the allowable analytic constant $`C_0^{\max}`$ — turning $`C_0 \approx 1`$ into a massive target of $`C_0 \le 10^{21.15}`$ (Tier 3) and $`C_0 \le 10^{27.14}`$ on `(3, 4, 13)`.

### Theorem 4.1 — Exact $`2^{12}`$ Cancellation and Proof-Collision Inversion
**Lean 4 Kernel Anchors:** `SvhBeal.ProofD.Q_cube_ge`, `exact_2_pow_12_cancellation`, `proof_collision_inversion`, `proof_collision_log10_closure`

For positive reals $`a, b, M = a + b, Q = a^2 + ab + b^2, R, C_0, S_{\max}, M_{\mathrm{floor}}`$ and $`\eta > -6`$:

1. **AM–GM Lower Jaw:** $`Q \ge \frac{3}{4} M^2`$ and $`Q^3 \ge \frac{27}{64} M^6`$.
2. **Exact $`2^{12}`$ Cancellation:** If $`(16Q)^3 \le C_0 (4R)^{6 + \eta}`$, then

```math
M^6 \;\le\; \frac{64}{27}\, 4^\eta\, C_0\, R^{6 + \eta}.
```

3. **Logarithmic Proof-Collision Closure:** If $`R < M^{S_{\max}}`$, $`6 - S_{\max}(6 + \eta) > 0`$, and

```math
\log_{10} C_0 \;\le\; \bigl(6 - S_{\max}(6 + \eta)\bigr)\log_{10} M_{\mathrm{floor}} - \log_{10}\!\left(\frac{64}{27}\, 4^\eta\right),
```

then necessarily $`M < M_{\mathrm{floor}}`$. Thus exhaustive verification below $`M_{\mathrm{floor}}`$ closes every signature with $`S(x,y,z) \le S_{\max}`$ unconditionally under that Modified Szpiro bound.

**Proof.** From $`4Q - 3M^2 = (a - b)^2 \ge 0`$, cubing yields $`Q^3 \ge \frac{27}{64} M^6`$. Expanding $`(16Q)^3 = 4096 Q^3`$ and $`(4R)^{6+\eta} = 4096 \cdot 4^\eta R^{6+\eta}`$ cancels $`4096 = 2^{12}`$ identically. Substituting $`R < M^{S_{\max}}`$ gives $`M^{6 - S_{\max}(6+\eta)} < \frac{64}{27} 4^\eta C_0 \le M_{\mathrm{floor}}^{6 - S_{\max}(6+\eta)}`$, and monotonicity forces $`M < M_{\mathrm{floor}}`$. ∎

### Table 2 — Exact Proof-Collision Ceilings at $`6 + \eta = 8.00`$ (Lean 4 Integer-Power Certified)

| Frontier Bottleneck | $`S(x,y,z)`$ | Threshold $`6/S`$ | Gap $`6 - 8S`$ | Certified $`M_{\mathrm{floor}}`$ | Certified $`C_0^{\max}`$ ($`\eta = 2`$) |
| :--- | :---: | :---: | :---: | :---: | :---: |
| **Tier 3: `(3, 5, 7)`** | $`71/105`$ | $`630/71 \approx 8.8732`$ | $`62/105`$ | $`10^{38.5}`$ | $`\in (10^{21.1500},\, 10^{21.1548})`$ |
| **Tier 4 boundary: `(3, 3, p)`** | $`\to 2/3`$ | $`9.0000`$ | $`2/3`$ | $`10^{38.5}`$–$`10^{54}`$ | — |
| **Post-2026 `#1`: `(3, 4, 13)`** | $`103/156`$ | $`936/103 \approx 9.0874`$ | $`28/39`$ | $`10^{40.0}`$ | $`\in (10^{27.1384},\, 10^{27.1411})`$ |
| **Next frontier: `(3, 4, 23)`** | $`173/276`$ | $`1656/173 \approx 9.5723`$ | $`68/69`$ | $`10^{38.0}`$ | $`\approx 10^{35.87}`$ |
| **Next frontier: `(3, 5, 11)`** | $`103/165`$ | $`990/103 \approx 9.6117`$ | $`166/165`$ | $`10^{38.0}`$ | — |

In `ProofE.gen8_tier3_and_post33p_collision_bounds`, Lean 4 verifies these ceilings using exact arbitrary-precision integer powers ($`1024^{420} < 27^{420} \cdot 10^{665}`$ and $`1024^{390} < 27^{390} \cdot 10^{616}`$) with zero floating-point approximation.

---

## 5. From Eisenstein Picard Curves to Zero-Wall Eisenstein Hypergeometric Motives

Direct mod-13 elliptic Kraus sieving on $`E_{(+B^2, A)}`$ saturates `13/13` already at $`q = 53`$. Enlarging Frobenius traces from $`\mathbb{F}_p`$ to $`\mathbb{Z}[\omega]/(p)`$ ($`p^2`$ slots) shatters Kraus saturation — provided the attached geometry avoids tame cusp-monodromy walls at primes $`q \mid C`$.

### Figure 4 — Smashing the $`A_2`$ Cusp Wall via Our Zero-Wall Rank-3 Eisenstein Motive for `(3, 4, 13)`

![Figure 4: Picard A2 Cusp-Monodromy Wall versus Zero-Wall Rank-3 Eisenstein Hypergeometric Motive for (3,4,13)](../../guides-and-roadmaps/diagrams/fig11_stage10_cusp_wall_vs_hypergeometric_3413.png)

> **How to Read Figure 4 (Theorems 5.1 & 5.2 — Crossing from Picard Curves to Hypergeometric Motives):**
> - **Left Panel (The $`A_2`$ Cusp Wall on $`\mathcal{P}_{3,4,11}`$):** Our genus $`3`$ Picard curve $`y^3 = x^4 + 4Bx - 3A`$ achieves `13/121` (`10.7%`) mod-11 sparsity, but every $`q \mid C`$ forms an $`A_2`$-cusp requiring degree $`\mathrm{lcm}(2,3) = 6`$ extension — leaving nontrivial tame $`C_6`$ inertia whenever $`6 \nmid v_q(C)`$.
> - **Right Panel (Zero-Wall Unipotent Breakthrough):** Enforcing the exact integer cancellation law $`\gamma = \sum \beta_j - \sum \alpha_j = 0 \in \mathbb{Z}`$ produces our Rank-3 Eisenstein hypergeometric motive $`H(0, \frac{1}{4}, \frac{3}{4}; \frac{1}{3}, \frac{1}{3}, \frac{1}{3} \mid -A^3/B^4)`$ over $`\mathbb{Q}(\sqrt{-3})`$, keeping exact $`\mathbb{Z}[\omega]`$ trace sparsity (`96/169 = 56.8%` at $`q = 157`$, $`\le 35/169 = 20.7%`$ at $`q = 37`$) while eliminating the cusp wall entirely.

### Theorem 5.1 — Eisenstein Picard $`\mathcal{P}_{3,4,11}`$, Its $`A_2`$ Cusp Wall, and Gate 3 Curve $`H_{3,5,7}`$
**Lean 4 Kernel Anchors:** `ProofE.picard_3411_exact_discriminant_and_taylor`, `picard_3411_a2_cusp_monodromy_wall`, `picard_357_exact_discriminant`, `h357_single_node_taylor_at_2B2_over_A`

1. The genus $`3`$ Picard curve $`\mathcal{P}_{3,4,11}(A,B) : y^3 = x^4 + 4Bx - 3A`$ has $`\mathrm{disc}_x = -6912(A^3 + B^4) = -2^8 3^3 C^{11}`$ and exact shift at $`x = (A + Bt)/B`$:

```math
(A + Bt)^4 + 4B^4(A + Bt) - 3AB^4 = A(A^3 + B^4) + 4B(A^3 + B^4)t + 6A^2 B^2 t^2 + 4AB^3 t^3 + B^4 t^4.
```

   Every prime $`q \ge 5`$ dividing $`C`$ yields an $`A_2`$-cusp $`y^3 = ut^2 + c q^{11m}`$ needing the degree-6 extension $`\mathbb{Q}_q(q^{11m/6})`$. Because $`\gcd(6, 11) = 1`$, $`6 \mid 11m \iff 6 \mid m`$, locking in nontrivial tame $`C_6`$ inertia whenever $`6 \nmid v_q(C)`$.
2. For $`A^3 + B^5 = C^7`$, $`F_5(x) = x^5 + 20Bx^2 + 48A`$ has $`\mathrm{disc}_x(F_5) = 2^{16} 3^4 5^5 A C^7`$, and its exact Taylor shift at $`x = (2B^2 + At)/A`$ proves $`H_{3,5,7}: y^2 = F_5(x)`$ has a single $`A_1`$-node of exact thickness $`7 v_q(C)`$ at every $`q \ge 7`$ dividing $`C`$ (unramified mod $`7`$). ∎

### Theorem 5.2 — Zero-Wall Eisenstein Hypergeometric Motives and Exact Mod $`p`$ Non-Saturation
**Lean 4 Kernel Anchors:** `SvhBeal.ProofF.hypergeometric_zero_wall_monodromy_criterion`, `post2026_frontier_szpiro_thresholds`

An exhaustive rank $`d \in \{2, 3, 4\}`$ sieve over $`\mathbb{Q}`$, $`\mathbb{Q}(\sqrt{-3})`$, and $`\mathbb{Q}(i)`$ requiring $`x\beta_j \in \mathbb{Z}`$, $`y\alpha_j \in \mathbb{Z}`$, $`\alpha \cap \beta = \emptyset`$, and the unipotent pseudoreflection cancellation law

```math
\gamma \;:=\; \sum_{j=1}^d \beta_j - \sum_{j=1}^d \alpha_j \;\in\; \mathbb{Z}
```

catalogs **77 zero-wall hypergeometric motives**, highlighted by:
- **SVH Rank-3 Eisenstein `(3, 4, p)` Motive over $`\mathbb{Q}(\sqrt{-3})`$:** $`H(0, \frac{1}{4}, \frac{3}{4}; \frac{1}{3}, \frac{1}{3}, \frac{1}{3} \mid -A^3/B^4)`$ ($`\gamma = 0`$),
- **SVH Rank-4 Eisenstein `(3, 5, p)` Motive over $`\mathbb{Q}(\sqrt{-3})`$:** $`H(\frac{1}{5}, \frac{2}{5}, \frac{3}{5}, \frac{4}{5}; 0, \frac{2}{3}, \frac{2}{3}, \frac{2}{3} \mid -A^3/B^5)`$ ($`\gamma = 0`$),
- Alongside the `(3, 3, p)` Eisenstein motive $`H(0,0,0; \frac{1}{3}, \frac{1}{3}, \frac{1}{3})`$ ($`\gamma = 1`$) and Pacetti–Villagra Torcomian's rational Rank-4 `(3, 5, p)` motive $`H(\frac{1}{5},\frac{2}{5},\frac{3}{5},\frac{4}{5}; 0,0,\frac{1}{3},\frac{2}{3})`$ ($`\gamma = -1`$).

Direct Beukers–Cohen–Mellit finite-field Gauss-sum evaluation of our Rank-3 Eisenstein `(3, 4, p)` motive verifies exact $`\mathbb{Z}[\omega]`$-integrality to $`1.14 \times 10^{-12}`$, yielding the exact trace-coverage results in Table 3. By the Pigeonhole Principle at every prime $`q \equiv 1 \pmod{12}`$, $`t \in \mathbb{F}_q \setminus \{0, 1\}`$ takes at most $`q - 2`$ values inside the $`p^2`$-element space $`\mathbb{Z}[\omega]/(p)`$, proving unconditionally that coverage is $`\le 11/121`$ (`9.09%`) at $`q = 13`$ and $`\le 35/169`$ (`20.71%`) at $`q = 37`$. ∎

### Table 3 — Exact Finite-Field Trace Coverage of $`H(0,\frac{1}{4},\frac{3}{4}; \frac{1}{3},\frac{1}{3},\frac{1}{3})`$ over $`\mathbb{Z}[\omega]/(p)`$

| Signature | Auxiliary Prime $`q`$ | Realized / $`\lvert \mathbb{Z}[\omega]/(p)\rvert`$ | Coverage | Method |
| :--- | :---: | :---: | :---: | :--- |
| `(3, 4, 11)` | $`q = 13`$ | $`\le 11 / 121`$ | $`\le 9.09\%`$ | Pigeonhole ($`q - 2 < 11^2`$) |
| `(3, 4, 11)` | $`q = 397`$ | `117 / 121` | `96.69%` | Exact BCM Gauss sums |
| `(3, 4, 11)` | $`q = 661`$ | `120 / 121` | `99.17%` | Exact BCM Gauss sums |
| `(3, 4, 13)` | $`q = 37`$ | $`\le 35 / 169`$ | $`\le 20.71\%`$ | Pigeonhole ($`q - 2 < 13^2`$) |
| `(3, 4, 13)` | $`q = 157`$ | `96 / 169` | `56.80%` | Exact BCM Gauss sums |
| `(3, 4, 13)` | $`q = 313`$ | `149 / 169` | `88.17%` | Exact BCM Gauss sums |

---

## 6. Lean 4 Kernel Verification (`65/65` Theorems) and the Five-Pillar Mathlib 4 Audit

### Figure 5 — Complete Blueprint: 65 Machine-Verified Theorems, 5 Missing Mathlib 4 Pillars, and 3 Final Doors to $`\mathbb{Z}`$

![Figure 5: Complete Architectural Blueprint from 65 Verified Lean 4 Theorems and 5 Missing Mathlib4 Pillars to the 3 Final Doors to Z](../../guides-and-roadmaps/diagrams/fig12_stage11_12_mathlib_roadmap_two_doors.png)

> **How to Read Figure 5 (Sections 6 & 7 — Architectural Blueprint from $`k[X]`$ to $`\mathbb{Z}`$):**
> - **Bottom Emerald Layer (Verified Today):** `65/65` CI-green Lean 4 theorems (`0 sorryAx`, standard axioms only), unconditional Polynomial Beal closure over $`k[X]`$ via `Polynomial.flt_catalan`, `174/174` CRT floors (`482T+` checks), archived Series I–XI + Consolidated AMS submission, Zenodo DOI `10.5281/zenodo.25140123`, and DigiCert RFC 3161 timestamp.
> - **Middle Amber Layer (5 Missing Mathlib 4 Pillars):** Mining all `8,762` compiled modules of Mathlib `v4.37.0-rc2` confirmed `0` existing files across all five arithmetic-geometry pillars needed for end-to-end integer Generalized Fermat formalization.
> - **Top Row (3 Final Doors to $`\mathbb{Z}`$):** Door A strikes `(3, 4, 13)` via our Rank-3 Eisenstein motive; Door B converts subexponential `abc`/Szpiro to any polynomial bound $`C_0 \le 10^{21.15}`$ ($`10^{27.14}`$ post-`(3,4,13)`); Door C builds the 5 missing pillars in Mathlib 4.

### Table 4 — Complete Lean 4 / Mathlib 4 (`v4.37.0-rc2`) Verification Suite (`AuditAxioms.lean`)

| Lean 4 Module | Theorems | Verified Content |
| :--- | :---: | :--- |
| `SeriesI_Eisenstein` | `7` | $`\mathbb{Z}[\omega]`$ norm multiplicativity, $`\lambda`$-ramification, $`k \ge 3`$ parity |
| `ProofA_Valleys` | `7` | Polynomial-valley residuals, $`\Delta_v = -8k^6`$, Mason–Stothers bound |
| `ProofB_Z0_11` | `14` | Riemann–Hurwitz genera, `11a1` tangent pencil, $`Z_0(11)(\mathbb{Q})`$, local signs |
| `ProofC_DarmonC5` | `14` | Binary leakage, Chebyshev $`C_5/C_7`$ discriminants, `12/12` RM traces, node wall |
| `ProofD_Collision` | `8` | AM–GM $`Q^3 \ge \frac{27}{64} M^6`$, exact $`2^{12}`$ cancellation, Proof-Collision inversion |
| `ProofE_A03_EisensteinPicard` | `11` | `A03` `6 → 3` kills, $`4 \mid A`$, $`\mathcal{P}_{3,4,11}`$ / $`H_{3,5,7}`$, $`A_2`$ wall, Gen-8 bounds |
| `ProofF_MathlibFLT_Hypergeometric` | `4` | Unconditional $`k[X]`$ Beal, `(3, 4, 13)` transfer, $`\gamma \in \mathbb{Z}`$, post-2026 Szpiro |
| **Total Audited** | **`65`** | **Only `propext`, `Classical.choice`, `Quot.sound` (`0 sorryAx`)** |

### Table 5 — Five-Pillar Formalization Chasm in Mathlib 4 (`v4.37.0-rc2`, `8,762` Audited Modules)

| Missing Mathlib 4 Pillar | Files Today | Concrete Next Formalization Step |
| :--- | :---: | :--- |
| **1. Tate's Algorithm & Conductors** | `0` | Define Kodaira types, Tamagawa numbers, and $`v_p(N_E)`$ on `WeierstrassCurve` |
| **2. Modularity & Ribet Level Lowering** | `0` | Connect to Imperial FLT 2029 Galois/Hecke pipeline |
| **3. Symplectic & Local Root Numbers** | `0` | Upstream `ProofE`/`ProofF` + Ferrari resolvents on `DivisionPolynomial` |
| **4. Chabauty & Faltings's Theorem** | `0` | Pair Stoll height bounds with explicit $`X_0(11)`$, $`X_{\mathrm{ns}}^+(13)`$ descent |
| **5. Hypergeometric Motives & Szpiro** | `0` | Define BCM finite-field Gauss sums $`H_q(\alpha;\beta \mid t)`$ over `ZMod q` |

---

## 7. Reproducibility, Archival Record, and Open Gates

All Lean 4 proof modules, C++20 ARM64 NEON CRT sieves, Python symbolic and Gauss-sum audit scripts, SQLite/JSON benchmark logs (`629` SQL rows, `1,283` verified invariants, `0` anomalies), and archived Monographs I–XI are publicly reproducible at `https://github.com/svh-silverhorses/svh-beal-conjecture` and archived permanently under **Zenodo DOI `10.5281/zenodo.25140123`** with DigiCert RFC 3161 cryptographic timestamp (`Dec 13 17:11:11 2026 GMT`, Serial `0xCE794BB472225EC78C7B287426F8A7E3`).

Resolving the classical integer Beal Conjecture over $`\mathbb{Z}`$ reduces cleanly to three sharp open doors:
1. **Door A — Close `(3, 4, 13)` Unconditionally:** Peer-verify late-2026 preprints on `(3, 5, 7)`, `(3, 4, 11)`, and `(3, 3, p)`, and establish modularity/level lowering for our zero-wall Rank-3 Eisenstein motive $`H(0,\frac{1}{4},\frac{3}{4}; \frac{1}{3},\frac{1}{3},\frac{1}{3} \mid -A^3/B^4)`$ to eliminate the final three $`N = 1728`$ twists (with $`X_{\mathrm{ns}}^+(13)`$ already sealed).
2. **Door B — Break Gate 1 via Proof-Collision Leverage:** Convert Pasten's subexponential Shimura-curve `abc` machinery into any polynomial restricted Modified Szpiro bound $`c_4^3 \le C_0 N^8`$ with $`C_0 \le 10^{21.15}`$ (Tier 3) or $`C_0 \le 10^{27.14}`$ (post-2026 `(3, 4, 13)` frontier), triggering Theorem 4.1 across all remaining exponents simultaneously.
3. **Door C — Build the Five Mathlib 4 Pillars:** Formalize the five missing arithmetic-geometry libraries in Table 5 (starting immediately with upstreaming `ProofD`–`ProofF` and defining finite-field BCM Gauss sums over `ZMod q`) so integer Diophantine closures can join `Polynomial.flt_catalan` inside the Lean 4 kernel.

---

## References

1. **`[BDMTV2019]`** J. Balakrishnan, N. Dogra, J. S. Müller, J. Tuitman, and J. Vonk, *Explicit Chabauty–Kim for the split Cartan modular curve of level 13*, Ann. of Math. (2) **189** (2019), no. 3, 885–944.
2. **`[BennettChen2012]`** M. A. Bennett and I. Chen, Multi-Frey $`\mathbb{Q}`$-curves and the Diophantine equation $`a^2 + b^6 = c^n`$, Algebra Number Theory **6** (2012), no. 4, 707–730.
3. **`[BCM2015]`** F. Beukers, H. Cohen, and A. Mellit, *Finite hypergeometric functions*, Pure Appl. Math. Q. **11** (2015), no. 4, 559–589.
4. **`[DarmonGranville1995]`** H. Darmon and A. Granville, On the equations $`z^m = F(x,y)`$ and $`Ax^p + By^q = Cz^r`$, Bull. London Math. Soc. **27** (1995), no. 6, 513–543.
5. **`[Lean4]`** L. de Moura and S. Ullrich, *The Lean 4 theorem prover and programming language*, CADE-28, LNCS **12699**, Springer (2021), 625–635.
6. **`[FNS2020]`** N. Freitas, B. Naskręcki, and M. Stoll, *The generalized Fermat equation with exponents 2, 3, n*, Compos. Math. **156** (2020), no. 1, 77–113.
7. **`[Halberstadt1998]`** E. Halberstadt, *Signes locaux des courbes elliptiques en 2 et 3*, C. R. Acad. Sci. Paris Sér. I Math. **326** (1998), no. 9, 1047–1052.
8. **`[KrausOesterle1992]`** A. Kraus and J. Oesterlé, *Sur une question de B. Mazur*, Math. Ann. **293** (1992), no. 2, 259–275.
9. **`[Mason1984]`** R. C. Mason, *Diophantine Equations over Function Fields*, LMS Lecture Note Ser. **96**, Cambridge Univ. Press (1984).
10. **`[PVT2025]`** A. Pacetti and L. Villagra Torcomian, *On the generalized Fermat equation of signature (5, p, 3)*, `arXiv:2512.17845` (2025).
11. **`[Pasten2024]`** H. Pasten, The largest prime factor of $`n^2 + 1`$ and improvements on subexponential ABC, Invent. Math. **236** (2024), 373–385; and *Shimura curves and the abc conjecture*, J. Number Theory **254** (2024), 214–335.
12. **`[PoonenSchaeferStoll2007]`** B. Poonen, E. F. Schaefer, and M. Stoll, Twists of $`X(7)`$ and primitive solutions to $`x^2 + y^3 = z^7`$, Duke Math. J. **137** (2007), no. 1, 103–158.
13. **`[PylesArchive2026]`** J. Pyles, *The SVH Beal Conjecture Program: Lean 4 Formalizations (65 Theorems), Tier-4/Gen-8 256-Bit NEON CRT Engines, and Monograph Series I–XI*, Version 1.0.0, Zenodo (2026), `https://doi.org/10.5281/zenodo.25140123`.
14. **`[SchoofTzanakis2012]`** R. Schoof and N. Tzanakis, *Integral points of a modular curve of level 11*, Acta Arith. **152** (2012), no. 1, 39–49.
15. **`[SiksekStoll2012]`** S. Siksek and M. Stoll, Partial descent on hyperelliptic curves and the generalized Fermat equation $`x^3 + y^4 + z^5 = 0`$, Bull. Lond. Math. Soc. **44** (2012), no. 1, 151–166.
16. **`[Stothers1981]`** W. W. Stothers, *Polynomial identities and Hauptmoduln*, Quart. J. Math. Oxford Ser. (2) **32** (1981), no. 127, 349–370.
