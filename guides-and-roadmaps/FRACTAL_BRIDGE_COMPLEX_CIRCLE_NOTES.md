# From a Rational Expression to Complex-Plane Fractals: Decoding the Dual-Scale Circle Notebook

**How Factoring $`\frac{x^2 - 9}{x^2 - x - 6}`$ on a 12 : 72 Clock Circle Bridges Elementary Algebra, Incremental Approach ($`\Delta`$), Möbius Geometry, and Fractal Dynamics**

**SVH ✧ Silver Horses — ⚜ The Philosophers**
**Author:** Jonathan Pyles (Independent Researcher, SVH — Silver Horses)
**Date:** December 14, 2026
**Companion to:** [Published Article](ARTICLE_RATIONAL_EXPRESSION_TO_COMPLEX_FRACTALS.md) · [High School Algebra + Calculus Guide](ALGEBRAIC_JOURNEY_HIGH_SCHOOL_CALCULUS.md) · [Master Study Notes](ALGEBRAIC_JOURNEY_MASTER_NOTES.md) · [Mathlib4 & arXiv Roadmap](MATHLIB_ARXIV_ROADMAP.md)

---

### Quick Symbol Guide (How to Read Every Math Symbol in Plain English)

| Symbol | How to Read It Out Loud | Plain-English Meaning |
| :--- | :--- | :--- |
| $`\mathbb{C}`$ / $`\Phi`$ | "complex plane" / "extended complex plane (capital Phi)" | 2D numbers $`z = a + bi`$ (and $`\Phi = \mathbb{C} \cup \{\infty\}`$, the Riemann sphere) |
| $`f(z) = \frac{z + 3}{z + 2}`$ | "Möbius map $`f`$ of $`z`$" | A circle-preserving rational function on $`\Phi`$ |
| $`\Delta h,\; \Delta n,\; h,\; \Delta z`$ | "incremental step (delta / $`h`$)" | A finite step increase added to a clock mark, inner count, or input $`x`$ / $`z`$ |
| $`\lim_{h \to 0}\frac{f(x+h)-f(x)}{h}`$ | "limit definition of the derivative" | Exact instantaneous slope found by canceling the $`0/0`$ factor $`h`$ and letting $`h \to 0`$ |
| $`\lvert z \rvert`$ | "modulus (radius) of $`z`$" | Distance from the origin $`0`$ in the complex plane ($`\sqrt{a^2 + b^2}`$) |
| $`\mathrm{Re}(w)`$ | "real part of $`w`$" | Horizontal ($`x`$-axis) coordinate of the output point $`w = f(z)`$ |
| $`f'(z)`$ | "derivative of $`f`$ at $`z`$" | Instantaneous rate $`\Delta f / \Delta z`$ as $`\Delta z \to 0`$: $`\lvert f'\rvert < 1`$ attracts; $`> 1`$ repels |
| $`z_+, z_-`$ | "attracting and repelling fixed points" | Solutions of $`f(z) = z`$ where orbits either settle in or flee away |
| $`\implies, \iff`$ | "implies" / "if and only if" | Logical arrow: "therefore" / "means the exact same thing as" |

---

## 1. Clean Digital Reconstructions of the Author's Notebook Pages

Both original handwritten notebook sheets have been redrawn below into high-contrast figures (Figures 1A and 1B, now explicitly displaying every outer/inner `1 : 6` fraction such as **`6/36`** and **`12/72`** alongside every reduced quarter-tick fraction **`1/4, 1/2, 3/4, ...`**) and paired with an unfolded Cartesian output curve (Figure 1C) plus a dedicated visual breakdown of Page 1's auxiliary quadratic checks (Figure 1D) so every algebraic factoring step, dual-scale clock fraction, quarter-tick increment $`\Delta h = \frac{1}{4}`$, limit derivative $`f'(x)`$, inner spiral loop, and radius vector is crisp and effortless to read.

### Figure 1A — Notebook Page 1: Rational Simplification & Initial Fraction Argand Circle

![Figure 1A: Clean digital reconstruction of Notebook Page 1 showing rational simplification of (x^2 - 9)/(x^2 - x - 6) and the initial 12 to 72 Argand circle with explicit outer/inner and quarter-tick fractions](diagrams/fig13a_notebook_page1_clean.png)

> **How to Read Figure 1A (Notebook Page 1):**
> - **Left Panel (Algebraic Simplification & Factor Checks):** Starts with the degree-2 rational expression $`\frac{x^2 - 9}{x^2 - x - 6}`$, factors numerator ($`x^2 - 9 = (x - 3)(x + 3)`$) and denominator ($`x^2 - x - 6 = (x - 3)(x + 2)`$), cancels the common factor $`(x - 3)`$ (leaving a removable hole at $`x = 3`$ where the curve approaches $`\frac{6}{5} = 1.2`$), and arrives at the reduced form $`\frac{x + 3}{x + 2}`$ (with vertical pole at $`x = -2`$). Below it sit the two auxiliary sum-and-product checks ($`ax^2 + bx + c`$: "add to $`b`$", "multiply to $`c`$"): $`x^2 - 5x - 14 = (x - 7)(x + 2)`$ and $`x^2 - x - 6 = (x - 3)(x + 2)`$, confirming the shared linear pole factor $`(x + 2)`$ (decoded in full in Figure 1D and Section 2.2).
> - **Right Panel (Initial Argand Circle With Exact Fractions):** Orthogonal axes carry an upward arrow along the positive imaginary axis to **`12/72`** (`0`), with **`6/36`** at the bottom, **`3/18`** at the right, **`9/54`** at the left, and the four diagonal octant fractions **`1.5/9`** (`3/2`), **`4.5/27`**, **`7.5/45`**, **`10.5/63`** — every single pair reducing to the exact invariant fraction $`\frac{h}{6h} = \frac{1}{6}`$ (reciprocal $`6`$) — alongside the fine blue quarter-tick fractions **`.25 (1/4), .50 (1/2), .75 (3/4), 1 (1/6), 1.25 (5/4)`** along the upper-right arc.

### Figure 1B — Notebook Page 2: Full 48-Tick Fraction Wheel, Incremental Step $`\Delta`$, and Limit Definition of the Derivative

![Figure 1B: Clean digital reconstruction of Notebook Page 2 showing the full 48-tick 12 to 72 fraction wheel, clockwise inner spiral loop, 1.5 and 9 radius vector, Section 3.3 finite increment Delta f, and Section 3.4 limit definition of the derivative](diagrams/fig13b_notebook_page2_clean.png)

> **How to Read Figure 1B (Notebook Page 2):**
> - **Left Panel (Complete 48-Tick Fraction Wheel & Origin Match):** Refines Page 1's circle into 48 crisp quarter-hour steps ($`\Delta h = \frac{1}{4}`$ outer, $`\Delta n = \frac{3}{2}`$ inner, $`\Delta \theta = 7.5^\circ`$ per step), displaying both the exact outer/inner `1/6` fraction anchors (**`12/72, 1.5/9, 3/18, 4.5/27, 6/36, 7.5/45, 9/54, 10.5/63`**) and the reduced quarter-tick fractions (`1/4, 1/2, 3/4, 1/6, 5/4, 7/4, 2/12, 9/4, 5/2, 11/4, 13/4, 7/2, 15/4, 4/24`) along the right hemisphere. Inside sit the **clockwise inner spiral loop** and the **red radius vector pointing straight to `1.5/9` (`3/2`, $`45^\circ`$)** — visually anchoring both $`f(0) = \frac{3}{2} = 1.5`$ (vector target) and $`\lvert f'(0)\rvert = \frac{1}{4} = 0.25`$ (exact quarter-tick step).
> - **Right Panel — Step Forms & Section 3.3 (Finite Increment $`\Delta f`$ & Approach to $`1`$):** Pairs the additive and multiplicative step laws ($`H = h + \Delta h`$, $`H = r(1 + \Delta)`$) with the exact closed-form increment $`\Delta f = f(z + \Delta z) - f(z) = \frac{-\Delta z}{(z + 2)(z + \Delta z + 2)}`$, showing how stepping $`z = 0, 1, 2, 3, 6, 12`$ compresses $`f(z) = 1.50, 1.33, 1.25, 1.20, 1.125, 1.071 \to 1`$ while hitting the marked ticks $`f(\infty) = 1`$, $`f(2) = 1.25`$, $`f(0) = 1.5`$, $`f(-1) = 2`$, and $`f(-1.5) = 3`$.
> - **Right Panel — Section 3.4 (Limit Definition of the Derivative):** Replaces $`\Delta x`$ with $`h`$ and evaluates $`f'(x) = \lim_{h \to 0} \frac{f(x + h) - f(x)}{h} = \frac{-1}{(x + 2)^2}`$ by canceling the $`0/0`$ factor $`h`$ (the exact same algebraic hole-removal move used to cancel $`(x - 3)`$ on Page 1). Stepping $`h = 1, 0.5, 0.25, 0.1, 0.01 \to 0`$ at $`x = 0`$ converges straight to $`f'(0) = -0.25`$, matching the wheel's exact `0.25` quarter-tick.
> - **Right Panel — Complex Scaling & Contraction:** Because the same algebraic limit holds for complex steps $`h \in \mathbb{C}`$, the derivative modulus $`\lvert f'(z)\rvert = \frac{1}{\lvert z + 2\rvert^2}`$ measures exact local circle scaling everywhere: a $`4\times`$ shrink at $`z = 0`$ ($`\lvert f'(0)\rvert = 0.25`$), infinite stretch at the pole $`z = -2`$ (unrolling $`\lvert z\rvert = 2`$ into a straight line), and $`\lvert f'(z_+)\rvert \approx 0.0917 < 1`$ ($`\sim 11\times`$ contraction per loop) into the attracting fixed point $`z_+ \approx 1.3028`$.

### Figure 1C — Output Curve of $`f(x) = \frac{x + 3}{x + 2} = 1 + \frac{1}{x + 2}`$: Cartesian Complement to the Page 2 Wheel

![Figure 1C: Cartesian output graph of f(x) = (x + 3)/(x + 2) = 1 + 1/(x + 2) complementing Figure 1B with vertical pole at x = -2, removable hole at (3, 1.2), horizontal asymptote at y = 1, fixed-point line y = x, secant-to-tangent derivative at (0, 1.5), and exact Page 2 wheel tick table](diagrams/fig13c_fx_output_complement.png)

> **How to Read Figure 1C (Unfolding the Output of $`f(x)`$ Beside Figure 1B):**
> - **Left Panel (Exact Hyperbola $`y = f(x) = 1 + \frac{1}{x + 2}`$):** Unfolds Figure 1B's circular tick values onto the standard $`(x, y)`$ coordinate plane so every algebraic and calculus feature appears at once: the **vertical pole** at $`x = -2`$, the **horizontal asymptote** at $`y = 1`$ (with the purple shaded gap $`\delta(x) = \frac{1}{x + 2} \to 0`$ narrowing steadily to the right), the **hollow removable hole** at $`(3, 1.2)`$ left behind by canceling $`(x - 3)`$, and the **dashed green identity line $`y = x`$** crossing the hyperbola at both fixed points ($`z_- \approx -2.30`$ repelling and $`z_+ \approx 1.303`$ attracting).
> - **Secant-to-Tangent Geometry at $`(0, 1.5)`$:** Right at the red hero point $`(0, 1.5)`$ (matching Figure 1B's `1.5 / 9` radius vector), the dashed amber secant line for $`h = 1`$ (slope $`-0.167`$) tilts cleanly into the solid red tangent line as $`h \to 0`$ with exact slope $`f'(0) = -0.25`$ — matching Figure 1B's exact `0.25` quarter-tick step.
> - **Right Panel (Direct Output-to-Wheel Mapping & Limit Ladder):** Lists every landmark output $`f(x)`$ alongside its $`6\times`$ inner partner $`6 \cdot f(x)`$ (`0`, `18`, `12`, `9`, `7.8`, `7.5`, `7.2`, `6`) and displays the numerical secant-to-tangent convergence ladder ($`h = 1, 0.5, 0.25, 0.01 \to 0`$), confirming that Figures 1B and 1C are two views of the exact same mathematical structure.

### Figure 1D — Intuition Behind Page 1's Auxiliary Quadratic Checks & Shared Pole Lock

![Figure 1D: Geometric and algebraic intuition of the two auxiliary quadratic checks x^2 - 5x - 14 = (x - 7)(x + 2) and x^2 - x - 6 = (x - 3)(x + 2), showing both parabolas and their Euclidean GCD difference 4(x + 2) intersecting at the shared pole x = -2](diagrams/fig13d_auxiliary_quadratic_intuition.png)

> **How to Read Figure 1D (Why Those Two Auxiliary Quadratics Sit Beneath the Fraction):**
> - **Left Panel (Four-Step Factoring Intuition):** Explains why the author paused after writing the reflex slip $`x(x - 1 - 6)`$, rebuilt the opposite-sign Vieta compass ("add to $`b`$", "multiply to $`c`$"), calibrated first on the wider-gap twin $`x^2 - 5x - 14 = (x - 7)(x + 2)`$ (`7 - 2 = 5`), and then applied the exact same $`(x + 2)`$ lock to the target denominator $`x^2 - x - 6 = (x - 3)(x + 2)`$ (`3 - 2 = 1`).
> - **Right Panel (Parabolas & Hidden Euclidean GCD Proof):** Plots both curves $`y_1 = x^2 - 5x - 14`$ (blue) and $`y_2 = x^2 - x - 6`$ (teal) together with their linear difference $`y_2 - y_1 = 4(x + 2)`$ (dashed amber). All three cross the $`x`$-axis simultaneously at the **red shared pole $`x = -2`$**, visually certifying $`\gcd(y_1, y_2) = (x + 2)`$ while separating the removable hole $`x = 3`$ and the auxiliary calibration root $`x = 7`$.

---

## 2. Conclusions & Mathematical Bridge: Drawing the Fractal Relationship Between the Algebraic Expression and the Complex Number Plane

Moving directly from elementary quadratic factoring on a sheet of paper to a finely graduated circle in the complex plane establishes a concrete geometric bridge. The overarching conclusion is that **once a rational algebraic expression is read as a circle-preserving map acting on the extended complex number plane $`\Phi = \mathbb{C} \cup \{\infty\}`$, the drawn Argand circle becomes the exact visual mechanism linking pure algebra to fractal geometry.**

### 2.1 Algebraic Reduction & Singularity Structure (From Formula to Complex Map)

Starting with the degree-2 rational expression from Figure 1A, factoring numerator and denominator exposes both its hidden cancellation and its infinite pole before a single curve is plotted:

```math
R(x) = \frac{x^2 - 9}{x^2 - x - 6} = \frac{(x - 3)(x + 3)}{(x - 3)(x + 2)}.
```

The algebra immediately separates two distinct singularities (confirmed by the auxiliary factor checks $`x^2 - 5x - 14 = (x - 7)(x + 2)`$ and $`x^2 - x - 6 = (x - 3)(x + 2)`$):

- **Removable hole at $`x = 3`$:** Canceling the common linear factor $`(x - 3)`$ removes the $`0/0`$ indeterminate form while preserving the domain restriction $`x \ne 3`$, where the expression approaches the finite height $`\lim_{x \to 3} R(x) = \frac{6}{5} = 1.2`$.
- **Vertical pole at $`x = -2`$:** The surviving denominator factor $`(x + 2)`$ vanishes at $`x = -2`$, sending output magnitudes to $`\infty`$.

Promoting the real variable $`x`$ to a complex variable $`z \in \Phi = \mathbb{C} \cup \{\infty\}`$ (with finite points $`z = a + bi`$) turns the reduced expression into a **Möbius transformation** written in shift–invert–shift form:

```math
f(z) = \frac{z + 3}{z + 2} = 1 + \frac{1}{z + 2} \qquad (\text{on } \Phi:\; f(-2) = \infty,\; f(\infty) = 1;\; z = 3 \text{ removable hole of } R).
```

### 2.2 Intuition Behind the Auxiliary Quadratic Checks (Figure 1D)

At first glance, the two standalone factorizations sitting beneath the main fraction on Page 1 — $`x^2 - 5x - 14 = (x - 7)(x + 2)`$ and $`x^2 - x - 6 = (x - 3)(x + 2)`$ — might look like routine scratch work. Looking closely at their structure reveals a clean five-step mathematical intuition:

1. **Catching the Common-Factor Trap (Immediate Self-Correction):** On the top line of Page 1, pulling $`x`$ out of the denominator $`x^2 - x - 6`$ produced the momentary slip $`x(x - 1 - 6)`$. Expanding mentally immediately breaks it ($`x(x - 7) = x^2 - 7x \ne x^2 - x - 6`$, because the constant $`-6`$ carries no factor of $`x`$). Stepping down the page to run structured quadratic checks resets the factoring engine before returning to finish the cancellation.
2. **Vieta's Opposite-Sign Compass ("Add to $`b`$", "Multiply to $`c`$"):** Lining up $`(x + p)(x + q) = x^2 + (p + q)x + pq`$ directly beneath $`ax^2 + bx + c`$ (with $`a = 1`$) exposes two rigid sign laws:
   - Because $`c < 0`$ in both quadratics ($`-14 < 0`$ and $`-6 < 0`$), the integers $`p`$ and $`q`$ **must have opposite signs** (one negative, one positive).
   - Because $`b < 0`$ in both ($`-5 < 0`$ and $`-1 < 0`$), the **negative number has the larger magnitude**, so $`\lvert b\rvert`$ measures the exact *gap* between their sizes while $`\lvert c\rvert`$ locks their *product*.
3. **Calibration Before Execution on One Shared Family:** Both quadratics belong to the exact same one-parameter family anchored at the surviving factor $`(x + 2)`$:

```math
(x - r)(x + 2) \;=\; x^2 - (r - 2)x - 2r.
```

   - Setting $`r = 7`$ first yields $`x^2 - 5x - 14 = (x - 7)(x + 2)`$, where the wide gap (`7 - 2 = 5`) and unmistakable product (`7 × 2 = 14`) calibrate the opposite-sign Vieta instinct cleanly.
   - Applying the exact same $`(x + 2)`$ lock to the tighter gap $`r = 3`$ (`3 - 2 = 1`, `3 × 2 = 6`) then seals the target denominator $`x^2 - x - 6 = (x - 3)(x + 2)`$ without hesitation.
4. **Hidden Euclidean GCD Proof Isolating the Pole $`z = -2`$:** Subtracting the two quadratics eliminates $`x^2`$ immediately and collapses to a single linear multiple of $`(x + 2)`$:

```math
(x^2 - x - 6) - (x^2 - 5x - 14) \;=\; 4x + 8 \;=\; 4(x + 2).
```

   That single line proves $`\gcd(x^2 - 5x - 14,\; x^2 - x - 6) = (x + 2)`$ — geometrically visible in Figure 1D where both parabolas and the line $`y = 4(x + 2)`$ intersect on the $`x`$-axis at the **shared invariant pole $`x = -2`$** that drives $`f(z) = 1 + \frac{1}{z + 2}`$. Notice too how the four odd octant steps around the `12 : 72` Argand clock ($`1\times, 3\times, 5\times, 7\times`$ of `1.5/9`) give `1.5/9`, `4.5/27` (mirroring hole $`r = 3`$), `7.5/45` (mirroring $`\lvert b\rvert = 5`$), and `10.5/63` (mirroring auxiliary root $`r = 7`$).
5. **Direct Seed of Stage 1 Eisenstein Factoring:** Testing a cleaner twin polynomial that shares a structural linear factor via Vieta's sum-and-product relations is the exact elementary instinct that scales into Stage 1's cubic splitting $`A^3 + B^3 = (A + B)(A + \omega B)(A + \omega^2 B)`$ over $`\mathbb{Z}[\omega]`$, where Vieta's laws force $`1 + \omega + \omega^2 = 0`$ and $`1 \cdot \omega \cdot \omega^2 = 1`$.

### 2.3 The Geometric Bridge: Why the Graduated Argand Circle Connects Algebra to Complex Dynamics

Written as $`f(z) = 1 + \frac{1}{z + 2}`$, every algebraic symbol corresponds to an exact geometric motion on the 2D complex number plane:

1. **Shift ($`z \mapsto z + 2`$):** Translate the complex plane $`2`$ units right so the pole sits at the origin.
2. **Circle inversion ($`u \mapsto \frac{1}{u}`$):** Reflect points across the unit circle (swapping interior and exterior while flipping angles across the real axis).
3. **Shift ($`v \mapsto v + 1`$):** Translate the inverted plane $`1`$ unit right so $`z \to \infty`$ lands on the finite anchor $`w = 1`$.

Because translations and inversions are **conformal** (they preserve local angles) and map **generalized circles** (ordinary circles or straight lines) to generalized circles, a circle on the Argand plane is the natural geometric canvas for $`f(z)`$. Placing the dual-scale `12 : 72` wheel beside the factoring — complete with quarter-hour steps ($`\Delta h = 0.25`$), the clockwise inner spiral loop, and the `1.5 / 9` radius vector — physically draws the bridge between algebra and complex geometry: the circle serves as the **seed object** whose radii, angular steps, and marked outputs ($`f(0) = 1.5`$, $`f(2) = 1.25`$, $`f(-1) = 2`$, $`f(-1.5) = 3`$) track how $`f(z)`$ bends, contracts, and nests circles across $`\Phi`$.

### 2.4 Core Conclusions: Two Exact Routes from This Bridge to Fractal Geometry

Treating the formula dynamically as a map acting repeatedly on $`\Phi`$ leads to two complementary fractal conclusions (visualized quantitatively in Section 4 and Figure 3):

1. **Degree-2 Rational Dynamics Generate Fractal Julia Sets:**
   On its own, the reduced degree-1 Möbius map $`f(z) = \frac{z + 3}{z + 2}`$ has smooth hyperbolic dynamics — orbits repel from $`z_- \approx -2.3028`$ and contract cleanly into the attracting fixed point $`z_+ \approx 1.3028`$. However, the **unreduced expression** $`\frac{z^2 - 9}{z^2 - z - 6}`$ is a **degree-2 rational map**. Any small complex perturbation $`\varepsilon \ne 0`$ that breaks exact $`(z - 3)`$ cancellation restores genuine degree-2 iteration via $`R_\varepsilon(z) = \frac{z^2 - 9 + \varepsilon}{z^2 - z - 6}`$. Under repeated application of $`R_\varepsilon`$, the two poles ($`z = -2`$ and $`z = 3`$) fold preimages endlessly across every scale, and coloring the complex plane by orbit escape or basin convergence reveals a **self-similar fractal Julia set**.
2. **Conformal Circle Preservation Generates Self-Similar Circle Constellations:**
   Because Möbius maps preserve the family of circles conformally, repeatedly applying $`f(z)`$ alongside inversions or the rotational symmetries encoded on the `12 : 72` clock (such as 6-fold and 12-fold turns) recursively packs shrunken copies of the seed circle inside and around itself. In the iteration limit, these nested and tangent circle families build **Apollonian- and Schottky-type self-similar constellations** whose limit set is fractal. The single graduated circle drawn in Figures 1A and 1B is the geometric seed of that process, and its numerical labels mark the opening coordinates along the bridge.

---

## 3. Exact Mapping: How Every Number on the Circle Relates to the Expression

Examining the exact numerical pairs on Figure 1A and Figure 1B uncovers a precise `6 : 1` dual-scale structure and reveals that key evaluations of $`f(z) = \frac{z + 3}{z + 2}`$ land directly on the author's marked ticks.

### Figure 2 — Dual-Scale `12 : 72` Clock Circle Mapped onto the Exact Möbius Action of $`f(z)`$

![Figure 2: Dual-scale 12 to 72 clock circle mapped directly onto the exact Mobius action of f(z) = (z + 3)/(z + 2)](diagrams/fig13_clock_circle_to_mobius_map.png)

> **How to Read Figure 2 (Connecting Every Number on the Circle to $`f(z) = \frac{z + 3}{z + 2}`$):**
> - **Left Panel (Exact `6 : 1` Dual-Scale Law):** Every outer-inner pair around the circle obeys $`n_{\mathrm{inner}} = 6 \cdot h_{\mathrm{outer}}`$. Because a full turn is $`360^\circ`$, each inner unit spans $`360^\circ / 72 = 5^\circ`$, each outer hour spans $`30^\circ`$, each octant spans $`45^\circ`$ (`1.5` outer = `9` inner), and each of the 48 fine quarter-ticks spans $`7.5^\circ`$ (`0.25` outer = `1.5` inner). The red radius vector from Figure 1B points straight to **`1.5 / 9`** — matching the exact origin evaluation $`f(0) = \frac{3}{2} = 1.5`$ and its inner partner $`6 \times 1.5 = 9`$.
> - **Right Panel (Exact Möbius Action in the $`w`$-Plane):** Rewriting $`f(z) = \frac{z + 3}{z + 2} = 1 + \frac{1}{z + 2}`$ decomposes the map into a shift ($`+2`$), a circle inversion ($`u \mapsto 1/u`$), and a shift ($`+1`$). As the radius $`R`$ increases in steps ($`R = 1, 3, 6, 12`$), the image circles contract smoothly onto $`w = 1`$, while the critical circle $`\lvert z\rvert = 2`$ (which passes through the pole $`z = -2`$) unrolls into the exact vertical orange dashed line $`\mathrm{Re}(w) = 1.25`$.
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
| $`z \to \infty`$ | **$`1`$** | $`6`$ | Exact **`1`** tick (horizontal asymptote approached as $`z`$ grows) |
| $`z \to 3`$ (hole) | **$`\frac{6}{5} = 1.2`$** | $`7.2`$ | Removable hole height, right beside the **`1.25`** tick |
| $`z = 2`$ | **$`\frac{5}{4} = 1.25`$** | $`7.5`$ | Exact **`1.25`** tick (and $`f(2i) = 1.25 - 0.25i`$) |
| $`z = z_+`$ | **$`\frac{-1+\sqrt{13}}{2} \approx 1.3028`$** | $`7.82`$ | **Attracting fixed point** nestled between **`1.25`** and **`1.5`** |
| $`z = 1`$ | **$`\frac{4}{3} \approx 1.3333`$** | $`8.0`$ | One-third of the way from **`1.25`** to **`1.5`** |
| $`z = 0`$ | **$`\frac{3}{2} = 1.5`$** | **`9`** | **Exact Figure 1B radius vector target (`1.5 / 9`)** |
| $`z = -1`$ | **$`2`$** | $`12`$ | Exact **`2`** tick on Figure 1B |
| $`z = -1.5`$ | **$`3`$** | **`18`** | Exact **`3 / 18`** east axis |
| $`z = -2`$ (pole) | $`\infty`$ | $`\infty`$ | Vertical asymptote / pole of $`f(z)`$ |

### 3.3 The Function's Incremental Increase ($`\Delta`$) and Step-by-Step Approach

To see exactly what is happening as you step around the wheel and feed values into the rational function, track the **incremental increase $`\Delta`$** in both places:

1. **Clock-wheel increments (Figure 1B):**
   Moving clockwise one tick at a time advances the outer reading additively ($`H = h + \Delta h`$) and scales multiplicatively ($`H = r(1 + \Delta)`$):

```math
\Delta h = 0.25, \qquad \Delta n = 6\,\Delta h = 1.5, \qquad \Delta \theta = 7.5^\circ \quad (\text{48 steps per full turn}).
```

   Every 6 ticks complete one octant: $`6 \times 0.25 = 1.5`$ outer ($`6 \times 1.5 = 9`$ inner, $`45^\circ`$).

2. **Exact function increment $`\Delta f`$ when the input increases by $`\Delta z`$:**
   Using $`f(z) = \frac{z + 3}{z + 2} = 1 + \frac{1}{z + 2}`$, shifting the input from $`z`$ to $`z + \Delta z`$ changes the output by an exact closed-form increment:

```math
\Delta f \;=\; f(z + \Delta z) - f(z) \;=\; \frac{1}{(z + \Delta z) + 2} - \frac{1}{z + 2} \;=\; \frac{-\Delta z}{(z + 2)(z + \Delta z + 2)}.
```

   Dividing by $`\Delta z`$ and letting the step size shrink ($`\Delta z \to 0`$) recovers the exact Calc 1 instantaneous rate of change:

```math
\frac{\Delta f}{\Delta z} \;=\; \frac{-1}{(z + 2)(z + \Delta z + 2)} \;\longrightarrow\; f'(z) = \frac{-1}{(z + 2)^2}.
```

3. **How $`f(z)`$ approaches $`1`$ step-by-step as $`z`$ increases (shrinking gap $`\delta(z) = f(z) - 1 = \frac{1}{z + 2}`$):**

| Input Step $`z`$ | Increment $`\Delta z`$ | Output $`f(z) = 1 + \frac{1}{z + 2}`$ | Output Change $`\Delta f`$ | Remaining Gap to $`1`$ ($`\frac{1}{z + 2}`$) |
| :---: | :---: | :---: | :---: | :---: |
| $`0`$ | — | $`1.5000`$ | — | $`+0.5000`$ |
| $`1`$ | $`+1`$ | $`1.3333`$ | $`-0.1667`$ | $`+0.3333`$ |
| $`2`$ | $`+1`$ | $`1.2500`$ | $`-0.0833`$ | $`+0.2500`$ |
| $`3`$ *(hole)* | $`+1`$ | $`1.2000`$ | $`-0.0500`$ | $`+0.2000`$ |
| $`6`$ | $`+3`$ | $`1.1250`$ | $`-0.0750`$ | $`+0.1250`$ |
| $`12`$ | $`+6`$ | $`1.0714`$ | $`-0.0536`$ | $`+0.0714`$ |

   Notice the clear geometric pattern: because the denominator $`(z + 2)(z + \Delta z + 2)`$ grows quadratically with $`z`$, **each equal step $`\Delta z`$ produces a smaller and smaller drop $`\Delta f`$**, smoothly compressing the gap $`\frac{1}{z + 2} \to 0`$ so $`f(z)`$ approaches $`1`$ without ever crossing it.

### 3.4 The Limit Definition of the Derivative for $`f(x) = \frac{x + 3}{x + 2}`$ (Step by Step)

Replacing the step symbol $`\Delta x`$ with the classic Calculus 1 letter $`h`$ turns the average rate of change $`\frac{\Delta f}{\Delta x}`$ into the **limit definition of the derivative**:

```math
f'(x) \;=\; \lim_{h \to 0} \frac{f(x + h) - f(x)}{h}.
```

Geometrically, $`\frac{f(x + h) - f(x)}{h}`$ is the slope of the secant line connecting $`(x, f(x))`$ to a nearby point $`(x + h, f(x + h))`$. Plugging $`h = 0`$ directly gives $`\frac{0}{0}`$ (indeterminate) — the **exact same removable-hole obstacle** you solved on Page 1 when canceling $`(x - 3)`$ from $`\frac{x^2 - 9}{x^2 - x - 6}`$. Watch how pure algebra cancels $`h`$ in five clean steps:

1. **Substitute $`x + h`$ into the reduced form $`f(x) = \frac{x + 3}{x + 2} = 1 + \frac{1}{x + 2}`$:**

```math
f(x + h) = 1 + \frac{1}{x + h + 2}, \qquad f(x) = 1 + \frac{1}{x + 2}.
```

2. **Subtract $`f(x + h) - f(x)`$ (the constant $`1`$ cancels immediately):**

```math
f(x + h) - f(x) = \left(1 + \frac{1}{x + h + 2}\right) - \left(1 + \frac{1}{x + 2}\right) = \frac{1}{x + h + 2} - \frac{1}{x + 2}.
```

3. **Combine over the common denominator $`(x + 2)(x + h + 2)`$:**

```math
f(x + h) - f(x) = \frac{(x + 2) - (x + h + 2)}{(x + 2)(x + h + 2)} = \frac{-h}{(x + 2)(x + h + 2)}.
```

4. **Divide by $`h`$ and cancel the common factor $`h`$ (valid for every $`h \ne 0`$):**

```math
\frac{f(x + h) - f(x)}{h} = \frac{-h}{h\,(x + 2)(x + h + 2)} = \frac{-1}{(x + 2)(x + h + 2)} \qquad (h \ne 0).
```

5. **Let the step shrink to zero ($`h \to 0`$) now that the $`0/0`$ hole is removed:**

```math
f'(x) = \lim_{h \to 0} \frac{-1}{(x + 2)(x + h + 2)} = \frac{-1}{(x + 2)(x + 0 + 2)} = \frac{-1}{(x + 2)^2}.
```

#### Watching $`h \to 0`$ Numerically at the Origin $`x = 0`$ (Where $`f(0) = 1.5`$)

Evaluating the exact derivative at $`x = 0`$ gives $`f'(0) = \frac{-1}{(0 + 2)^2} = -\frac{1}{4} = -0.25`$ — whose magnitude **`0.25`** matches the exact quarter-tick increment marked on Figure 1A and Figure 1B. Stepping $`h`$ down toward $`0`$ shows the secant slope converging cleanly onto $`-0.25`$:

| Step Size $`h`$ | Output $`f(0 + h) = 1 + \frac{1}{2 + h}`$ | Increment $`\Delta f = f(h) - 1.5`$ | Secant Slope $`\frac{f(h) - f(0)}{h} = \frac{-1}{2(2 + h)}`$ |
| :---: | :---: | :---: | :---: |
| $`1.00`$ | $`1.33333`$ | $`-0.16667`$ | $`-0.16667`$ |
| $`0.50`$ | $`1.40000`$ | $`-0.10000`$ | $`-0.20000`$ |
| $`0.25`$ | $`1.44444`$ | $`-0.05556`$ | $`-0.22222`$ |
| $`0.10`$ | $`1.47619`$ | $`-0.02381`$ | $`-0.23810`$ |
| $`0.01`$ | $`1.49751`$ | $`-0.00249`$ | $`-0.24876`$ |
| $`h \to 0`$ | $`\longrightarrow 1.50000`$ | $`\longrightarrow 0`$ | **$`f'(0) = -0.25000`$** |

#### Why This Limit Definition Matters on the Complex Plane

Because steps 1–5 use purely algebraic identities, the exact same derivation works when $`h \in \mathbb{C}`$ approaches $`0`$ from **any direction in the 2D complex plane** (making $`f(z)`$ holomorphic everywhere except the pole $`z = -2`$). Geometrically, the modulus $`\lvert f'(z)\rvert = \frac{1}{\lvert z + 2\rvert^2}`$ tells you the exact **local circle-scaling factor** at $`z`$:
- Around $`z = 0`$, tiny circles shrink by $`\lvert f'(0)\rvert = 0.25`$ (fourfold contraction in radius).
- Around the attracting fixed point $`z_+ \approx 1.3028`$, tiny circles shrink by $`\lvert f'(z_+)\rvert \approx 0.0917 < 1`$ every iteration — proving rigorously why the nested orbits contract toward $`z_+`$.
- Near the pole $`z = -2`$, $`\lvert f'(z)\rvert \to \infty`$, stretching circles arbitrarily wide (and unrolling $`\lvert z\rvert = 2`$ into a straight line).

### 3.5 Exact Circle-to-Circle Action of $`f(z)`$ as Radius $`R`$ Increases by $`\Delta R`$

- **$`\lvert z\rvert = 1`$ (unit circle):** Maps to the circle centered at $`\frac{5}{3} \approx 1.667`$ with radius $`\frac{1}{3}`$ (real diameter $`[\frac{4}{3}, 2]`$).
- **$`\lvert z\rvert = 2`$ (passes through the pole $`z = -2`$):** Unrolls into the **exact vertical straight line** $`\mathrm{Re}(w) = 1.25`$, passing through $`f(2) = 1.25`$ and $`f(2i) = 1.25 - 0.25i`$.
- **$`\lvert z\rvert = 3`$ (passes through the removable hole $`z = 3`$ and zero $`z = -3`$):** Maps to the circle centered at $`0.6`$ with radius $`0.6`$ (real diameter $`[0, 1.2]`$).
- **$`\lvert z\rvert = 6`$ (bottom anchor):** Maps to the circle centered at $`0.9375`$ with radius $`0.1875`$ (real diameter $`[0.75, 1.125]`$ — spanning **`.75`** across **`1`**).
- **$`\lvert z\rvert = 12`$ (top anchor):** Maps to the tight circle centered at $`0.9857`$ with radius $`0.0857`$ (real diameter $`[0.90, 1.0714]`$). With every outward radius increment $`\Delta R`$, the image circle shrinks tighter around $`w = 1`$.

---

## 4. From Rational Map to Fractal Geometry: Iterative Approach & Two Fractal Routes

### 4.1 Iterative Approach to the Attracting Fixed Point $`z_+`$

Solving $`f(z) = z`$ isolates the exact fixed points under repeated iteration $`z_{n+1} = f(z_n)`$:

```math
\frac{z + 3}{z + 2} = z \iff z^2 + z - 3 = 0 \implies z_{\pm} = \frac{-1 \pm \sqrt{13}}{2}.
```

At the **attracting fixed point** $`z_+ = \frac{-1 + \sqrt{13}}{2} \approx 1.30278`$, the local stretch factor is $`\lvert f'(z_+)\rvert = \frac{1}{(z_+ + 2)^2} \approx 0.0917 < 1`$, while at the **repelling fixed point** $`z_- = \frac{-1 - \sqrt{13}}{2} \approx -2.30278`$, $`\lvert f'(z_-)\rvert \approx 10.908 > 1`$.

Starting from $`z_0 = 0`$, look at how each iterative jump $`\Delta_n = z_{n+1} - z_n`$ flips sign and contracts by roughly $`11\times`$ per step:

| Iteration $`n`$ | Current Point $`z_n`$ | Step Jump $`\Delta_n = z_{n+1} - z_n`$ | Distance to $`z_+`$ ($`z_n - z_+`$) |
| :---: | :---: | :---: | :---: |
| $`0`$ | $`0.00000`$ | $`+1.50000`$ | $`-1.30278`$ |
| $`1`$ | $`1.50000`$ | $`-0.21429`$ | $`+0.19722`$ |
| $`2`$ | $`1.28571`$ | $`+0.01863`$ | $`-0.01706`$ |
| $`3`$ | $`1.30435`$ | $`-0.00172`$ | $`+0.00157`$ |
| $`4`$ | $`1.30263`$ | $`+0.00016`$ | $`-0.00014`$ |
| $`5`$ | $`1.30279`$ | $`-0.00001`$ | $`+0.00001`$ |

Because a single degree-1 Möbius map has smooth attracting and repelling dynamics on its own, **two classical extensions** turn this notebook setup into genuine fractal geometry:

### Figure 3A — Original Fractal Bridge: Degree-2 Perturbed Julia Set & Clean 3-Level 6-Fold Circle Packing

![Figure 3A: Original two-route fractal bridge — degree-2 perturbed rational Julia set and clean 3-level nested 6-fold self-similar circle packing](diagrams/fig14_rational_map_to_fractal_bridge.png)

> **How to Read Figure 3A (Original Seed Geometry of Both Fractal Routes):**
> - **Left Panel (Route 1 — Degree-2 Perturbed Rational Julia Set):** Before canceling $`(z - 3)`$, the original expression on Figure 1A has degree $`2`$: $`\frac{z^2 - 9}{z^2 - z - 6}`$. Adding a complex perturbation $`\varepsilon`$ that breaks exact cancellation restores genuine degree-2 rational dynamics:
>   $`R_\varepsilon(z) = \frac{z^2 - 9 + \varepsilon}{z^2 - z - 6}`$.
>   The left panel plots the original numerical iteration landscape of $`R_\varepsilon(z)`$ (at $`\varepsilon = -6.25 + 0.75i`$, period-7 attracting cycle). Color bands track how many steps each complex starting point takes to approach the cycle; the dark and crimson web separating the bright circular basins is the **fractal Julia set**, where the two poles $`z = -2`$ and $`z = 3`$ endlessly fold preimages back onto themselves at every scale.
> - **Right Panel (Route 2 — Clean 3-Level 6-Fold Self-Similar Circle Packing):** Because Möbius transformations preserve circles conformally, combining $`f(z)`$ with the 6-fold / 12-hour rotational symmetries of the `12 : 72` wheel generates a pure **Kleinian / Schottky circle family** — shown here in its clean bare 3-level seed geometry (6 outer blue rings around a central teal/gold core, echoing Page 2's inner loop) before mounting onto the Argand clock axes.
> - **Bottom Navy Bridge (Direct Ancestor of the SVH Beal Program):** Every foundational idea in Stages 0 through 2 of our Beal Conjecture journey appears here in seed form.

### Figure 3B — High-Resolution Julia Set & 4-Level Fractal Seated on the `12 : 72` Argand Clock

![Figure 3B: High-resolution smooth degree-2 rational Julia set paired with the 4-level 6-fold self-similar fractal mounted inside the 12-hour to 72-unit Argand clock showing 12 (72) and 6 (36)](diagrams/fig14a_fractal_bridge_highres_clock.png)

> **How to Read Figure 3B (High-Resolution Upgrade & First Clock Mount):**
> - **Left Panel (Smooth High-Resolution Julia Web):** Re-renders $`R_\varepsilon(z) = \frac{z^2 - 9 + \varepsilon}{z^2 - z - 6}`$ at full Retina resolution, sharpening the intricate fractal boundary threading cleanly around both active poles ($`z = -2`$ and $`z = 3`$).
> - **Right Panel (4-Level Fractal Inside the Dual-Scale Clock):** Expands Figure 3A's 3-level packing to 4 full generations (`400` nested circles + `2,401` fourth-level seeds) and seats it directly inside the `12 : 72` Argand clock — pairing outer hours `1`–`12` with inner badges `6`–`72` and highlighting **`12 (72)`** at the north lobe and **`6 (36)`** at the south lobe.

### Figure 3C — Complete Fraction Clock Atlas: Whole Fractal Inside the Full `12 : 72` Argand Clock (All 12 Outer/Inner Fractions `1/6` through `12/72`)

![Figure 3C: Complete 4-level 6-fold self-similar circle fractal and degree-2 rational Julia backdrop mounted directly inside the full 12-hour to 72-unit Argand clock showing every outer/inner fraction from 1/6 through 12/72 and highlighting 6/36 and 12/72](diagrams/fig14b_whole_fractal_argand_clock.png)

> **How to Read Figure 3C (Mounting the Whole Fractal Inside the Full `12 : 72` Argand Clock):**
> - **Left Panel (Whole 4-Level Fractal Inside the Complete `12 : 72` Clock):** Places the entire 4-generation self-similar 6-fold circle fractal (`1 + 7 + 49 + 343 = 400` nested circles plus `2,401` fourth-generation points) over a subtle degree-2 Julia web backdrop directly inside the full dual-scale Argand clock. Every single hour of the outer 12-hour scale (`1` through `12`) appears paired with its exact $`6\times`$ inner partner (`6` through `72`) as an explicit fraction **`h / 6h = 1/6`** — highlighting **`6/36`** at 6 o'clock (south lobe) and **`12/72`** at 12 o'clock (north lobe), together with the 4 octant fractions (`1.5/9`, `4.5/27`, `7.5/45`, `10.5/63`), all 48 quarter-ticks, and the red `1.5/9` (`f(0) = 3/2`) radius vector.
> - **Right Panel (Full 12-Hour Lock & Exact Fractal Scaling Law):** Every even hour (`12/72`, `2/12`, `4/24`, **`6/36`**, `8/48`, `10/60`) marks the exact tangent contact point of one of the six primary fractal lobes (each of radius $`R/3`$, scale `4 : 24`), while every odd hour (`1/6`, `3/18`, `5/30`, `7/42`, `9/54`, `11/66`) aligns with the tangent seam between neighboring lobes. The central circle of radius $`R/3`$ mirrors Page 2's inner loop and repeats the entire 7-disk clock recursively at scales $`R/3, R/9, R/27, R/81`$, yielding the exact self-similar Hausdorff dimension:

```math
D \;=\; \frac{\ln 7}{\ln 3} \;\approx\; 1.77124 \qquad \left(\text{7 sub-clocks per level at radius ratio } \frac{1}{3},\text{ preserving } \frac{h}{6h} = \frac{1}{6} \text{ at every scale}\right).
```

#### Complete 12-Hour Outer ↔ 72-Unit Inner Argand Clock Fractal Table

| Outer Hour ($`h`$) | Inner Unit ($`6h`$) | Exact Fraction ($`\frac{h}{6h}`$) | Clockwise Angle | Role on the Whole Fractal Argand Clock |
| :---: | :---: | :---: | :---: | :--- |
| **`1`** | **`6`** | $`\frac{1}{6}`$ | $`30^\circ`$ | Tangent seam 1 (between north & 2 o'clock lobes); asymptote $`f(\infty) = 1`$ |
| **`2`** | **`12`** | $`\frac{2}{12} = \frac{1}{6}`$ | $`60^\circ`$ | **Lobe 2 boundary-edge contact** ($`f(-1) = 2`$; critical pole radius $`\lvert z\rvert = 2`$) |
| **`3`** | **`18`** | $`\frac{3}{18} = \frac{1}{6}`$ | $`90^\circ`$ | East Real axis — tangent seam 2; removable hole $`x = 3`$ ($`f(-1.5) = 3`$) |
| **`4`** | **`24`** | $`\frac{4}{24} = \frac{1}{6}`$ | $`120^\circ`$ | **Lobe 3 boundary-edge contact** (Gen-1 sub-clock scale `4 : 24`) |
| **`5`** | **`30`** | $`\frac{5}{30} = \frac{1}{6}`$ | $`150^\circ`$ | Tangent seam 3 (echoing $`\lvert b\rvert = 5`$ in Check 1) |
| **`6`** | **`36`** | **`6/36 = 1/6`** | $`180^\circ`$ | **South Imaginary axis — Lobe 4 boundary-edge contact**; denominator constant $`-6`$ & exact `6 : 1` multiplier |
| **`7`** | **`42`** | $`\frac{7}{42} = \frac{1}{6}`$ | $`210^\circ`$ | Tangent seam 4 (echoing auxiliary root $`r = 7`$ in $`(x - 7)(x + 2)`$) |
| **`8`** | **`48`** | $`\frac{8}{48} = \frac{1}{6}`$ | $`240^\circ`$ | **Lobe 5 boundary-edge contact** (`48` = total quarter-hour ticks around the wheel) |
| **`9`** | **`54`** | $`\frac{9}{54} = \frac{1}{6}`$ | $`270^\circ`$ | West Real axis — tangent seam 5; numerator square $`9 = 3^2`$ |
| **`10`** | **`60`** | $`\frac{10}{60} = \frac{1}{6}`$ | $`300^\circ`$ | **Lobe 6 boundary-edge contact** |
| **`11`** | **`66`** | $`\frac{11}{66} = \frac{1}{6}`$ | $`330^\circ`$ | Tangent seam 6 |
| **`12`** | **`72`** (`0`) | **`12/72 = 1/6`** | $`0^\circ / 360^\circ`$ | **North Imaginary axis — Lobe 1 boundary-edge contact**; zero anchor $`f(-3) = 0`$ |

---

## 5. Direct Connection to the SVH Beal Conjecture Program

Viewing Figures 1A–1D, 2, and 3A–3C alongside our 12-stage Beal Conjecture curriculum reveals a direct, continuous mathematical line:

1. **Stage 0 ([Mandelbrot Iteration & Boundary Funnels](ALGEBRAIC_JOURNEY_HIGH_SCHOOL_CALCULUS.md#stage-0--the-spark-mandelbrot-iteration-z_n1--z_n2--c--the-boundary-funnel)):** Treating an algebraic formula as an iterated map in $`\mathbb{C}`$ whose derivative $`\lvert f'(z)\rvert`$ separates attracting funnels from escaping orbits.
2. **Stage 1 ([Eisenstein Integers](ALGEBRAIC_JOURNEY_HIGH_SCHOOL_CALCULUS.md#stage-1--eisenstein-integers-mathbbzomega--factoring-intuition), $`\mathbb{Z}[\omega]`$):** Using the exact **6-fold rotational symmetry** of the unit circle (the same `6 : 1` ratio linking the outer `12` clock to the inner `72` wheel) to factor cubes $`A^3 + B^3 = (A + B)(A + \omega B)(A + \omega^2 B)`$ and close the cubic slice $`(3, 3, 3)`$.
3. **Stage 2 ([Modular Clock Math & CRT Sieving](ALGEBRAIC_JOURNEY_HIGH_SCHOOL_CALCULUS.md#stage-2--clock-math-modular-arithmetic-crt--2-adic-parity)):** Wrapping integer arithmetic onto discrete circular clocks so forbidden residues drop out immediately — the geometric idea that scaled all the way to our `482T+` Gen-8 NEON Beal sieve.
