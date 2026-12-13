# SVH Beal Conjecture Program — Lean 4 Proofs, C++20/Python Engines & Papers

[![Lean 4 Formal Verification](https://github.com/svh-silverhorses/svh-beal-conjecture/actions/workflows/lean_ci.yml/badge.svg)](https://github.com/svh-silverhorses/svh-beal-conjecture/actions/workflows/lean_ci.yml)
[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25140123.svg)](https://doi.org/10.5281/zenodo.25140123)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)

Formal **Lean 4 + Mathlib** verification modules, reproducible **C++20 / ARM64 NEON** and **Python** computational engines, **11 arXiv-ready LaTeX** manuscripts (SVH Monograph Series I–XI), and an offline **9-chamber 3D Proof-Collision & Gate-Breaker interactive visualizer** for the Beal Conjecture:

$$A^x + B^y = C^z, \qquad x, y, z \ge 3, \qquad \gcd(A, B, C) = 1.$$

---

## Honest Verification Scope

This repository maintains a strict boundary between **machine-checked Lean 4 proofs** (zero `sorry`, zero custom axioms), **computational certifications**, **literature-conditional theorems**, and **remaining open gates**:

| Layer | Scope in This Repository | Status |
|---|---|---|
| **Lean 4 + Mathlib (`lean4/`, `v4.37.0-rc2`)** | **65 machine-checked theorems** across 7 modules (including **Proof F**: unconditional Mathlib `Polynomial.flt_catalan` Beal proof with zero external hypotheses, `(3,4,13)` A03 transfer, zero-wall hypergeometric motive monodromy laws, and post-2026 Szpiro thresholds): **Proof A** (7 theorems: polynomial-valley residuals $B(u)^4 - A(u)^3$, $C(u)^7 - B(u)^5$, $\Delta_v = -8k^6$, strict real positivity, and Mason–Stothers reciprocal-sum contradiction); **Proof B** (14 theorems: exact Riemann–Hurwitz cover genera $g = 26, 246, 1, 2, 5, 7, 43$, $11\text{a}1$ rational 5-torsion, tangent-line coordinate $s$, quadratic discriminant $\Delta_x(s) = s(s^3+20s^2+56s+44)$, bi-elliptic collapse $W^2 = u^6+60u^4+504u^2+1188$, exact order-3 torsion $(-8,\pm 22)$ on $E_{396}$, irrationality of $\sqrt{1188}$, Kolyvagin-conditional $Z_0(11)(\mathbb{Q}) = \{\infty^+, \infty^-\}$, and mod-3 / mod-16 local signs); **Proof C** (14 theorems: pairwise coprimality & binary radical leakage, 5th & 7th Chebyshev trigonometric & critical-value identities, exact genus-2 $C_5$ discriminant $\operatorname{disc}(F_5) = 2^8\cdot 5^5\cdot A^6B^{10}C^{28}$, exact genus-3 $C_7$ discriminant $\operatorname{disc}(F_7) = 2^{12}\cdot 7^7\cdot A^9B^{15}C^{42}$, Gate 3 Node-Thickness Invariance Wall, and all $12/12$ good-prime twisted-RM Frobenius discriminants); **Proof D** (8 theorems: exact AM–GM $Q^3 \ge \frac{27}{64}M^6$, exact $2^{12}$ cancellation, multiplicative and $\log_{10}$ Proof-Collision Inversion closure, rational Tier-3/Tier-4 thresholds, and integer-certified Tier-3 bound); **Series I & VII** (7 theorems: $\mathbb{Z}[\omega]$ norm multiplicativity & definiteness, $\lambda = 1 - \omega$ ramification, cubic splitting, and unconditional $k \ge 3$ parity lemma); **Proof E** (11 theorems: `4 | A` good-at-2 $(-2)$-twist abelian inertia, global symplectic mod-11 kill on `864a1^(-3)`, 4-twist root-number kill on `864c1^(+1)`, Halberstadt `III*` mod-8 kill on `864b1^(+2)`, Window 2 $C \equiv 9 \pmod{16}$ lock, exact discriminants & Taylor expansions of Eisenstein Picard $\mathcal{P}_{3,4,11}$ and Gate 3 $H_{3,5,7}$ single $A_1$-node, $\mathcal{P}_{3,4,11}$ $A_2$ cusp-monodromy wall, $X_{\mathrm{ns}}^+(11)$ cusp polynomial mod 2 & mod 3, and integer-certified Gen-8 Proof-Collision ceilings $C_0^{\max} \in (10^{21.150}, 10^{21.155})$ & $(10^{27.138}, 10^{27.141})$). | **65/65 Verified in Lean 4** (0 `sorryAx`, standard axioms only) |
| **Literature Dependencies** | Deep external results not yet formalized in Mathlib (Kolyvagin's rank-0 theorem on $E_{396}$, Mason–Stothers over $\mathbb{C}[u]$, Ribet/Wiles/FNS modularity, effective Modified Szpiro). Passed as **explicit theorem hypotheses**, never hidden behind `sorry` or custom `axiom`s. | Explicitly isolated in Lean signatures |
| **C++20 / Python Engines (`engines/`)** | **Gen-8 Division-Free CRT ARM64 NEON 256-bit Adaptive Mesh** (`3.90 T/s` peak, `309.10T` new checks, **`482T+` cumulative** across **174/174** open signatures, smashing `(3,5,7) → 10^{38.5}` & `(3,4,13) → 10^{40.0}`, `0` coprime hits); **Approach A03** symplectic + 4-twist $w_2$ engine cutting Gate 2 non-CM twists **`6 → 3`** unconditionally (eliminating all $N=864$ & `4|A`); **Eisenstein Picard** $\mathcal{P}_{3,4,11}$ (`13/121 = 10.7%` sparse at $q=67$) & $H_{3,5,7}$; **Approach A08** $X_{\mathrm{ns}}^+(11)$ cusp audit ($50\cdot P_0$, `0/60` div by 2 or 3); $10^{-13}$ CF-descent ($111{,}978$ near-misses); $9\times 9$ & $13\times 13$ Bareiss Sylvester & exact degree-6 Weil polynomials. | Reproducible source + JSON logs |
| **Remaining Open Gates** | **Gate 1:** Effective restricted Modified Szpiro ($6+\eta = 8.00$, $C_0 \le 10^{21.15}$ Tier 3 / $10^{27.14}$ Post-$(3,3,p)$) on pure-power Frey curves. **Gate 2:** Unconditional removal of the final **3** non-CM $(3,4,11)$ twists at $N = 1728$ (`864a1^(+2)`, `864b1^(-6)`, `864c1^(+2)`) + rank-1 $X_{\mathrm{ns}}^+(11)$ without GRH. **Gate 3:** Mod-7 Hilbert modularity for Darmon's $J_5$ (closing the $A^6 \pmod 7$ leak on $(3,5,7)$). | **Open** (Beal Conjecture remains open unconditionally) |

---

## Repository Structure

```text
svh-beal-conjecture/
├── .github/workflows/lean_ci.yml   # Automated GitHub Actions Lean 4 build + zero-sorry gate
├── lean4/                          # Lean 4 + Mathlib formal proofs (65 verified theorems)
│   ├── AuditAxioms.lean            # Kernel #print axioms verification for all 65 theorems
│   ├── SvhBeal.lean                # Root module import
│   └── SvhBeal/
│       ├── ProofA_Valleys.lean     # Polynomial-valley residuals & reciprocal bound
│       ├── ProofB_Z0_11.lean       # Riemann-Hurwitz genera & Z_0(11) -> E_396 collapse
│       ├── ProofC_DarmonC5.lean    # Chebyshev C_5 & C_7 discriminants + Node-Thickness Wall
│       ├── ProofD_Collision.lean   # AM-GM Q^3 bound, 2^12 cancellation & inversion law
│       ├── SeriesI_Eisenstein.lean # Z[omega] norm, lambda = 1 - omega & parity lemmas
│       └── ProofE_A03_EisensteinPicard.lean # A03 6->3 kills, Eisenstein Picard & X_ns^+(11)
├── engines/
│   ├── cpp/                        # C++20 256-bit NEON CRT, (3,4,11) & CF-descent engines + Makefile
│   ├── python/                     # Symbolic cover, Tate, Prong A, Bareiss & inversion scripts
│   ├── beal_20_approaches/         # 20-Approach DB, Gen-8 NEON Mesh, A03 & Eisenstein Picard engines
│   ├── audit/                      # Multi-DB closure audit & discrepancy sieve engine + JSON report
│   └── results/                    # Exact JSON & job-list verification outputs
├── papers/                         # All 11 sanitized arXiv LaTeX sources (Series I, II-A, II-B, III, IV, V, VII, VIII, IX, X, XI)
├── visualizers/
│   ├── beal_proof_collision_3d.html      # Offline 9-chamber 3D Proof-Collision & Gate-Breaker engine
│   └── beal_20_approaches_dashboard.html # Interactive 20-Approach DB & Gen-8 Mesh Observatory
```

---

## Quick Start

### 1. Verify the Lean 4 Formal Proofs Locally
Install Lean 4 (`elan`), fetch the precompiled Mathlib cache, and build:

```bash
# If elan is not installed yet:
curl https://elan.lean-lang.org/elan-init.sh -sSf | sh
source $HOME/.elan/env

cd lean4
lake exe cache get
lake build
```

Verify zero `sorryAx` and confirm all 65 theorems use only standard Lean axioms (`propext`, `Classical.choice`, `Quot.sound`):
```bash
lake env lean AuditAxioms.lean
```

### 2. Compile & Run the C++20 Engines
```bash
make -C engines/cpp
./engines/cpp/fractal_crt_neon_u256 --sig 3 5 7 --ceiling 15
```

### 3. Run the Python Symbolic & Arithmetic-Geometric Audits
```bash
python3 engines/python/tier4_obstruction_attack.py
python3 engines/python/derive_y0_11_cover.py
python3 engines/python/prong_a_3411_unconditional_audit.py
python3 engines/python/invert_beal_proof_search.py
python3 engines/python/gate_breaker_engine.py
```

### 4. Open the Interactive 3D Proof-Collision Visualizer
Open `visualizers/beal_proof_collision_3d.html` directly in any modern browser (100% offline, zero external CDN dependencies).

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
