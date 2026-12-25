# SVH Beal Conjecture Program — Lean 4 Proofs, C++20/Python Engines & Papers

[![Lean 4 Formal Verification](https://github.com/svh-silverhorses/svh-beal-conjecture/actions/workflows/lean_ci.yml/badge.svg)](https://github.com/svh-silverhorses/svh-beal-conjecture/actions/workflows/lean_ci.yml)
[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25140123.svg)](https://doi.org/10.5281/zenodo.25140123)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)

Formal **Lean 4 + Mathlib** verification modules (**65/65 CI-passing theorems**), reproducible **C++20 / ARM64 NEON** and **Python** computational engines (`482T+` checks), **11 arXiv-ready LaTeX** manuscripts (SVH Monograph Series I–XI), step-by-step **study guides & Mathlib/arXiv roadmaps**, and an offline **9-chamber 3D Proof-Collision & Gate-Breaker interactive visualizer** for the Beal Conjecture:

```math
A^x + B^y = C^z, \qquad x, y, z \ge 3, \qquad \gcd(A, B, C) = 1.
```

<!-- SVH-AUTO-BEAL-STATUS:START -->
> [!IMPORTANT]
> **Most Updated Edition — Where Beal's Conjecture Stands Today (December 25, 2026 · Auto-Synced on Every Push):**
>
> [![Audited SVH Census](https://img.shields.io/badge/dynamic/json?url=https%3A%2F%2Fraw.githubusercontent.com%2Fsvh-silverhorses%2Fsvh-beal-hypergeometric-synthesis%2Fmain%2FBEAL_STATUS_LATEST.json&query=%24.census.summary_badge&label=Audited%20SVH%20Census&color=059669)](https://github.com/svh-silverhorses/svh-beal-hypergeometric-synthesis/blob/main/THEOREM_CENSUS.md)
> [![Beal Szpiro Ceiling](https://img.shields.io/badge/dynamic/json?url=https%3A%2F%2Fraw.githubusercontent.com%2Fsvh-silverhorses%2Fsvh-beal-hypergeometric-synthesis%2Fmain%2FBEAL_STATUS_LATEST.json&query=%24.beal_szpiro_lift.max_ceiling_badge&label=Beal%20Szpiro%20Ceiling&color=1d4ed8)](https://github.com/svh-silverhorses/svh-beal-hypergeometric-synthesis/tree/main/17-USC-102b-Laws-to-Diophantine-Frontiers/01_Weighted_AMGM_Eisenstein_Beal_Szpiro_Boost)
> [![Latest Synthesis Push](https://img.shields.io/badge/dynamic/json?url=https%3A%2F%2Fraw.githubusercontent.com%2Fsvh-silverhorses%2Fsvh-beal-hypergeometric-synthesis%2Fmain%2FBEAL_STATUS_LATEST.json&query=%24.status_badge_label&label=Latest%20Synthesis%20Push&color=6d28d9)](https://github.com/svh-silverhorses/svh-beal-hypergeometric-synthesis/commit/03156eb)
>
> This repository archives the **Foundations Edition** (`65` Lean 4 theorems, Gen-8 ARM64 NEON engines, Monograph Series I–XI, Zenodo DOI [`10.5281/zenodo.25140123`](https://doi.org/10.5281/zenodo.25140123)).
> For the **single most updated, authoritative understanding of where Beal's Conjecture stands right now**, start with the **AMS *Mathematics of Computation* Unified Synthesis & Bridges Package** below and its live companion repository [**`svh-beal-hypergeometric-synthesis`**](https://github.com/svh-silverhorses/svh-beal-hypergeometric-synthesis) (Zenodo DOI [`10.5281/zenodo.25588205`](https://doi.org/10.5281/zenodo.25588205), synced commit [`03156eb`](https://github.com/svh-silverhorses/svh-beal-hypergeometric-synthesis/commit/03156eb)):
> - [**2026 Five-Tier Beal Status Dossier (`where-the-conjecture-stands/`)**](https://github.com/svh-silverhorses/svh-beal-hypergeometric-synthesis/tree/main/where-the-conjecture-stands) — exact breakdown of proved $\mathbb{Z}$ signatures, unconditional $k[X]$ closure, GRH preprints, Gen-8 floors, and the four remaining walls to $\mathbb{Z}$.
> - [**Beal Conjecture Unified Synthesis & Bridges Illustrated Article**](arxiv-papers/13-ams-mcom-beal-unified-synthesis/SVH_Beal_Conjecture_Unified_Synthesis_Illustrated_Article.md) & [**Typeset AMS *MCOM* Journal PDF**](arxiv-papers/13-ams-mcom-beal-unified-synthesis/SVH_Beal_Conjecture_Unified_Synthesis_AMS_MCOM.pdf).
> - [**17 U.S.C. § 102(b) Laws-to-Diophantine-Frontiers (5 Proof Tabs & Standalone Papers)**](https://github.com/svh-silverhorses/svh-beal-hypergeometric-synthesis/tree/main/17-USC-102b-Laws-to-Diophantine-Frontiers) — includes Proof 1's pure-integer weighted AM–GM + Eisenstein sharpener unconditionally lifting certified Proof-Collision Szpiro ceilings `11.95×–24.56×` at zero extra compute (up to $10^{110.32}$).
> - [**Audited `104 / 104` Theorem Census**](https://github.com/svh-silverhorses/svh-beal-hypergeometric-synthesis/blob/main/THEOREM_CENSUS.md) (`85` unique Lean 4 theorems + `19` exact ℚ PWZ/DLMF certificates, `0 sorryAx`).

---

## Start Here (Most Updated Beal Status, Guides & Priority Proof)

- **MOST UPDATED — Beal Conjecture Unified Synthesis & Algebraic Bridges (AMS *Mathematics of Computation* Package + Live Synthesis Auto-Sync · December 25, 2026):** **Use this edition for the most current understanding of where Beal's Conjecture stands.** Read the [Beal Conjecture Unified Synthesis & Bridges Illustrated Article](arxiv-papers/13-ams-mcom-beal-unified-synthesis/SVH_Beal_Conjecture_Unified_Synthesis_Illustrated_Article.md), download the [Typeset Journal PDF](arxiv-papers/13-ams-mcom-beal-unified-synthesis/SVH_Beal_Conjecture_Unified_Synthesis_AMS_MCOM.pdf), inspect the [`amsart` LaTeX manuscript](arxiv-papers/13-ams-mcom-beal-unified-synthesis/SVH_Beal_Conjecture_Unified_Synthesis_AMS_MCOM.tex) ([source tarball](arxiv-papers/13-ams-mcom-beal-unified-synthesis/SVH_Beal_Conjecture_Unified_Synthesis_AMS_MCOM_Source.tar.gz)) and [AMS MCOM Cover Letter](arxiv-papers/13-ams-mcom-beal-unified-synthesis/SVH_AMS_MCOM_Cover_Letter_Unified_Synthesis.md), or jump directly into the live companion repository [`svh-beal-hypergeometric-synthesis`](https://github.com/svh-silverhorses/svh-beal-hypergeometric-synthesis) (Zenodo DOI [`10.5281/zenodo.25588205`](https://doi.org/10.5281/zenodo.25588205), DigiCert RFC 3161 Serial `0x0CFEB0E0DDE0BC0EC85A5DAFC563224E`, `Dec 25 17:12:07 2026 GMT`, commit [`03156eb`](https://github.com/svh-silverhorses/svh-beal-hypergeometric-synthesis/commit/03156eb)) — featuring the [**2026 Five-Tier Beal Status Dossier**](https://github.com/svh-silverhorses/svh-beal-hypergeometric-synthesis/tree/main/where-the-conjecture-stands), kernel-verified infinite-family Mathlib4 Pillar 3 proofs ($p \equiv 11, 13 \pmod{24}$ & odd $p$ Window-2 lock), the joint non-GRH `(3, 4, 13)` BDMTV+A03 stack, Proof-Collision ceilings lifted unconditionally `11.95×–24.56×` at zero extra compute (`(3, 5, 7)`: $10^{21.15} \to 10^{22.40}$, `(3, 4, 13)`: $10^{27.14} \to 10^{28.53}$, `(4, 5, 23)`: $10^{109.24} \to 10^{110.32}$ via [Proof 1](https://github.com/svh-silverhorses/svh-beal-hypergeometric-synthesis/tree/main/17-USC-102b-Laws-to-Diophantine-Frontiers/01_Weighted_AMGM_Eisenstein_Beal_Szpiro_Boost)), exact ℚ PWZ (*A=B*) + NIST DLMF Ch. 16 unification (`19/19` certs), our `17 U.S.C. § 102(b)` public-commons attribution framework and [Five Standalone Classical-Laws-to-Frontiers Papers](https://github.com/svh-silverhorses/svh-beal-hypergeometric-synthesis/tree/main/17-USC-102b-Laws-to-Diophantine-Frontiers), the [Riemann Hypothesis Argand-Clock & SL₂(ℤ) Bridges Paper](https://github.com/svh-silverhorses/svh-beal-hypergeometric-synthesis/tree/main/Riemann_Hypothesis_Argand_Clock_SL2Z_Bridges), and the audited [**`104 / 104` (`100%` machine-verified) ecosystem census**](https://github.com/svh-silverhorses/svh-beal-hypergeometric-synthesis/blob/main/THEOREM_CENSUS.md) (`A1: 67` Beal/NT Lean 4 + `A2: 8` Atlas/Textbook Lean 4 + `A3: 6` Classical-to-Frontier Bridges Lean 4 + `A4: 4` RH Argand-Clock Bridges Lean 4 = `85` unique Lean 4 with `#print axioms` `0 sorryAx` + `B: 19` exact ℚ certs, keeping `4,444` Argand clocks and `65` Gen-8 floors separate).
<!-- SVH-AUTO-BEAL-STATUS:END -->
- **New to the project?** Start with the [Published Article: From a High-School Fraction to Complex-Plane Fractals](guides-and-roadmaps/ARTICLE_RATIONAL_EXPRESSION_TO_COMPLEX_FRACTALS.md), the [Dual-Scale Circle Study Guide](guides-and-roadmaps/FRACTAL_BRIDGE_COMPLEX_CIRCLE_NOTES.md), the [High School Algebra + Calculus Edition Guide](guides-and-roadmaps/ALGEBRAIC_JOURNEY_HIGH_SCHOOL_CALCULUS.md), or the [12-Stage Master Study Notes & Thinking Process](guides-and-roadmaps/ALGEBRAIC_JOURNEY_MASTER_NOTES.md).
- **Foundations Edition — AMS Consolidated Archive (Dec 14, 2026):** Read the [AMS Consolidated Submission — Illustrated Companion Edition (5 Diagrams)](arxiv-papers/12-ams-consolidated-submission/AMS_ILLUSTRATED_COMPANION.md), inspect either the text-only [`amsart` LaTeX manuscript (`main.tex`)](arxiv-papers/12-ams-consolidated-submission/main.tex) ([tarball](arxiv-papers/12-ams-consolidated-submission/SVH_AMS_Consolidated_Submission.tar.gz)) or the figure-embedded [`amsart` LaTeX edition (`main_illustrated.tex`)](arxiv-papers/12-ams-consolidated-submission/main_illustrated.tex) ([illustrated tarball](arxiv-papers/12-ams-consolidated-submission/SVH_AMS_Consolidated_Submission_Illustrated.tar.gz)) + [AMS Cover Letter](arxiv-papers/12-ams-consolidated-submission/COVER_LETTER_AMS_MCOM.md), or see [From `Polynomial.flt_catalan` to ℤ — The Mathlib4 & arXiv Roadmap](guides-and-roadmaps/MATHLIB_ARXIV_ROADMAP.md).
- **Cryptographic Priority Timestamp (Foundations Archive):** [OFFICIAL_TIMESTAMP.txt](OFFICIAL_TIMESTAMP.txt) & DigiCert RFC 3161 TSA token (`OFFICIAL_TIMESTAMP.tsr`, `Dec 13 17:11:11 2026 GMT`, Serial `0xCE794BB472225EC78C7B287426F8A7E3`). <!-- SVH-AUTO-TSA:START -->*(Latest Unified Synthesis `104/104` DigiCert TSA token: `Dec 25 17:12:07 2026 GMT`, Serial `0x0CFEB0E0DDE0BC0EC85A5DAFC563224E` in [`svh-beal-hypergeometric-synthesis`](https://github.com/svh-silverhorses/svh-beal-hypergeometric-synthesis/blob/main/OFFICIAL_TIMESTAMP.txt).)*<!-- SVH-AUTO-TSA:END -->

---

### Visual Blueprint: 65 Verified Lean 4 Theorems → 3 Final Doors to $`\mathbb{Z}`$

![SVH Beal Conjecture Visual Blueprint](guides-and-roadmaps/diagrams/fig12_stage11_12_mathlib_roadmap_two_doors.png)

<!-- SVH-AUTO-BP:START -->
### Upgraded Visual Blueprint (Hypergeometric & Mathlib4 Edition — Most Updated Beal Status): 75 → 85 Unique Lean 4 Theorems (`104/104` Ecosystem) → 3 Final Doors to $`\mathbb{Z}`$
<!-- SVH-AUTO-BP:END -->

![SVH Unified Synthesis Five Pillars and Three Final Doors to Integer Beal Closure](arxiv-papers/13-ams-mcom-beal-unified-synthesis/figures/fig_10_five_pillars_and_three_doors_roadmap.svg)

> *Full 22-figure Visual Lesson Atlas (`fig00`–`fig14b`, including `fig02b` Equation 4.5, fraction-annotated notebook pages `fig13a`–`fig13b`, output curve `fig13c`, auxiliary quadratic intuition `fig13d`, original & high-res fractal bridges `fig14`–`fig14a`, and the complete fraction fractal Argand clock `fig14b`) is embedded throughout [`ARTICLE_RATIONAL_EXPRESSION_TO_COMPLEX_FRACTALS.md`](guides-and-roadmaps/ARTICLE_RATIONAL_EXPRESSION_TO_COMPLEX_FRACTALS.md), [`FRACTAL_BRIDGE_COMPLEX_CIRCLE_NOTES.md`](guides-and-roadmaps/FRACTAL_BRIDGE_COMPLEX_CIRCLE_NOTES.md), [`ALGEBRAIC_JOURNEY_HIGH_SCHOOL_CALCULUS.md`](guides-and-roadmaps/ALGEBRAIC_JOURNEY_HIGH_SCHOOL_CALCULUS.md), [`ALGEBRAIC_JOURNEY_MASTER_NOTES.md`](guides-and-roadmaps/ALGEBRAIC_JOURNEY_MASTER_NOTES.md), and [`MATHLIB_ARXIV_ROADMAP.md`](guides-and-roadmaps/MATHLIB_ARXIV_ROADMAP.md).*

## Honest Verification Scope

This repository maintains a strict boundary between **machine-checked Lean 4 proofs** (zero `sorry`, zero custom axioms), **computational certifications**, **literature-conditional theorems**, and **remaining open gates**:

| Layer | Scope in This Repository | Status |
|---|---|---|
| **Lean 4 + Mathlib (`lean4-formal-proofs/`, `v4.37.0-rc2`)** | **65 machine-checked theorems** across 7 modules: **Proof A (7 theorems: polynomial-valley residuals, $`\Delta_v = -8k^6`$, strict real positivity, and Mason–Stothers reciprocal bound); Proof B (14 theorems: Riemann–Hurwitz genera, $`11\text{a}1`$ rational 5-torsion, tangent pencil, bi-elliptic collapse $`Z_0(11) \to 11\text{a}1 \times E_{396}`$, and mod-3/mod-16 local signs); Proof C (14 theorems: binary radical leakage, Chebyshev $`C_5/C_7`$ discriminants, Gate 3 Node-Thickness Wall, and $`12/12`$ twisted-RM Frobenius discriminants); Proof D** (8 theorems: exact AM–GM $`Q^3 \ge \frac{27}{64}M^6`$, exact $`2^{12}`$ cancellation, and Proof-Collision Inversion); **Series I & VII** (7 theorems: $`\mathbb{Z}[\omega]`$ norm multiplicativity, $`\lambda`$-ramification, cubic splitting, and $`k \ge 3`$ parity); **Proof E (11 theorems: $`4 \mid A`$ good-at-2 $`(-2)`$-twist, `A03` $`6 \to 3`$ unconditional kills on $`\mathrm{864a1}^{(-3)}`$, $`\mathrm{864c1}^{(+1)}`$, $`\mathrm{864b1}^{(+2)}`$, Window 2 mod-16 lock, Eisenstein Picard $`\mathcal{P}_{3,4,11}`$ & $`H_{3,5,7}`$ discriminants/Taylor expansions, $`A_2`$ cusp wall, $`X_{\mathrm{ns}}^+(11)`$ cusp mod 2/3, and Gen-8 integer-certified ceilings); Proof F** (4 theorems: unconditional Polynomial Beal over every char-0 $`k[X]`$ directly from Mathlib `Polynomial.flt_catalan` with zero external hypotheses, `(3,4,13)` `A03` transfer, zero-wall hypergeometric motive monodromy laws $`\gamma \in \mathbb{Z}`$, and post-2026 Szpiro thresholds). | **65/65 Verified in Lean 4** (0 `sorryAx`, standard axioms only) |
| **Literature Dependencies** | Deep external results not yet formalized in Mathlib (Kolyvagin's rank-0 theorem on $`E_{396}`$, Ribet/Wiles/FNS modularity, effective Modified Szpiro). Passed as **explicit theorem hypotheses**, never hidden behind `sorry` or custom `axiom`s. | Explicitly isolated in Lean signatures |
| **C++20 / Python Engines (`computational-engines/`)** | **Gen-8 Division-Free CRT ARM64 NEON 256-bit Adaptive Mesh** (`3.90 T/s` peak, `309.10T` new checks, **`482T+` cumulative** across **174/174** open signatures, smashing $`(3,5,7) \to 10^{38.5}`$ & $`(3,4,13) \to 10^{40.0}`$, `0` coprime hits); **Approach A03** symplectic + 4-twist $`w_2`$ engine cutting Gate 2 non-CM twists **`6 → 3`** unconditionally; **Zero-Wall Rank-3 Eisenstein Hypergeometric Motive** $`H(0,\frac{1}{4},\frac{3}{4};\frac{1}{3},\frac{1}{3},\frac{1}{3})`$ (`96/169 = 56.8%` mod-13 sparsity at $`q=157`$); **Approach A08** $`X_{\mathrm{ns}}^+(11)`$ cusp audit ($`50\cdot P_0`$). | Reproducible source + JSON logs |
| **Remaining Open Integer Gates** | **Gate 1:** Effective polynomial Modified Szpiro ($`6+\eta = 8.00`$, baseline $`C_0 \le 10^{21.15}`$ Tier 3 / $`10^{27.14}`$ on `(3,4,13)`, lifted unconditionally `11.95×`–`24.56×` at zero extra compute in Synthesis Bridge 1 to $`10^{22.40}`$ on `(3,5,7)`, $`10^{28.53}`$ on `(3,4,13)`, and $`10^{110.32}`$ on `(4,5,23)`). **Signature Frontier:** Peer verification of late-2026 preprints on `(3,5,7)`, `(3,4,11)`, `(3,3,p)`, plus unconditional closure of the `#1` open unconditional signature **`(3,4,13)`** (final 3 $`N = 1728`$ twists; $`X_{\mathrm{ns}}^+(13)`$ is already sealed). Full status: [**2026 Five-Tier Beal Status Dossier**](https://github.com/svh-silverhorses/svh-beal-hypergeometric-synthesis/tree/main/where-the-conjecture-stands). | **Open over $`\mathbb{Z}`$** (Closed unconditionally over $`k[X]`$) |

---

## Repository Structure

```text
svh-beal-conjecture/
├── .github/workflows/lean_ci.yml                      # Automated GitHub Actions Lean 4 build + zero-sorry gate (>= 65)
├── OFFICIAL_TIMESTAMP.{txt,json,tsq,tsr}              # SHA-256 tree manifest + DigiCert RFC 3161 cryptographic timestamp
├── lean4-formal-proofs/                               # Lean 4 + Mathlib formal proofs (65 verified theorems)
│   ├── AuditAxioms.lean                               # Kernel #print axioms verification for all 65 theorems
│   ├── SvhBeal.lean                                   # Root module import
│   └── SvhBeal/
│       ├── SeriesI_Eisenstein.lean                    # Z[omega] norm, lambda = 1 - omega & parity lemmas
│       ├── ProofA_Valleys.lean                        # Polynomial-valley residuals & reciprocal bound
│       ├── ProofB_Z0_11.lean                          # Riemann-Hurwitz genera & Z_0(11) -> E_396 collapse
│       ├── ProofC_DarmonC5.lean                       # Chebyshev C_5 & C_7 discriminants + Node-Thickness Wall
│       ├── ProofD_Collision.lean                      # AM-GM Q^3 bound, 2^12 cancellation & inversion law
│       ├── ProofE_A03_EisensteinPicard.lean           # A03 6->3 kills, Eisenstein Picard, H_{3,5,7} & Gen-8 bounds
│       └── ProofF_MathlibFLT_Hypergeometric.lean      # Unconditional Mathlib k[X] Beal, (3,4,13) & zero-wall motives
├── arxiv-papers/                                      # 11 archived Series I-XI manuscripts + Consolidated AMS submission
│   ├── 01-eisenstein-descent-and-cubic-slice/
│   ├── 02a-abc-hall-fermat-catalan-frontier/
│   ├── 02b-10b-abc-and-cayley-gauss-hall/
│   ├── 03-integer-wronskians-no-free-lunch-wall/
│   ├── 04-frey-szpiro-faltings-bridge/
│   ├── 05-modular-degree-bsd-and-frey-conjecture/
│   ├── 07-effective-szpiro-and-beal-cascade/
│   ├── 08-eliminating-347-and-2t-357-audit/
│   ├── 09-beal-3411-modularity-and-z0-11/
│   ├── 10-tier4-neon-crt-darmon-c5-and-collision/
│   ├── 11-a03-twist-kills-eisenstein-motives-gen8/
│   ├── 12-ams-consolidated-submission/
│   └── 13-ams-mcom-beal-unified-synthesis/            # Unified Synthesis & Bridges (Dec 25, 2026): AMS MCOM PDF, TeX, Cover Letter, 104/104 Lean 4 + PWZ/DLMF + 17 USC 102(b) bundle
├── computational-engines/
│   ├── cpp-neon-sieves/                               # C++20 256-bit ARM64 NEON CRT, (3,4,11) & CF-descent engines + Makefile
│   ├── python-symbolic-audits/                        # Symbolic cover, Tate, Prong A, Bareiss & Proof-Collision scripts
│   ├── 20-approach-strategy-and-motives/              # Approach A03 symplectic/root-number & Eisenstein Picard engines
│   ├── closure-audit-and-discovery/                   # Multi-DB closure audit sieve & 2026 arXiv/Mathlib discovery JSONs
│   └── verified-benchmark-results/                    # Exact JSON & job-list verification outputs
├── guides-and-roadmaps/
│   ├── ARTICLE_RATIONAL_EXPRESSION_TO_COMPLEX_FRACTALS.md # Illustrated article: fraction -> 12:72 wheel -> derivative -> fractals
│   ├── FRACTAL_BRIDGE_COMPLEX_CIRCLE_NOTES.md         # Study guide: 12:72 circle notes -> Mobius map & fractal bridge
│   ├── ALGEBRAIC_JOURNEY_HIGH_SCHOOL_CALCULUS.md      # High school algebra + calculus breakdown of every stage
│   ├── ALGEBRAIC_JOURNEY_MASTER_NOTES.md              # Complete 12-stage study notes & solving process
│   ├── MATHLIB_ARXIV_ROADMAP.md                       # From Polynomial.flt_catalan to Z: Mathlib4 & arXiv roadmap
│   └── diagrams/                                      # 19 bespoke Retina lesson & notebook diagrams (fig00-fig14)
└── interactive-3d-visualizers/
    ├── beal_proof_collision_3d.html                   # Offline 9-chamber 3D Proof-Collision & Gate-Breaker engine
    ├── beal_20_approaches_dashboard.html              # Interactive 20-Approach DB & Gen-8 Mesh Observatory
    └── index.html                                     # Visualizer landing page
```

---

## Quick Start

### 1. Verify the Lean 4 Formal Proofs Locally
Install Lean 4 (`elan`), fetch the precompiled Mathlib cache, and build:

```bash
# If elan is not installed yet:
curl https://elan.lean-lang.org/elan-init.sh -sSf | sh
source $HOME/.elan/env

cd lean4-formal-proofs
lake exe cache get
lake build
```

Verify zero `sorryAx` and confirm all 65 theorems use only standard Lean axioms (`propext`, `Classical.choice`, `Quot.sound`):
```bash
lake env lean AuditAxioms.lean
```

### 2. Compile & Run the C++20 NEON Engines
```bash
make -C computational-engines/cpp-neon-sieves
./computational-engines/cpp-neon-sieves/fractal_crt_neon_u256 --sig 3 5 7 --ceiling 15
```

### 3. Run the Python Symbolic & Arithmetic-Geometric Audits
```bash
python3 computational-engines/python-symbolic-audits/tier4_obstruction_attack.py
python3 computational-engines/python-symbolic-audits/derive_y0_11_cover.py
python3 computational-engines/python-symbolic-audits/prong_a_3411_unconditional_audit.py
python3 computational-engines/python-symbolic-audits/invert_beal_proof_search.py
python3 computational-engines/python-symbolic-audits/gate_breaker_engine.py
```

### 4. Open the Interactive 3D Proof-Collision Visualizer
Open `interactive-3d-visualizers/beal_proof_collision_3d.html` directly in any modern browser (100% offline, zero external CDN dependencies).

---

## Companion SVH Research Repositories

- [**Unified Hypergeometric & Mathlib4 Synthesis (`svh-beal-hypergeometric-synthesis`)**](https://github.com/svh-silverhorses/svh-beal-hypergeometric-synthesis) — Zenodo DOI [`10.5281/zenodo.25588205`](https://doi.org/10.5281/zenodo.25588205) (`104 / 104` audited ecosystem, PWZ *A=B* & NIST DLMF Ch. 16, `17 U.S.C. § 102(b)` Classical-to-Frontier Bridges, RH Argand-Clock Bridges, and AMS *MCOM* package).
- [**One Red Dot Seen by Nine Theories — Multi-Century Lineages & 60fps Animations (`svh-nine-theories-multi-century-lineages`)**](https://github.com/svh-silverhorses/svh-nine-theories-multi-century-lineages) — Zenodo DOI [`10.5281/zenodo.25640972`](https://doi.org/10.5281/zenodo.25640972) — dedicated research paper ([Typeset PDF](https://github.com/svh-silverhorses/svh-nine-theories-multi-century-lineages/blob/main/SVH_Nine_Theories_Multi_Century_Lineages.pdf) · [`amsart` LaTeX](https://github.com/svh-silverhorses/svh-nine-theories-multi-century-lineages/blob/main/SVH_Nine_Theories_Multi_Century_Lineages.tex) · [27-Panel CSV](https://github.com/svh-silverhorses/svh-nine-theories-multi-century-lineages/blob/main/SVH_Nine_Theories_27_Panel_Lineage_Ledger.csv) · [Interactive 60fps Studio & Three `1080×1350` MP4 Loops](https://github.com/svh-silverhorses/svh-nine-theories-multi-century-lineages/tree/main/animations)) tracing verbatim classical symbol survivals (`80` to `481` years) across Beal's Conjecture, Rank-3 Motives, and the Riemann Critical Line.
- [**Unified Textbook & 4,444 Argand Clock Atlas (`svh-fractions-to-complexplane-step-by-step-unified-textbook`)**](https://github.com/svh-silverhorses/svh-fractions-to-complexplane-step-by-step-unified-textbook) — Zenodo DOI [`10.5281/zenodo.25589062`](https://doi.org/10.5281/zenodo.25589062).
- [**Comparative Theorem Benchmark Atlas (`svh-theorem-comparison-parsability-practicality-atlas`)**](https://github.com/svh-silverhorses/svh-theorem-comparison-parsability-practicality-atlas) — Zenodo DOI [`10.5281/zenodo.25589549`](https://doi.org/10.5281/zenodo.25589549).

---

## Citation

If you reference these formal proofs, engines, or manuscripts, please cite:

```bibtex
@software{pyles2026svhbeal,
  author       = {Pyles, Jonathan},
  title        = {The SVH Beal Conjecture Program: Lean 4 Formalizations (65 Theorems), Tier-4/Gen-8 256-Bit NEON CRT Engines, and Monograph Series I--XI},
  month        = dec,
  year         = 2026,
  publisher    = {Zenodo},
  version      = {v1.0.0},
  doi          = {10.5281/zenodo.25140123},
  url          = {https://doi.org/10.5281/zenodo.25140123}
}
```
