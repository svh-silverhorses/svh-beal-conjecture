# From a High-School Fraction to Complex-Plane Fractals: The Dual-Scale Clock, the Limit Derivative, and the Bridge to $`\Phi`$

*How one factored rational expression, a 48-tick `12 : 72` wheel, and the Calculus 1 limit definition of the derivative reveal how elementary algebra transforms into Möbius geometry and fractal dynamics*

**SVH ✧ Silver Horses — ⚜ The Philosophers**
**Author:** Jonathan Pyles (Independent Researcher, SVH — Silver Horses)
**Date:** December 14, 2026
**Companion References:** [Dual-Scale Circle Study Guide](FRACTAL_BRIDGE_COMPLEX_CIRCLE_NOTES.md) · [High School Algebra + Calculus Guide](ALGEBRAIC_JOURNEY_HIGH_SCHOOL_CALCULUS.md) · [12-Stage Master Study Notes](ALGEBRAIC_JOURNEY_MASTER_NOTES.md) · [Mathlib4 & arXiv Roadmap](MATHLIB_ARXIV_ROADMAP.md)

---

Nearly every algebra student meets a fraction like

```math
R(x) = \frac{x^2 - 9}{x^2 - x - 6}
```

early in high school, factors top and bottom, draws a quick slash through the common term $`(x - 3)`$, writes down the simplified answer, and turns the page.

Yet that single cancellation hides one of the richest bridges in mathematics. When you stop treating a rational expression as a static arithmetic problem and instead read it as a **geometric map acting on circles in the extended complex plane $`\Phi = \mathbb{C} \cup \{\infty\}`$**, every piece of the textbook toolkit snaps into focus at once. The canceled factor leaves a measurable hole. The surviving denominator creates a pole that unrolls circles into straight lines. The Calculus 1 limit definition of the derivative removes a second $`0/0`$ obstacle using the exact same algebraic maneuver — and its numerical value at the origin lands right on the quarter-tick grid of a `12 : 72` clock circle. Push one step further by breaking exact cancellation or pairing the map with the wheel's rotational symmetries, and a high-school fraction flowers into genuine fractal geometry.

This article traces that entire arc from start to finish — from a pair of handwritten notebook pages to exact Cartesian curves, conformal circle maps on $`\Phi`$, and real numerically computed rational Julia sets.

### Quick Reading Key

| Symbol | Spoken Name | Plain-English Meaning |
| :--- | :--- | :--- |
| $`\mathbb{C}`$ / $`\Phi`$ | "complex plane" / "extended complex plane (capital Phi)" | 2D numbers $`z = a + bi`$, extended with $`\infty`$ to form $`\Phi = \mathbb{C} \cup \{\infty\}`$ |
| $`f(z) = \frac{z + 3}{z + 2}`$ | "Möbius map $`f`$ of $`z`$" | A circle-preserving rational transformation on $`\Phi`$ |
| $`\Delta,\; h`$ | "incremental step (delta / $`h`$)" | A finite step added to a wheel tick or function input |
| $`f'(x) = \lim_{h \to 0}\frac{f(x+h)-f(x)}{h}`$ | "limit definition of the derivative" | Exact instantaneous slope found by canceling $`h`$ and letting $`h \to 0`$ |
| $`\lvert f'(z)\rvert`$ | "local scaling factor" | How much $`f`$ shrinks ($`< 1`$) or stretches ($`> 1`$) tiny circles near $`z`$ |
| $`z_+,\; z_-`$ | "attracting and repelling fixed points" | Solutions of $`f(z) = z`$ where repeated orbits settle in or escape |

---

## 1. The Hidden Hole and the Pole: Why Canceling $`(x - 3)`$ Is Only Half the Story

The journey begins with elementary quadratic factoring. The numerator $`x^2 - 9`$ is a difference of two squares, and the denominator $`x^2 - x - 6`$ splits via the sum-and-product rule ("two integers adding to $`-1`$ and multiplying to $`-6`$"):

```math
R(x) = \frac{x^2 - 9}{x^2 - x - 6} = \frac{(x - 3)(x + 3)}{(x - 3)(x + 2)}.
```

Running a pair of quick auxiliary checks ($`x^2 - 5x - 14 = (x - 7)(x + 2)`$ alongside $`x^2 - x - 6 = (x - 3)(x + 2)`$) locks down the linear factor $`(x + 2)`$. Canceling the matching $`(x - 3)`$ leaves the compact rational function

```math
f(x) = \frac{x + 3}{x + 2} = 1 + \frac{1}{x + 2}.
```

That final rewrite — splitting $`\frac{x + 3}{x + 2}`$ into $`1 + \frac{1}{x + 2}`$ — is the key structural pivot. Instead of looking like a ratio of two moving quantities, the expression now speaks plain geometry: **every output is simply $`1`$ plus the reciprocal distance from the pole at $`x = -2`$.**

Even before plotting a single point, the algebra exposes two fundamentally different singularities:

1. **A removable hole at $`x = 3`$:** Plugging $`x = 3`$ into the original expression gives $`\frac{0}{0}`$, an undefined pinpoint gap. Yet approaching $`x = 3`$ from either side glides smoothly toward the finite height $`\lim_{x \to 3} R(x) = \frac{3 + 3}{3 + 2} = \frac{6}{5} = 1.2`$.
2. **A vertical pole at $`x = -2`$:** The denominator $`(x + 2)`$ cannot be canceled away. As $`x`$ approaches $`-2`$, $`\frac{1}{x + 2}`$ explodes toward $`\pm\infty`$.

### Figure 1A — Notebook Page 1: Algebraic Simplification & Initial Fraction Argand Circle

![Figure 1A: Clean digital reconstruction of Notebook Page 1 showing rational simplification of (x^2 - 9)/(x^2 - x - 6) and the initial 12 to 72 Argand circle with explicit outer/inner and quarter-tick fractions](diagrams/fig13a_notebook_page1_clean.png)

> *Figure 1A redraws Notebook Page 1: the algebraic factoring of $`\frac{x^2 - 9}{x^2 - x - 6}`$ into $`\frac{x + 3}{x + 2}`$, both sum-and-product auxiliary quadratic checks, and the initial `12 : 72` Argand circle displaying every outer/inner `1/6` fraction (`12/72`, `1.5/9`, `3/18`, `4.5/27`, **`6/36`**, `7.5/45`, `9/54`, `10.5/63`) alongside the upper-right quarter-tick fractions (`.25 (1/4)` through `1.25 (5/4)`).*

### The Intuition Behind the Auxiliary Quadratic Checks

Look closely at the two standalone factorizations sitting beneath the main fraction on Page 1:

```math
x^2 - 5x - 14 = (x - 7)(x + 2), \qquad x^2 - x - 6 = (x - 3)(x + 2).
```

They are not random scratch work — they perform a precise calibration-and-verification maneuver:

1. **Catching the Common-Factor Slip:** On line 1, pulling $`x`$ reflexively out of $`x^2 - x - 6`$ briefly produced $`x(x - 1 - 6)`$ (which expands to $`x^2 - 7x`$, losing the constant $`-6`$). Stepping down to write $`ax^2 + bx + c`$ reset Vieta's sum-and-product compass ("add to $`b`$", "multiply to $`c`$").
2. **Opposite-Sign Gap Intuition:** Because $`c < 0`$ in both quadratics ($`-14`$ and $`-6`$), the two integers must carry opposite signs; because $`b < 0`$ ($`-5`$ and $`-1`$), the negative root is larger, so $`\lvert b\rvert`$ measures the exact gap between their sizes while $`\lvert c\rvert`$ locks their product.
3. **One Shared Pole-Anchor Family:** Both quadratics belong to the exact same family $`(x - r)(x + 2) = x^2 - (r - 2)x - 2r`$. Testing $`r = 7`$ first (wide gap `7 - 2 = 5`, `7 × 2 = 14`) calibrates the opposite-sign reflex before locking the tighter gap $`r = 3`$ (`3 - 2 = 1`, `3 × 2 = 6`) on the denominator.
4. **Hidden Euclidean GCD Lock:** Subtracting the two quadratics cancels $`x^2`$ cleanly — $`(x^2 - x - 6) - (x^2 - 5x - 14) = 4x + 8 = 4(x + 2)`$ — certifying $`\gcd = (x + 2)`$, which is the exact uncancelable **pole $`z = -2`$** governing $`f(z) = 1 + \frac{1}{z + 2}`$ (and the exact elementary ancestor of Stage 1's Vieta cubic splitting over $`\mathbb{Z}[\omega]`$).

### Figure 1D — Intuition Behind Page 1's Auxiliary Quadratic Checks & Shared Pole Lock

![Figure 1D: Geometric and algebraic intuition of the two auxiliary quadratic checks x^2 - 5x - 14 = (x - 7)(x + 2) and x^2 - x - 6 = (x - 3)(x + 2), showing both parabolas and their Euclidean GCD difference 4(x + 2) intersecting at the shared pole x = -2](diagrams/fig13d_auxiliary_quadratic_intuition.png)

> *Figure 1D plots both parabolas $`y_1 = x^2 - 5x - 14`$ and $`y_2 = x^2 - x - 6`$ together with their linear Euclidean difference $`y_2 - y_1 = 4(x + 2)`$: all three cross the $`x`$-axis together at the red shared pole $`x = -2`$.*

---

## 2. Wrapping Numbers onto a `12 : 72` Wheel: The Exact `6 : 1` Dual-Scale Law

Right beneath the algebra on Page 1 — and refined into full 48-tick resolution on Page 2 — sits a circular Argand diagram bearing two synchronized scales around its circumference: an outer `12`-hour clock (`12, 1.5, 3, 4.5, 6, 7.5, 9, 10.5`) paired with an inner `72`-unit ring (`72 / 0, 9, 18, 27, 36, 45, 54, 63`).

Every single pair around the wheel obeys one rigid proportion:

```math
n_{\mathrm{inner}} = 6 \cdot h_{\mathrm{outer}}.
```

Because a full rotation spans $`360^\circ`$, this `6 : 1` lock partitions the circle into crisp angular increments:
- **$`5^\circ`$** per inner unit ($`360^\circ / 72`$)
- **$`7.5^\circ`$** per fine quarter-hour tick ($`\Delta h = 0.25`$ outer, $`\Delta n = 1.5`$ inner, `48` steps per full turn)
- **$`30^\circ`$** per outer hour (`1` outer = `6` inner)
- **$`45^\circ`$** per major octant (`1.5` outer = `9` inner)

Now feed simple inputs into the reduced expression $`f(z) = 1 + \frac{1}{z + 2}`$ and watch where the outputs land on the wheel:

| Input $`z`$ | Exact Output $`f(z)`$ | Inner Partner $`6 \cdot f(z)`$ | Matching Landmark on the Wheel |
| :---: | :---: | :---: | :--- |
| $`-3`$ | **$`0`$** | $`0`$ | Top zero anchor (`72 / 0`) |
| $`z \to \infty`$ | **$`1`$** | $`6`$ | Exact **`1`** tick (horizontal asymptote) |
| $`3`$ *(hole)* | **$`1.2`$** | $`7.2`$ | Removable hole height just beside **`1.25`** |
| $`2`$ | **$`1.25`$** | $`7.5`$ | Exact **`1.25`** quarter-tick |
| $`z_+ \approx 1.3028`$ | **$`1.3028`$** | $`7.82`$ | Attracting fixed point nestled between **`1.25`** and **`1.5`** |
| $`0`$ | **$`1.5`$** | **`9`** | **Exact Page 2 red radius vector (`1.5 / 9` at $`45^\circ`$)** |
| $`-1`$ | **$`2`$** | $`12`$ | Exact **`2`** blue tick |
| $`-1.5`$ | **$`3`$** | **`18`** | Exact **`3 / 18`** east axis |
| $`-2`$ *(pole)* | $`\infty`$ | $`\infty`$ | Vertical pole |

The red radius vector drawn from the origin to **`1.5 / 9`** on Page 2 hits the exact origin value $`f(0) = \frac{3}{2} = 1.5`$ together with its inner partner $`6 \times 1.5 = 9`$ (echoing the numerator constant $`9`$ in $`x^2 - 9`$), while the bottom anchor **`6`** mirrors both the denominator constant $`-6`$ and the exact `6 : 1` wheel multiplier.

### Figure 1B — Notebook Page 2: Full 48-Tick Fraction Wheel, Incremental Step $`\Delta`$, and Limit Definition of the Derivative

![Figure 1B: Clean digital reconstruction of Notebook Page 2 showing the full 48-tick 12 to 72 fraction wheel, clockwise inner spiral loop, 1.5 and 9 radius vector, Section 3.3 finite increment Delta f, and Section 3.4 limit definition of the derivative](diagrams/fig13b_notebook_page2_clean.png)

> *Figure 1B pairs Page 2's 48-tick fraction wheel (explicit `1/6` ratios `12/72`, `3/18`, **`6/36`**, `9/54` plus reduced quarter-tick fractions `1/4` through `15/4`), clockwise inner loop, and `1.5/9` (`3/2`) vector with the finite step increment $`\Delta f`$, the exact limit derivative $`f'(x) = \frac{-1}{(x+2)^2}`$, and the complex local scaling factor $`\lvert f'(z)\rvert = \frac{1}{\lvert z + 2\rvert^2}`$.*

---

## 3. Incremental Steps ($`\Delta`$) and the Limit Definition of the Derivative

Walking tick-by-tick around Page 2's wheel advances the dial additively ($`H = h + \Delta h`$) and multiplicatively ($`H = r(1 + \Delta)`$) in steps of $`\Delta h = 0.25`$. Applying the same incremental lens to $`f(x) = 1 + \frac{1}{x + 2}`$ shows exactly how the output reacts when the input increases by a finite step $`\Delta x`$:

```math
\Delta f \;=\; f(x + \Delta x) - f(x) \;=\; \frac{1}{(x + \Delta x) + 2} - \frac{1}{x + 2} \;=\; \frac{-\Delta x}{(x + 2)(x + \Delta x + 2)}.
```

Because the denominator grows quadratically with $`x`$, each forward step produces a smaller and smaller drop. Stepping through $`x = 0, 1, 2, 3, 6, 12`$ narrows the output cleanly along $`1.5000 \to 1.3333 \to 1.2500 \to 1.2000 \to 1.1250 \to 1.0714 \to 1`$, compressing the remaining gap $`\delta(x) = f(x) - 1 = \frac{1}{x + 2}`$ steadily toward zero without ever crossing $`1`$.

### Removing the Second $`0/0`$ Hole: The Limit Definition of the Derivative

Replacing $`\Delta x`$ with the classic Calculus 1 step letter $`h`$ defines the instantaneous tangent slope via the **limit definition of the derivative**:

```math
f'(x) \;=\; \lim_{h \to 0} \frac{f(x + h) - f(x)}{h}.
```

Substituting $`h = 0`$ directly triggers $`\frac{0}{0}`$ — the **exact same removable-hole obstacle** solved on Page 1 when canceling $`(x - 3)`$. Pure algebra clears the hole cleanly:

```math
\frac{f(x + h) - f(x)}{h} \;=\; \frac{-h}{h\,(x + 2)(x + h + 2)} \;=\; \frac{-1}{(x + 2)(x + h + 2)} \qquad (h \ne 0).
```

Now that $`h`$ has canceled out, letting $`h \to 0`$ produces the exact derivative everywhere away from the pole:

```math
f'(x) \;=\; \lim_{h \to 0} \frac{-1}{(x + 2)(x + h + 2)} \;=\; \frac{-1}{(x + 2)^2}.
```

At the origin $`x = 0`$, watch the secant slope tighten step-by-step onto the exact tangent slope as $`h`$ shrinks:

| Step Size $`h`$ | Output $`f(0 + h)`$ | Drop $`\Delta f = f(h) - 1.5`$ | Secant Slope $`\frac{f(h) - f(0)}{h}`$ |
| :---: | :---: | :---: | :---: |
| $`1.00`$ | $`1.33333`$ | $`-0.16667`$ | $`-0.16667`$ |
| $`0.50`$ | $`1.40000`$ | $`-0.10000`$ | $`-0.20000`$ |
| $`0.25`$ | $`1.44444`$ | $`-0.05556`$ | $`-0.22222`$ |
| $`0.10`$ | $`1.47619`$ | $`-0.02381`$ | $`-0.23810`$ |
| $`0.01`$ | $`1.49751`$ | $`-0.00249`$ | $`-0.24876`$ |
| $`h \to 0`$ | $`\longrightarrow 1.50000`$ | $`\longrightarrow 0`$ | **$`f'(0) = -0.25000`$** |

Evaluating at $`x = 0`$ yields a remarkable double link to the handwritten wheel:
- **Height at the origin:** $`f(0) = 1.5`$ — the exact target of Page 2's red **`1.5 / 9`** radius vector.
- **Slope magnitude at the origin:** $`\lvert f'(0)\rvert = 0.25`$ — the exact **`0.25`** quarter-tick spacing marked around Page 2's boundary border.

Unfolding the circular ticks onto the standard Cartesian $`(x, y)`$ plane in Figure 1C puts every one of those features in a single sightline.

### Figure 1C — Output Curve of $`f(x) = \frac{x + 3}{x + 2} = 1 + \frac{1}{x + 2}`$: Cartesian Complement to the Page 2 Wheel

![Figure 1C: Cartesian output graph of f(x) = (x + 3)/(x + 2) = 1 + 1/(x + 2) complementing Figure 1B with vertical pole at x = -2, removable hole at (3, 1.2), horizontal asymptote at y = 1, fixed-point line y = x, secant-to-tangent derivative at (0, 1.5), and exact Page 2 wheel tick table](diagrams/fig13c_fx_output_complement.png)

> *Figure 1C unfolds Figure 1B's circular values onto the Cartesian hyperbola $`y = 1 + \frac{1}{x+2}`$, exposing the vertical pole at $`x = -2`$, hollow removable hole at $`(3, 1.2)`$, horizontal asymptote at $`y = 1`$, fixed-point intersections along $`y = x`$, and the amber secant ($`h = 1`$) rotating into the exact red tangent ($`f'(0) = -0.25`$) at $`(0, 1.5)`$.*

---

## 4. Lifting to the Extended Complex Plane $`\Phi`$: Shift, Invert, Shift

Up to this point, $`x`$ has walked back and forth along a single real number line. Promoting $`x`$ to a complex variable $`z \in \Phi = \mathbb{C} \cup \{\infty\}`$ (with finite points $`z = a + bi`$) turns the fraction into a **Möbius transformation** of the entire Riemann sphere:

```math
f(z) = \frac{z + 3}{z + 2} = 1 + \frac{1}{z + 2} \qquad (\text{on } \Phi:\; f(-2) = \infty,\; f(\infty) = 1;\; z = 3 \text{ removable hole of } R).
```

In this form, the algebra decomposes into three simple, rigid geometric moves on the 2D complex plane:

1. **Shift ($`z \mapsto z + 2`$):** Slide the entire plane $`2`$ units right so the pole lands at the origin.
2. **Circle inversion ($`u \mapsto 1/u`$):** Turn the plane inside-out across the unit circle while reflecting angles across the real axis.
3. **Shift ($`v \mapsto v + 1`$):** Slide the inverted plane $`1`$ unit right so $`\infty`$ lands at $`w = 1`$.

Every one of those three operations is **conformal** (preserving local angles) and maps **generalized circles** (ordinary circles or straight lines) to generalized circles. That is why placing an Argand circle directly underneath the rational expression is not a coincidence — a circle is the exact geometric canvas for a Möbius map.

### How Concentric Circles Move Under $`f(z)`$

Watch what happens as circles centered at the origin expand outward in radius $`R`$ across $`\Phi`$:
- **$`\lvert z\rvert = 1`$ (unit circle):** Maps to the circle centered at $`\frac{5}{3} \approx 1.667`$ with radius $`\frac{1}{3}`$ (real diameter $`[\frac{4}{3}, 2]`$).
- **$`\lvert z\rvert = 2`$ (passes through the pole $`z = -2`$):** Because one point on the circle is sent to $`\infty`$, the entire circle unrolls into the **exact vertical straight line** $`\mathrm{Re}(w) = 1.25`$, passing through $`f(2) = 1.25`$ and $`f(2i) = 1.25 - 0.25i`$.
- **$`\lvert z\rvert = 3`$ (passes through the hole $`z = 3`$ and zero $`z = -3`$):** Maps to the circle centered at $`0.6`$ with radius $`0.6`$ (real diameter $`[0, 1.2]`$).
- **$`\lvert z\rvert = 6`$ (bottom anchor):** Maps to the circle centered at $`0.9375`$ with radius $`0.1875`$ (real diameter $`[0.75, 1.125]`$).
- **$`\lvert z\rvert = 12`$ (top anchor):** Contracts tightly around $`w = 1`$, centered at $`0.9857`$ with radius $`0.0857`$ (real diameter $`[0.90, 1.0714]`$).

### Complex Derivatives and Fixed-Point Contraction

Because the five-step $`h \to 0`$ derivation in Section 3 used nothing but elementary algebra, the exact same limit holds when $`h \in \mathbb{C}`$ approaches $`0`$ from **any direction in 2D**. Geometrically, $`\lvert f'(z)\rvert = \frac{1}{\lvert z + 2\rvert^2}`$ is the exact local circle-scaling factor: tiny circles shrink fourfold near $`z = 0`$ ($`\lvert f'(0)\rvert = 0.25`$) and stretch without bound near the pole $`z = -2`$.

Solving $`f(z) = z`$ locates the two exact fixed points under repeated iteration $`z_{n+1} = f(z_n)`$:

```math
\frac{z + 3}{z + 2} = z \iff z^2 + z - 3 = 0 \implies z_{\pm} = \frac{-1 \pm \sqrt{13}}{2}.
```

At the **repelling fixed point** $`z_- \approx -2.30278`$, the stretch factor is $`\lvert f'(z_-)\rvert \approx 10.908 > 1`$, flinging nearby points away. At the **attracting fixed point** $`z_+ \approx 1.30278`$, the contraction factor is $`\lvert f'(z_+)\rvert \approx 0.0917 < 1`$, pulling orbits inward by roughly $`11\times`$ per bounce: starting from $`z_0 = 0`$, the orbit hops $`0 \to 1.5 \to 1.28571 \to 1.30435 \to 1.30263 \to 1.30279 \to z_+`$, echoing Page 2's inward-returning blue loop.

### Figure 2 — Dual-Scale `12 : 72` Clock Circle Mapped onto the Exact Möbius Action of $`f(z)`$

![Figure 2: Dual-scale 12 to 72 clock circle mapped directly onto the exact Mobius action of f(z) = (z + 3)/(z + 2)](diagrams/fig13_clock_circle_to_mobius_map.png)

> *Figure 2 bridges the dual-scale `12 : 72` clock directly to the exact Möbius image circles in the $`w`$-plane, showing concentric circles contracting toward $`w = 1`$, the critical circle $`\lvert z\rvert = 2`$ unrolling into $`\mathrm{Re}(w) = 1.25`$, and the alternating red orbit settling into $`z_+ \approx 1.303`$.*

---

## 5. The Fractal Threshold: Two Exact Ways One Circle Becomes Infinite Complexity

Honest mathematics draws a sharp line here: a **single** reduced degree-1 Möbius map $`f(z) = \frac{z + 3}{z + 2}`$ produces smooth, predictable flow from $`z_-`$ into $`z_+`$ — not a fractal by itself.

Yet the notebook page already holds the exact ingredients of **two classical, rigorous routes into fractal geometry on $`\Phi`$**:

### Route 1 — Awakening the Unreduced Degree-2 Rational Map (Fractal Julia Sets)

Before canceling $`(z - 3)`$, the original expression on Page 1 is a **degree-2 rational map**: $`\frac{z^2 - 9}{z^2 - z - 6}`$. Canceling the common root collapses its degree from $`2`$ down to $`1`$. Introduce even a small complex perturbation $`\varepsilon \ne 0`$ that prevents exact cancellation, and true degree-2 rational dynamics immediately awaken:

```math
R_\varepsilon(z) = \frac{z^2 - 9 + \varepsilon}{z^2 - z - 6}.
```

Now **both** poles ($`z = -2`$ and $`z = 3`$) are active simultaneously. Under repeated iteration $`z_{n+1} = R_\varepsilon(z_n)`$, every point in the plane has two preimages that fold back across each other endlessly at every scale. At $`\varepsilon = -6.25 + 0.75i`$, orbits organize around an attracting **period-7 cycle**, and coloring $`\Phi`$ by how rapidly each starting point converges exposes an intricate, self-similar **fractal Julia web** (Figure 3, Left).

### Route 2 — Composing Circle Maps with Wheel Symmetries (Self-Similar Circle Constellations)

The second route stays inside pure conformal circle geometry. Because Möbius transformations send circles to circles without distorting angles, pairing $`f(z)`$ with a second circle-preserving generator — such as inversions or the exact 6-fold and 12-fold rotational symmetries encoded in the `12 : 72` clock — forms a multi-generator **Kleinian / Schottky circle family**. Applying those generators repeatedly packs shrunken, tangent copies of the seed circle inside and around itself indefinitely, building self-similar **Apollonian-type circle constellations** whose limit set is fractal (Figure 3, Right). In that light, the single graduated circle drawn on Pages 1 and 2 is the geometric seed of the entire constellation.

### Figure 3A — Original Fractal Bridge: Degree-2 Perturbed Julia Set & Clean 3-Level 6-Fold Circle Packing

![Figure 3A: Original two-route fractal bridge — degree-2 perturbed rational Julia set and clean 3-level nested 6-fold self-similar circle packing](diagrams/fig14_rational_map_to_fractal_bridge.png)

> *Figure 3A preserves the original two-route fractal diagram side by side: the degree-2 Julia landscape for $`R_\varepsilon(z) = \frac{z^2 - 9 + \varepsilon}{z^2 - z - 6}`$ at $`\varepsilon = -6.25 + 0.75i`$ alongside the clean bare 3-level 6-fold circle packing mirroring the `12 : 72` wheel.*

### Figure 3B — High-Resolution Julia Set & 4-Level Fractal Seated on the `12 : 72` Argand Clock

![Figure 3B: High-resolution smooth degree-2 rational Julia set paired with the 4-level 6-fold self-similar fractal mounted inside the 12-hour to 72-unit Argand clock showing 12 (72) and 6 (36)](diagrams/fig14a_fractal_bridge_highres_clock.png)

> *Figure 3B upgrades the degree-2 Julia web to smooth Retina resolution on the left while seating the expanded 4-level 6-fold fractal directly inside the dual-scale `12 : 72` Argand clock (`12 (72)` at the north lobe, `6 (36)` at the south lobe) on the right.*

### Putting the Whole Fractal Inside the Full `12 : 72` Argand Clock

Mounting the complete 4-level 6-fold circle fractal (`1 + 7 + 49 + 343 = 400` nested circles and `2,401` fourth-generation points, over a subtle degree-2 Julia web backdrop) directly inside the full `12`-hour : `72`-unit Argand clock reveals how tightly the geometry locks onto the notebook's fractions. Every single hour of the outer 12-hour scale pairs with its $`6\times`$ inner partner as an exact fraction **`h / 6h = 1/6`** — `1/6, 2/12, 3/18, 4/24, 5/30, 6/36, 7/42, 8/48, 9/54, 10/60, 11/66, 12/72` — while the six primary fractal lobes (radius $`R/3`$, scale `4 : 24`) touch the boundary border cleanly at every **even hour** (`12/72`, `2/12`, `4/24`, **`6/36`**, `8/48`, `10/60`) and the tangent seams align with every **odd hour** (`1/6`, `3/18`, `5/30`, `7/42`, `9/54`, `11/66`). Meanwhile, the central $`R/3`$ disk mirrors Page 2's inner loop and repeats the entire 7-disk clock recursively at every scale ($`R/3, R/9, R/27, R/81`$), giving exact Hausdorff dimension $`D = \frac{\ln 7}{\ln 3} \approx 1.7712`$.

### Figure 3C — Complete Fraction Clock Atlas: Whole Fractal Inside the Full `12 : 72` Argand Clock (Outer 12h ↔ Inner 72)

![Figure 3C: Complete 4-level 6-fold self-similar circle fractal and degree-2 rational Julia backdrop mounted directly inside the full 12-hour to 72-unit Argand clock showing every outer/inner fraction from 1/6 through 12/72 and highlighting 6/36 and 12/72](diagrams/fig14b_whole_fractal_argand_clock.png)

> *Figure 3C unites all 12 outer/inner fractions (`1/6` through `12/72`, explicitly highlighting **`6/36`** at the south lobe and **`12/72`** at the north lobe), the 4 octant fractions, all 48 quarter-ticks, the `1.5/9` vector, and the complete 4-level fractal ($`D \approx 1.7712`$) directly inside the Argand clock — while preserving Figures 1C, 2, 3A, and 3B intact.*

---

## 6. From One Notebook Page to a Research Program

Look back at what appeared on two ordinary sheets of paper: factoring a polynomial, tracking local contraction via derivatives, placing numbers on a 6-fold symmetric wheel, and watching iterated maps carve out basins and boundaries in the complex plane.

Those exact instincts are the opening chapters of our broader **SVH Beal Conjecture Program**:

1. **Stage 0 — [Mandelbrot Iteration & Boundary Funnels](ALGEBRAIC_JOURNEY_HIGH_SCHOOL_CALCULUS.md#stage-0--the-spark-mandelbrot-iteration-z_n1--z_n2--c--the-boundary-funnel):** Reading an algebraic formula as a complex dynamical system whose derivative modulus $`\lvert f'(z)\rvert`$ separates attracting funnels from escaping trajectories.
2. **Stage 1 — [Eisenstein Integers](ALGEBRAIC_JOURNEY_HIGH_SCHOOL_CALCULUS.md#stage-1--eisenstein-integers-mathbbzomega--factoring-intuition) ($`\mathbb{Z}[\omega]`$):** Harnessing the exact **6-fold hexagonal symmetry** of the complex unit circle (the same `6 : 1` geometry encoded in the `12 : 72` wheel) to split cubes $`A^3 + B^3 = (A + B)(A + \omega B)(A + \omega^2 B)`$ and close the cubic slice $`(3, 3, 3)`$.
3. **Stage 2 — [Modular Clock Math & CRT Sieving](ALGEBRAIC_JOURNEY_HIGH_SCHOOL_CALCULUS.md#stage-2--clock-math-modular-arithmetic-crt--2-adic-parity):** Wrapping integer arithmetic onto discrete circular clocks so impossible residue combinations vanish immediately — the geometric sieve architecture that scaled to `482T+` verified checks in our Gen-8 NEON Beal engine.

The distance between high-school algebra and complex-plane fractal geometry is far smaller than textbooks make it look. It does not begin with a mountain of obscure notation. It begins the moment you draw a circle beneath a factored fraction and ask where the map sends the plane.
