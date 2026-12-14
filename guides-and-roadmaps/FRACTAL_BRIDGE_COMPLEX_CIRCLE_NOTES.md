# From a Rational Expression to Complex-Plane Fractals: Decoding the Dual-Scale Circle Notebook

**How Factoring $`\frac{x^2 - 9}{x^2 - x - 6}`$ on a 12 : 72 Clock Circle Bridges Elementary Algebra, Möbius Geometry, and Fractal Dynamics**

**SVH ✧ Silver Horses — ⚜ The Philosophers**
**Author:** Jonathan Pyles (Independent Researcher, SVH — Silver Horses)
**Date:** December 14, 2026
**Companion to:** [High School Algebra + Calculus Guide](ALGEBRAIC_JOURNEY_HIGH_SCHOOL_CALCULUS.md) & [Master Study Notes](ALGEBRAIC_JOURNEY_MASTER_NOTES.md)

---

### Quick Symbol Guide (How to Read Every Math Symbol in Plain English)

| Symbol | How to Read It Out Loud | Plain-English Meaning |
| :--- | :--- | :--- |
| $`\mathbb{C}`$ / $`\widehat{\mathbb{C}}`$ | "complex plane" / "extended complex plane" | 2D numbers $`z = a + bi`$ (and with $`\infty`$ added, the Riemann sphere) |
| $`f(z) = \frac{z + 3}{z + 2}`$ | "Möbius map $`f`$ of $`z`$" | A circle-preserving rational function on $`\widehat{\mathbb{C}}`$ |
| $`\lvert z \rvert`$ | "modulus (radius) of $`z`$" | Distance from the origin $`0`$ in the complex plane ($`\sqrt{a^2 + b^2}`$) |
| $`\mathrm{Re}(w)`$ | "real part of $`w`$" | Horizontal ($`x`$-axis) coordinate of the output point $`w = f(z)`$ |
| $`\lim_{x \to 3}`$ | "limit as $`x`$ approaches $`3`$" | The exact height the curve aims at right next to a removable hole |
| $`f'(z)`$ | "derivative of $`f`$ at $`z`$" | Local stretch factor: $`\lvert f'(z)\rvert < 1`$ attracts orbits; $`> 1`$ repels |
| $`z_+, z_-`$ | "attracting and repelling fixed points" | Solutions of $`f(z) = z`$ where orbits either settle in or flee away |
| $`\implies, \iff`$ | "implies" / "if and only if" | Logical arrow: "therefore" / "means the exact same thing as" |

---

## 1. Clean Digital Reconstructions of the Author's Notebook Pages

Both original handwritten notebook sheets have been redrawn below into high-contrast figures so every algebraic factoring step, dual-scale clock label, quarter-tick subdivision, inner spiral loop, radius vector, and limit note is crisp and effortless to read.

### Figure 1A — Notebook Page 1: Rational Simplification & Initial Dual-Scale Argand Circle

![Figure 1A: Clean digital reconstruction of Notebook Page 1 showing rational simplification of (x^2 - 9)/(x^2 - x - 6) and the initial 12 to 72 Argand circle](diagrams/fig13a_notebook_page1_clean.png)

> **How to Read Figure 1A (Notebook Page 1):**
> - **Left Panel (Algebraic Simplification & Factor Checks):** Starts with the degree-2 rational expression $`\frac{x^2 - 9}{x^2 - x - 6}`$, factors numerator ($`x^2 - 9 = (x - 3)(x + 3)`$) and denominator ($`x^2 - x - 6 = (x - 3)(x + 2)`$), cancels the common factor $`(x - 3)`$ (leaving a removable hole at $`x = 3`$ with limit $`\frac{6}{5} = 1.2`$), and arrives at the reduced form $`\frac{x + 3}{x + 2}`$ (with vertical pole at $`x = -2`$). Below it sit the two sum-and-product checks ($`ax^2 + bx + c`$: "add to $`b`$", "multiply to $`c`$"): $`x^2 - 5x - 14 = (x - 7)(x + 2)`$ and $`x^2 - x - 6 = (x - 3)(x + 2)`$, confirming the linear denominator factor $`(x + 2)`$ (and correcting the brief scratch slip $`x(x - 1 - 6)`$).
> - **Right Panel (Initial Argand Circle):** Orthogonal axes carry an upward arrow along the positive imaginary axis to **`12`** (`72 / 0`), with **`6`** (`36`) at the bottom, **`3`** (`18`) at the right, **`9`** (`54`) at the left, the four diagonal octants **`1.5`** (`9`), **`4.5`** (`27`), **`7.5`** (`45`), **`10.5`** (`63`), and fine blue quarter-ticks **`.25, .50, .75, 1, 1.25`** along the upper-right arc.

### Figure 1B — Notebook Page 2: Full 48-Tick Dual-Scale Wheel, Nested Inner Loop, and Limit Note

![Figure 1B: Clean digital reconstruction of Notebook Page 2 showing the full 48-tick 12 to 72 circle, clockwise inner spiral loop, 1.5 and 9 radius vector, and limit H to 1](diagrams/fig13b_notebook_page2_clean.png)

> **How to Read Figure 1B (Notebook Page 2):**
> - **Left Panel (Complete 48-Tick Dual-Scale Wheel):** Refines Page 1's circle into 48 crisp quarter-hour steps ($`0.25`$ outer = $`1.5`$ inner = $`7.5^\circ`$ each), explicitly labeling `.25, .50, .75, 1, 1.25, 1.5, 1.75, 2, 2.25, 2.5, 2.75, 3, 3.25, 3.5, 3.75, 4` along the right half alongside the inner multiples of `9` (`72, 9, 18, 27, 36, 45, 54, 63`). Inside the wheel sit two decisive geometric additions: a **clockwise inner spiral loop** circling the origin and a **red radius vector pointing directly to the `1.5 / 9` ($`45^\circ`$) mark**.
> - **Right Panel (Marginal Formulas & Asymptotic Intuition):** Records the growth notes $`H = r(1 + \dots)`$, $`H = h + \dots`$, and the bottom-left limit $`\lim_{H \to 1}`$, showing how each added visual feature on Page 2 locks directly onto the outputs and asymptotic contraction of $`f(z) = \frac{z + 3}{z + 2}`$.

---

## 2. Origin Prompt & Structural Interpretation

> **Author's Prompt:**
> *"Tell me how from this note, I was able to draw fractal relationship between the algebraic expression + the complex number plane."*

### Core Mathematical Bridge

These two notebook pages move straight from elementary quadratic factoring to a geometric complex-plane diagram anchored on a circle. The fractal relationship emerges naturally once the rational expression is viewed as a **complex-plane map** acting repeatedly on circles and points:

1. **Algebraic reduction (Page 1):**
   Starting from

```math
\frac{x^2 - 9}{x^2 - x - 6},
```

   factoring gives $`x^2 - 9 = (x - 3)(x + 3)`$ and $`x^2 - x - 6 = (x - 3)(x + 2)`$. Canceling $`(x - 3)`$ (while preserving the domain restriction $`x \ne 3`$) produces the reduced rational function

```math
f(z) = \frac{z + 3}{z + 2} \qquad (z \ne 3,\; z \ne -2).
```

2. **Complex-plane circle geometry (Pages 1 and 2):**
   On the extended complex plane $`\widehat{\mathbb{C}} = \mathbb{C} \cup \{\infty\}`$, $`f(z) = \frac{z + 3}{z + 2}`$ is a **Möbius transformation**. Every Möbius map is **conformal** (preserves local angles) and maps **generalized circles** (circles or straight lines) to generalized circles. Placing the simplified formula beside a finely graduated Argand circle provides the exact geometric arena to watch $`f(z)`$ transform circles into nested circles.

3. **Where fractal geometry enters:**
   Viewing $`f : \widehat{\mathbb{C}} \to \widehat{\mathbb{C}}`$ dynamically opens two classical routes to fractals:
   - **Degree-2 rational iteration (Julia sets):** Although the reduced map has degree $`1`$, the original unreduced formula is degree $`2`$. Any complex perturbation that breaks exact $`(z - 3)`$ cancellation restores genuine degree-2 rational dynamics whose Julia set is an intricate fractal.
   - **Self-similar circle families (Möbius & Schottky packings):** Repeatedly applying circle-preserving Möbius transformations together with rotational/inversion symmetries of the circle generates self-similar constellations of nested or tangent circles whose limit set is fractal.

---

## 3. Exact Mapping: How Every Number on the Circle Relates to the Expression

Examining the exact numerical pairs on Figure 1A and Figure 1B uncovers a precise `6 : 1` dual-scale structure and reveals that key evaluations of $`f(z) = \frac{z + 3}{z + 2}`$ land directly on the author's marked ticks.

![Figure 2: Dual-scale 12 to 72 clock circle mapped directly onto the exact Mobius action of f(z) = (z + 3)/(z + 2)](diagrams/fig13_clock_circle_to_mobius_map.png)

> **How to Read Figure 2 (Connecting Every Number on the Circle to $`f(z) = \frac{z + 3}{z + 2}`$):**
> - **Left Panel (Exact `6 : 1` Dual-Scale Law):** Every outer-inner pair around the circle obeys $`n_{\mathrm{inner}} = 6 \cdot h_{\mathrm{outer}}`$. Because a full turn is $`360^\circ`$, each inner unit spans $`360^\circ / 72 = 5^\circ`$, each outer hour spans $`30^\circ`$, each octant spans $`45^\circ`$ (`1.5` outer = `9` inner), and each of the 48 fine quarter-ticks spans $`7.5^\circ`$ (`0.25` outer = `1.5` inner). The red radius vector from Figure 1B points straight to **`1.5 / 9`** — matching the exact origin evaluation $`f(0) = \frac{3}{2} = 1.5`$ and its inner partner $`6 \times 1.5 = 9`$.
> - **Right Panel (Exact Möbius Action in the $`w`$-Plane):** Rewriting $`f(z) = \frac{z + 3}{z + 2} = 1 + \frac{1}{z + 2}`$ decomposes the map into a shift ($`+2`$), a circle inversion ($`1/w`$), and a shift ($`+1`$). Every origin-centered circle of radius $`R = 1, 3, 6, 12`$ maps to a crisp circle collapsing onto $`w = 1`$ (directly mirroring $`\lim_{H \to 1}`$), while the critical circle $`\lvert z\rvert = 2`$ (which passes through the pole $`z = -2`$) unrolls into the exact vertical orange dashed line $`\mathrm{Re}(w) = 1.25`$.
> - **The Red Orbit Bounce:** Iterating $`z_{n+1} = f(z_n)`$ from $`z_0 = 0`$ hops $`0 \to 1.5 \to 1.2857 \to 1.3043 \to \dots`$, settling tightly onto the attracting fixed point $`z_+ = \frac{-1 + \sqrt{13}}{2} \approx 1.3028`$ between the marked `1.25` and `1.5` ticks.

### 3.1 The Exact `6 : 1` Dual-Scale Structure

Every cardinal and diagonal pair around the circumference satisfies $`n_{\mathrm{inner}} = 6 \cdot h_{\mathrm{outer}}`$:

| Clock Position | Angle (Clockwise from Top) | Outer Number ($`h`$) | Inner Number ($`6h`$) | Link to $`\frac{x^2 - 9}{x^2 - x - 6} \to \frac{x + 3}{x + 2}`$ |
| :---: | :---: | :---: | :---: | :--- |
| **12 o'clock** | $`0^\circ`$ ($`360^\circ`$) | **`12`** | **`72`** (and **`0`**) | $`f(-3) = 0`$; circle $`\lvert z\rvert = 12`$ maps tightly around $`1`$ ($`[0.90, 1.07]`$) |
| **1:30 octant** | $`45^\circ`$ | **`1.5`** | **`9`** | **$`f(0) = \frac{3}{2} = 1.5`$** (Figure 1B radius vector) and numerator constant **`9`** ($`x^2 - 9`$) |
| **3 o'clock** | $`90^\circ`$ | **`3`** | **`18`** | Removable hole **`x = 3`** (canceled root $`(x - 3)`$); also $`f(-1.5) = 3`$ |
| **4:30 octant** | $`135^\circ`$ | **`4.5`** | **`27`** | Exact $`3\times`$ multiple of the $`1.5 / 9`$ octant ($`4.5 \times 6 = 27`$) |
| **6 o'clock** | $`180^\circ`$ | **`6`** | **`36`** | Denominator constant **`-6`** ($`x^2 - x - 6`$) and the exact **`6 : 1`** inner scaling factor |
| **7:30 octant** | $`225^\circ`$ | **`7.5`** | **`45`** | Exact $`5\times`$ multiple of $`1.5 / 9`$; note $`6 \cdot f(2) = 6 \cdot 1.25 = 7.5`$ |
| **9 o'clock** | $`270^\circ`$ | **`9`** | **`54`** | Numerator square constant **`9`** ($`3^2 = 9`$) on the outer axis ($`9 \times 6 = 54`$) |
| **10:30 octant** | $`315^\circ`$ | **`10.5`** | **`63`** | Exact $`7\times`$ multiple of $`1.5 / 9`$ (echoing the auxiliary root $`7`$ in $`(x - 7)(x + 2)`$) |

### 3.2 Exact Sample Points Landing Directly on the Quarter-Hour Ticks

Evaluating $`f(z) = \frac{z + 3}{z + 2} = 1 + \frac{1}{z + 2}`$ at simple inputs hits the exact quarter-tick labels along the right hemisphere of Figure 1B:

| Input $`z`$ | Exact Output $`w = f(z)`$ | Scaled Inner Value ($`6w`$) | Where It Lands on the Dual-Scale Circle |
| :---: | :---: | :---: | :--- |
| $`z = -3`$ | **$`0`$** | $`0`$ | Top zero anchor (`72 / 0`) |
| $`z \to \infty`$ | **$`1`$** | $`6`$ | Exact **`1`** tick — directly matches **$`\lim_{H \to 1}`$** on Page 2 |
| $`z \to 3`$ (hole) | **$`\frac{6}{5} = 1.2`$** | $`7.2`$ | Removable hole height, right beside the **`1.25`** tick |
| $`z = 2`$ | **$`\frac{5}{4} = 1.25`$** | $`7.5`$ | Exact **`1.25`** tick (and $`f(2i) = 1.25 - 0.25i`$) |
| $`z = z_+`$ | **$`\frac{-1+\sqrt{13}}{2} \approx 1.3028`$** | $`7.82`$ | **Attracting fixed point** nestled between **`1.25`** and **`1.5`** |
| $`z = 1`$ | **$`\frac{4}{3} \approx 1.3333`$** | $`8.0`$ | One-third of the way from **`1.25`** to **`1.5`** |
| $`z = 0`$ | **$`\frac{3}{2} = 1.5`$** | **`9`** | **Exact Figure 1B radius vector target (`1.5 / 9`)** |
| $`z = -1`$ | **$`2`$** | $`12`$ | Exact **`2`** tick on Figure 1B |
| $`z = -1.5`$ | **$`3`$** | **`18`** | Exact **`3 / 18`** east axis |
| $`z = -2`$ (pole) | $`\infty`$ | $`\infty`$ | Vertical asymptote / pole of $`f(z)`$ |

### 3.3 Exact Circle-to-Circle Action of $`f(z)`$ on Key Radii ($`R = 1, 2, 3, 6, 12`$)

- **$`\lvert z\rvert = 1`$ (unit circle):** Maps to the circle centered at $`\frac{5}{3} \approx 1.667`$ with radius $`\frac{1}{3}`$ (real diameter $`[\frac{4}{3}, 2]`$).
- **$`\lvert z\rvert = 2`$ (passes through the pole $`z = -2`$):** Unrolls into the **exact vertical straight line** $`\mathrm{Re}(w) = 1.25`$, passing through $`f(2) = 1.25`$ and $`f(2i) = 1.25 - 0.25i`$.
- **$`\lvert z\rvert = 3`$ (passes through the removable hole $`z = 3`$ and zero $`z = -3`$):** Maps to the circle centered at $`0.6`$ with radius $`0.6`$ (real diameter $`[0, 1.2]`$).
- **$`\lvert z\rvert = 6`$ (bottom anchor):** Maps to the circle centered at $`0.9375`$ with radius $`0.1875`$ (real diameter $`[0.75, 1.125]`$ — spanning **`.75`** across **`1`**).
- **$`\lvert z\rvert = 12`$ (top anchor):** Maps to the tight circle centered at $`0.9857`$ with radius $`0.0857`$ (real diameter $`[0.90, 1.0714]`$). As $`R \to \infty`$, the nested image circles shrink directly onto $`w = 1`$, geometrically illustrating $`\lim_{z \to \infty} f(z) = 1`$ and the Page 2 note $`\lim_{H \to 1}`$.

---

## 4. From Rational Map to Fractal Geometry: Fixed Points & Two Fractal Routes

### 4.1 Calculus 1 Fixed-Point Stability of $`f(z) = \frac{z + 3}{z + 2}`$

Solving $`f(z) = z`$ isolates the exact fixed points under repeated iteration:

```math
\frac{z + 3}{z + 2} = z \iff z^2 + z - 3 = 0 \implies z_{\pm} = \frac{-1 \pm \sqrt{13}}{2}.
```

Differentiating gives the Calc 1 local stretch factor (the exact same nudge-sensitivity principle used in Stage 0 of our Beal guide):

```math
f'(z) = \frac{-1}{(z + 2)^2}.
```

- **Attracting fixed point $`z_+ = \frac{-1 + \sqrt{13}}{2} \approx 1.30278`$:** Since $`\lvert f'(z_+)\rvert \approx 0.0917 < 1`$, every iteration contracts errors by nearly $`11\times`$. Starting from $`z_0 = 0`$:

```math
0 \;\to\; 1.5 \;\to\; 1.2857 \;\to\; 1.3043 \;\to\; 1.3026 \;\to\; 1.3028 \;\to\; \cdots \;\longrightarrow\; z_+.
```

- **Repelling fixed point $`z_- = \frac{-1 - \sqrt{13}}{2} \approx -2.30278`$:** Since $`\lvert f'(z_-)\rvert \approx 10.908 > 1`$, nearby orbits are pushed rapidly away toward $`z_+`$.

Because a single degree-1 Möbius map has smooth attracting and repelling dynamics on its own, **two classical extensions** turn this notebook setup into genuine fractal geometry:

![Figure 3: Two routes from a simple rational map on a circle to fractal geometry — degree-2 perturbed Julia set and self-similar 6-fold circle packings](diagrams/fig14_rational_map_to_fractal_bridge.png)

> **How to Read Figure 3 (How the Notebook Page Generates True Fractals):**
> - **Left Panel (Route 1 — Degree-2 Perturbed Rational Julia Set):** Before canceling $`(z - 3)`$, the original expression on Figure 1A has degree $`2`$: $`\frac{z^2 - 9}{z^2 - z - 6}`$. Adding a complex perturbation $`\varepsilon`$ that breaks exact cancellation restores genuine degree-2 rational dynamics:
>   $`R_\varepsilon(z) = \frac{z^2 - 9 + \varepsilon}{z^2 - z - 6}`$.
>   The left panel plots the real numerically computed iteration landscape of $`R_\varepsilon(z)`$ (shown at $`\varepsilon = -6.25 + 0.75i`$, which produces a period-7 attracting cycle). Color bands track how many steps each complex starting point takes to approach the cycle; the dark and crimson web separating the bright circular basins is the **fractal Julia set**, where the two poles $`z = -2`$ and $`z = 3`$ endlessly fold preimages back onto themselves at every scale.
> - **Right Panel (Route 2 — Self-Similar Circle Constellations):** Because Möbius transformations preserve circles conformally, combining $`f(z)`$ with a second circle-preserving generator (such as the 6-fold / 12-hour rotational symmetries and reflections encoded in the `12 : 72` wheel) produces a **Kleinian / Schottky circle family**. Repeating those circle maps generates a nested, self-similar packing of circles inside circles — directly echoing the clockwise inner loop in Figure 1B.
> - **Bottom Navy Bridge (Direct Ancestor of the SVH Beal Program):** Every foundational idea in Stages 0 through 2 of our Beal Conjecture journey appears here in seed form.

---

## 5. Direct Connection to the SVH Beal Conjecture Program

Viewing Figures 1A and 1B alongside our 12-stage Beal Conjecture curriculum reveals a direct, continuous mathematical line:

1. **Stage 0 ([Mandelbrot Iteration & Boundary Funnels](ALGEBRAIC_JOURNEY_HIGH_SCHOOL_CALCULUS.md#stage-0--the-spark-mandelbrot-iteration--z_n1--z_n2--c--the-boundary-funnel)):** Treating an algebraic formula as an iterated map in $`\mathbb{C}`$ whose derivative $`\lvert f'(z)\rvert`$ separates attracting funnels from escaping orbits.
2. **Stage 1 ([Eisenstein Integers](ALGEBRAIC_JOURNEY_HIGH_SCHOOL_CALCULUS.md#stage-1--eisenstein-integers--mathbbzomega--factoring-intuition), $`\mathbb{Z}[\omega]`$):** Using the exact **6-fold rotational symmetry** of the unit circle (the same `6 : 1` ratio linking the outer `12` clock to the inner `72` wheel) to factor cubes $`A^3 + B^3 = (A + B)(A + \omega B)(A + \omega^2 B)`$ and close the cubic slice $`(3, 3, 3)`$.
3. **Stage 2 ([Modular Clock Math & CRT Sieving](ALGEBRAIC_JOURNEY_HIGH_SCHOOL_CALCULUS.md#stage-2--clock-math-modular-arithmetic-crt--2-adic-parity)):** Wrapping integer arithmetic onto discrete circular clocks so forbidden residues drop out immediately — the geometric idea that scaled all the way to our `482T+` Gen-8 NEON Beal sieve.
