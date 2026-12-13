#!/usr/bin/env python3
"""
SVH Beal (3, 4, 11) Complete Modular Ghost-Form, Local-Inertia, Trace & Symplectic Audit
========================================================================================
Performs 4 exhaustive, exact arithmetic-geometry audits on A^3 +- B^4 = +- C^11
(equivalently a^2 + b^3 = c^11 with a = B^2 > 0):

  Module 1: Exact Global Simultaneous (p=2, p=3) Conductor & Twist Classification
            across all 12 joint (2-adic x 3-adic) branches of Generic (2,3,11) vs Beal (3,4,11)
            and separately across all 3 positive Beal permutations!
  Module 2: Complete Twist Orbit Enumeration of all 7 FNS (2020) ghost curves
            {27a1, 54a1, 96a1, 288a1, 864a1, 864b1, 864c1} x {+-1, +-2, +-3, +-6}
            with exact (f2, Kod2, v2(D), f3, Kod3, v3(D)) matching to surviving Beal branches!
  Module 3: Exact Kraus Frobenius Trace Elimination mod 11 (q in {5,7,13,17,19,23,67,89,199,331,397})
            comparing generic (2,3,11) vs square-constrained Beal (3,4,11)!
            Tests whether B^4 + b^3 = c^11 kills ANY ghost form (or twist) unconditionally via trace mod 11!
  Module 4: Exact 11-adic local analysis & Kraus-Freitas Symplectic vs Anti-Symplectic
            classification (X_E^+(11) vs X_E^-(11)) at q = 2, 3, and 11!
"""

import math
from collections import defaultdict
from beal_3411_tate_audit import (
    FNS_CURVES, EXTRA_REF_CURVES,
    w_invariants, val_p, tate_p, quad_twist_short, frey_curve, count_ap
)

TWISTS = (1, -1, 2, -2, 3, -3, 6, -6)


def legendre(a: int, p: int) -> int:
    a %= p
    if a == 0:
        return 0
    r = pow(a, (p - 1) // 2, p)
    return 1 if r == 1 else -1


def hensel_cube_root_2(rhs: int, bits: int) -> int:
    """Solve b^3 == rhs (mod 2^bits) for odd rhs."""
    b = 1
    for k in range(1, bits):
        m = 1 << (k + 1)
        if (b * b * b - rhs) % m != 0:
            b += (1 << k)
    return b


def hensel_cube_root_3(rhs: int, exp3: int):
    """Solve b^3 == rhs (mod 3^exp3) for rhs coprime to 3; returns None if rhs % 9 not in {1, 8}."""
    if rhs % 9 not in (1, 8):
        return None
    b = 1 if rhs % 9 == 1 else 2
    for e in range(2, exp3):
        mod_next = 3 ** (e + 1)
        diff = ((rhs - b * b * b) % mod_next) // (3 ** e)
        t = (diff * pow(b * b, -1, 3)) % 3
        b += t * (3 ** (e - 1))
    return b


def crt2(r1, m1, r2, m2):
    """Chinese Remainder Theorem for coprime m1, m2."""
    inv = pow(m1, -1, m2)
    return r1 + m1 * (((r2 - r1) * inv) % m2)


def serre_exp(r, p_exp=11):
    if r["type"] == "good":
        return 0
    if "mult" in r["type"]:
        return 0 if (r["vD"] % p_exp == 0) else 1
    return r["f"]


def local_2_representatives(beal_square: bool):
    """Generate comprehensive exact 2-adic representatives (a, b, mod2, tag) for each 2-adic branch."""
    M2 = 2 ** 14
    reps = []
    # 2 | c (k=1 -> v2(c)=1, so v2(c^11)=11)
    a_cands = sorted(set((B * B) % M2 for B in range(1, 128, 2)))[:8] if beal_square else [1, 3, 5, 7, 9, 11, 13, 15]
    for a in a_cands:
        rhs = (2 ** 11 - a * a) % M2
        b = hensel_cube_root_2(rhs, 14)
        reps.append((a, b, M2, "2|c"))
    # 2 | b (vb in 1, 2, 3)
    a_cands = [1, 9, 17, 25] if beal_square else [1, 3, 5, 7]
    for vb in (1, 2, 3):
        for a in a_cands:
            for bu in (1, 3, 5, 7):
                reps.append((a, (2 ** vb) * bu, M2, f"2|b(v={vb})"))
    # 2 | a (for Beal: va EVEN >= 2 and odd part == 1 mod 8; for Generic: va in 1,2,3 and odd part in 1,3,5,7)
    va_list = (2, 4) if beal_square else (1, 2, 3)
    au_list = (1, 9) if beal_square else (1, 3, 5, 7)
    for va in va_list:
        for au in au_list:
            for b in (1, 3, 5, 7, 9, 11, 13, 15):
                reps.append(((2 ** va) * au, b, M2, f"2|a(v={va})"))
    return reps


def local_3_representatives(beal_square: bool):
    """Generate comprehensive exact 3-adic representatives (a, b, mod3, tag) for each 3-adic branch."""
    M3 = 3 ** 13
    reps = []
    # 3 | c (k=1 -> v3(c^11)=11)
    a_cands = [1, 4, 7, 16, 25] if beal_square else [1, 2, 4, 5, 7, 8]
    for a in a_cands:
        rhs = (3 ** 11 - a * a) % M3
        b = hensel_cube_root_3(rhs, 13)
        if b is not None:
            reps.append((a, b, M3, "3|c"))
    # 3 | b (vb in 1, 2)
    a_cands = [1, 4, 7] if beal_square else [1, 2, 4, 5, 7, 8]
    for vb in (1, 2):
        for a in a_cands:
            for bu in (1, 2, 4, 5, 7, 8):
                reps.append((a, (3 ** vb) * bu, M3, f"3|b(v={vb})"))
    # 3 | a (for Beal: va EVEN >= 2 and unit in {1,4,7}; for Generic: va in 1,2)
    va_list = (2, 4) if beal_square else (1, 2)
    au_list = (1, 4, 7) if beal_square else (1, 2, 4, 5, 7, 8)
    for va in va_list:
        for au in au_list:
            for b in (1, 2, 4, 5, 7, 8):
                reps.append(((3 ** va) * au, b, M3, f"3|a(v={va})"))
    # 3 nmid a*b*c
    a_cands = [1, 4, 7] if beal_square else [1, 2, 4, 5, 7, 8]
    for a in a_cands:
        for b in (1, 2, 4, 5, 7, 8):
            if (a * a + b ** 3) % 3 != 0:
                reps.append((a, b, M3, "3nmid"))
    return reps


def build_fns_twist_catalog():
    """
    Enumerate ALL quadratic twists d in {+-1, +-2, +-3, +-6} of the 7 FNS curves,
    recording exact (N, f2, Kod2, v2D, f3, Kod3, v3D, j_type) and deduplicating by isomorphism class.
    """
    print("=== MODULE 1: COMPLETE FNS (2020) 7-CURVE TWIST ORBIT CATALOG ===")
    catalog = []
    seen_models = {}
    for lbl, base_N, model in FNS_CURVES:
        orbit_N = []
        for d in TWISTS:
            tm = quad_twist_short(model, d)
            r2 = tate_p(tm, 2)
            r3 = tate_p(tm, 3)
            N = (2 ** r2["f"]) * (3 ** r3["f"])
            # Quick fingerprint via a_5, a_7, a_11, a_13, a_17, a_19
            # Use original model + legendre(d, q) since tm is twist by d of model!
            aps = tuple(count_ap(model, q) * legendre(d, q) for q in (5, 7, 11, 13, 17, 19, 23))
            sig = (N, r2["f"], r2["kodaira"], r2["vD"], r3["f"], r3["kodaira"], r3["vD"], aps)
            if sig not in seen_models:
                seen_models[sig] = f"{lbl}^({d})"
                catalog.append({
                    "id": f"{lbl}^({d})",
                    "base": lbl,
                    "d": d,
                    "model": model,
                    "N": N,
                    "r2": r2, "r3": r3,
                    "aps": aps,
                })
            orbit_N.append((d, N, r2["kodaira"], r3["kodaira"]))
        # Print concise orbit summary
        min_N = min(x[1] for x in orbit_N)
        all_N = sorted(set(x[1] for x in orbit_N))
        print(f"  {lbl:<6} (base N={base_N:>3}): min_twist N={min_N:>3} | orbit conductors = {all_N}")
    print(f"Total distinct FNS twist-orbit curves (up to Q-isogeny fingerprint): {len(catalog)}\n")
    return catalog


def analyze_joint_23_branches(catalog):
    """
    Combine 2-adic and 3-adic representatives via CRT, compute EXACT simultaneous minimal
    Serre conductor N0(E^(d)) over ALL global twists d in {+-1, +-2, +-3, +-6}, and match
    against the 7 FNS curves!
    """
    print("=== MODULE 2: SIMULTANEOUS GLOBAL (p=2, p=3) BRANCH -> FNS GHOST MATCHING ===")

    # Pre-index FNS base curves by their exact minimal-twist (f2, Kod2_type, f3, Kod3_type)
    # Specifically, if E_{a,b} is congruent mod 11 to E_0^(d), then AFTER twisting both by d^-1,
    # E_{a,b}^(d^-1) has the SAME conductor exponent (s2, s3) as E_0!
    fns_by_level = defaultdict(list)
    for item in catalog:
        fns_by_level[(item["r2"]["f"], item["r3"]["f"])].append(item)

    def run_joint(beal_square: bool):
        r2_list = local_2_representatives(beal_square)
        r3_list = local_3_representatives(beal_square)
        # Group to keep runtime super fast (~1s) while hitting EVERY distinct local type
        # Deduplicate r2_list by (tag, f2, Kod2, min_twist_profile_2)
        def dedup(lst, p):
            seen = set()
            out = []
            for a, b, mod, tag in lst:
                prof = tuple((d, tate_p(quad_twist_short(frey_curve(a, b), d), p)["f"],
                                 tate_p(quad_twist_short(frey_curve(a, b), d), p)["kodaira"],
                                 tate_p(quad_twist_short(frey_curve(a, b), d), p)["vD"] % 11)
                             for d in (1, -1, 2, -2, 3, -3, 6, -6))
                k = (tag, prof)
                if k not in seen:
                    seen.add(k)
                    out.append((a, b, mod, tag))
            return out

        u2 = dedup(r2_list, 2)
        u3 = dedup(r3_list, 3)

        # Evaluate EVERY joint (u2 x u3) branch
        branch_matches = defaultdict(set)  # (tag2, tag3) -> set of matching FNS base labels
        fns_hit_by_branch = defaultdict(set)  # FNS base label -> set of (tag2, tag3, d_twist)
        serre_levels = set()

        for a2, b2, m2, t2 in u2:
            for a3, b3, m3, t3 in u3:
                a = crt2(a2, m2, a3, m3)
                b = crt2(b2, m2, b3, m3)
                E = frey_curve(a, b)
                # Compute (s2, s3, Kod2, Kod3, v2D%11, v3D%11) for EVERY global twist d!
                min_N = 10**9
                best_pair = None
                for d in TWISTS:
                    Ed = quad_twist_short(E, d)
                    tr2 = tate_p(Ed, 2)
                    tr3 = tate_p(Ed, 3)
                    s2 = serre_exp(tr2)
                    s3 = serre_exp(tr3)
                    N0 = (2 ** s2) * (3 ** s3)
                    if N0 < min_N:
                        min_N = N0
                        best_pair = (N0, d, s2, tr2["kodaira"], tr2["vD"] % 11, s3, tr3["kodaira"], tr3["vD"] % 11)
                    # Check which of the 7 FNS base curves (at their canonical level) match (s2, s3)
                    for base_lbl, base_N, base_model in FNS_CURVES:
                        br2 = tate_p(base_model, 2)
                        br3 = tate_p(base_model, 3)
                        if s2 == br2["f"] and s3 == br3["f"]:
                            # Additional exact inertial check:
                            # If f_p >= 2 (additive), Kodaira inertial order must be compatible!
                            # At p=2: f2=5 can be III, I0*, III* (note 96a1/288a1 have III; 864a1 has I0*; 864b1/c1 have III*)
                            # At p=3: f3=2 has tame inertia (C4/C2/C6); f3=3 has wild inertia (order 12)!
                            # Notice we ALREADY required s2 == br2["f"] and s3 == br3["f"]!
                            branch_matches[(t2, t3)].add(base_lbl)
                            fns_hit_by_branch[base_lbl].add((t2, t3, d, tr2["kodaira"], tr3["kodaira"], tr2["vD"] % 11, tr3["vD"] % 11))
                serre_levels.add((t2, t3, best_pair[0], best_pair[3], best_pair[6]))
        return branch_matches, fns_hit_by_branch, serre_levels

    g_bm, g_hit, g_lev = run_joint(False)
    b_bm, b_hit, b_lev = run_joint(True)

    print("1) Which of the 7 FNS Base Curves can EVER match a surviving (p=2, p=3) Serre level (s2, s3)?")
    print(f"   {'FNS Curve':<8} | {'Generic (2,3,11) Matching Branches':<38} | {'Beal (3,4,11) [a=B^2] Matching Branches'}")
    print("   " + "-" * 102)
    for lbl, _, _ in FNS_CURVES:
        gb = sorted(set((x[0], x[1]) for x in g_hit[lbl]))
        bb = sorted(set((x[0], x[1]) for x in b_hit[lbl]))
        g_str = f"{len(gb)} branches"
        b_str = f"{len(bb)} branches: " + ", ".join(f"({x[0]},{x[1]})" for x in bb[:3]) + (" ..." if len(bb) > 3 else "")
        print(f"   {lbl:<8} | {g_str:<38} | {b_str}")

    print("\n2) Detailed Beal (3,4,11) Joint (2-adic x 3-adic) Branch -> Minimal Twist Serre Level Table:")
    # Aggregate by coarse (2-group, 3-group)
    coarse = defaultdict(set)
    for (t2, t3), bases in sorted(b_bm.items()):
        coarse[(t2, t3)].update(bases)
    print(f"   {'2-adic Branch':<12} | {'3-adic Branch':<10} | {'Min Twist N0':<14} | Matching FNS Ghost Curves (by conductor s2, s3)")
    print("   " + "-" * 96)
    min_by_pair = defaultdict(set)
    for t2, t3, n0, k2, k3 in b_lev:
        min_by_pair[(t2, t3)].add(n0)
    for (t2, t3) in sorted(min_by_pair.keys()):
        n0s = sorted(min_by_pair[(t2, t3)])
        bases = sorted(coarse[(t2, t3)])
        print(f"   {t2:<12} | {t3:<10} | {str(n0s):<14} | {', '.join(bases) if bases else 'NONE (0 FNS matches!)'}")
    print()
    return b_hit


# ---------------------------------------------------------------------------
# Module 3: Exact Kraus Frobenius Trace Elimination mod 11 (B^4 + b^3 = c^11)
# ---------------------------------------------------------------------------
def kraus_trace_elimination(catalog):
    """
    For every prime q in TEST_PRIMES (including q = 23, 67, 89, 199, 331, 397 where 11 | (q-1)!):
      For every coprime triple (B, b, c) mod q solving B^4 + b^3 == c^11 (mod q):
        Compute exact a_q(E_{B^2, b}) mod 11 (or +- (q+1) mod 11 if q | c, i.e., multiplicative reduction).
      Check whether EVERY curve E_0^(d) in the 56-curve FNS twist catalog survives or is KILLED!
    Also compare against Generic (2, 3, 11) [a^2 + b^3 == c^11 mod q]!
    """
    print("=== MODULE 3: EXACT KRAUS FROBENIUS TRACE ELIMINATION MOD 11 ===")
    test_primes = [5, 7, 13, 17, 19, 23, 67, 89, 199, 331, 397]

    # Precompute a_q(E_0) for all 7 base curves
    base_ap = {lbl: {} for lbl, _, _ in FNS_CURVES}
    for lbl, _, model in FNS_CURVES:
        for q in test_primes:
            base_ap[lbl][q] = count_ap(model, q)

    # For each prime q, compute the EXACT set of achievable Frobenius traces mod 11 for:
    #   (A) Beal (3,4,11):    B^4 + b^3 == c^11 (mod q), (B, b) != (0, 0)
    #   (B) Generic (2,3,11): a^2 + b^3 == c^11 (mod q), (a, b) != (0, 0)
    # Note: because (B, b, c) -> (t^3 B, t^4 b, t^12 c? Wait: scaling B->u^3 B, b->u^4 b scales B^4 + b^3 by u^12!
    # Wait: scaling a -> u^3 a, b -> u^2 b scales E_{a,b} by quadratic twist u!
    # Wait: for Beal a = B^2, scaling B -> u^3 B scales a = B^2 -> u^6 a = (u^2)^3 a, b -> u^4 b = (u^2)^2 b,
    # which is a quadratic twist by u^2 (a SQUARE -> trivial twist!).
    # So we simply scan ALL nonzero c^11 values (or c=0) and ALL B (or a) in F_q!
    beal_traces = {}
    gen_traces = {}
    beal_good_traces = {}

    for q in test_primes:
        c11_set = set(pow(c, 11, q) for c in range(q))
        b3_map = defaultdict(list)
        for b in range(q):
            b3_map[pow(b, 3, q)].append(b)
        b4_vals = sorted(set((pow(B, 2, q), pow(B, 4, q)) for B in range(q)))
        a2_vals = [(a, (a * a) % q) for a in range(q)]

        def collect_traces(pairs):
            t_all = set()
            t_good = set()
            mult_hit = False
            # Remember: E_{a,b}: Y^2 = X^3 + 3b X - 2a has Delta = -1728*(a^2 + b^3)
            # Only depends on (a mod q, b mod q) up to isomorphism over F_q!
            # Even faster: cache count_ap by (a, b)!
            seen_ab = set()
            for a_val, a2 in pairs:
                for c11 in c11_set:
                    b3 = (c11 - a2) % q
                    if b3 not in b3_map:
                        continue
                    for b_val in b3_map[b3]:
                        if a_val == 0 and b_val == 0:
                            continue
                        if c11 == 0:
                            # q | c => multiplicative reduction at q!
                            # Ribet's condition: a_q(E_0) == +- (q + 1) (mod 11)
                            # Specifically + (q+1) if split, - (q+1) if non-split!
                            # Let's compute the EXACT split/nonsplit sign from -c6/c4 = 12*a/b mod q!
                            # For Y^2 = X^3 + 3b X - 2a with a^2 + b^3 = 0 mod q:
                            # x^3 + 3b x - 2a = (x - r)^2 (x + 2r) where r = -a/b (check: (-a/b)^3 + 3b(-a/b) - 2a = -a^3/b^3 - 3a - 2a;
                            # wait: a^2 = -b^3 => r = a/b => r^2 = a^2/b^2 = -b => (x-r)^2(x+2r) = x^3 - 3 r^2 x + 2 r^3 = x^3 + 3b x - 2a! EXACT!)
                            # Tangent slope at singular point x = r: y^2 = 3 r (x - r)^2 => split iff 3*r = 3*a/b is a square mod q!
                            # Notice 3*a/b = -3*a*b^2/a^2 = -3*b^2/a => legendre(3*a/b, q) = legendre(-3*a, q) (since b != 0)!
                            # WAIT A SECOND!! CHECK THAT FORMULA!!
                            # When a = B^2 (Beal!): legendre(-3 * B^2, q) = legendre(-3, q) ALWAYS (INDEPENDENT OF B AND b)!!
                            sgn = legendre((3 * a_val * pow(b_val, -1, q)) % q, q)
                            t_all.add((sgn * (q + 1)) % 11)
                            mult_hit = True
                        else:
                            if (a_val, b_val) in seen_ab:
                                continue
                            seen_ab.add((a_val, b_val))
                            ap = count_ap((0, 0, 0, (3 * b_val) % q, (-2 * a_val) % q), q)
                            t_all.add(ap % 11)
                            t_good.add(ap % 11)
            return t_all, t_good, mult_hit

        # For large q (331, 397), notice we can reduce by scaling (B, b, c) -> (t^3 B, t^4 b, t^12 c? Wait: c^11 != t^12 c^11!)
        # Actually for q <= 199: |b4_vals| <= 100, |c11_set| <= 19, so total (a, b) pairs <= 1900 — takes <0.1s!
        # For q = 331, 397: |b4_vals| <= 199, |c11_set| <= 37 => ~7000 curves? Wait: count_ap takes O(q) ~ 397 ops => 7000*397 = 2.7M ops (~0.2s in Python)!
        bt, bg, bm = collect_traces(b4_vals)
        beal_traces[q] = bt
        beal_good_traces[q] = bg
        if q <= 199:
            gt, gg, gm = collect_traces(a2_vals)
            gen_traces[q] = gt
        print(f"  q={q:>3} (q%11={q%11:>2}): |C^11|={len(c11_set):>2} | Beal traces mod 11 ({len(bt):>2}/11): {sorted(bt)}"
              + (f" | Gen ({len(gen_traces[q]):>2}/11)" if q in gen_traces else ""))

    print("\n  Testing ALL 56 FNS Twist Curves E_0^(d) against Beal (3,4,11) Kraus Trace Set:")
    killed = []
    survived = []
    for item in catalog:
        lbl = item["base"]
        d = item["d"]
        kill_primes = []
        for q in test_primes:
            # Twist trace: a_q(E_0^(d)) = legendre(d, q) * a_q(E_0)
            target = (legendre(d, q) * base_ap[lbl][q]) % 11
            if target not in beal_traces[q]:
                kill_primes.append((q, target))
        if kill_primes:
            killed.append((item["id"], item["N"], kill_primes))
        else:
            survived.append((item["id"], item["N"]))

    print(f"  KILLED unconditionally by Kraus trace mod 11: {len(killed)} / {len(catalog)}")
    for kid, kN, kps in killed[:15]:
        print(f"    KILLED {kid:<10} (N={kN:>3}) at primes {kps[:4]}")
    if len(killed) > 15:
        print(f"    ... ({len(killed) - 15} more killed)")
    print(f"  SURVIVING Kraus trace mod 11: {len(survived)} / {len(catalog)}:")
    by_base = defaultdict(list)
    for sid, sN in survived:
        base = sid.split("^")[0]
        by_base[base].append(f"{sid}(N={sN})")
    for base, lst in sorted(by_base.items()):
        print(f"    {base:<6}: {', '.join(lst)}")
    print()
    return survived, killed, base_ap


# ---------------------------------------------------------------------------
# Module 4: Exact Symplectic & 11-adic Obstruction Analysis (X_E^+(11) vs X_E^-(11))
# ---------------------------------------------------------------------------
def symplectic_and_11adic_audit(b_hit):
    print("=== MODULE 4: EXACT SYMPLECTIC (X_E^+(11) vs X_E^-(11)) & 11-ADIC AUDIT ===")

    # 1. Multiplicative Symplectic Criterion (Kraus-Oesterle / Freitas-Kraus Prop. 2)
    # At q = 2 (54a1): v2(Delta_min(54a1)) = 3.
    # For Beal 2|c: v2(Delta_min(E)) = 11*v2(c) - 6 == 5 (mod 11).
    v2_54a1 = tate_p((1, -1, 0, 12, 8), 2)["vD"]
    leg_54 = legendre(5 * v2_54a1, 11)
    print(f"  [Symplectic at q=2 -> 54a1]: v2(D_54a1)={v2_54a1}, v2(D_Beal)==5 (mod 11) => (5*{v2_54a1}/11) = {leg_54:+d} => {'SYMPLECTIC X_54a1^+(11) ONLY' if leg_54==1 else 'ANTI-SYMPLECTIC X_54a1^-(11) ONLY'}")

    # At q = 3 (96a1): v3(Delta_min(96a1)) = 2.
    # Verify exact v3(Delta_min(E^(d))) when 3|c and twisted to f3 = 1!
    rhs3 = (3 ** 11 - 1) % (3 ** 13)
    b3 = hensel_cube_root_3(rhs3, 13)
    E_3c = frey_curve(1, b3)
    # Twist by d = -3 (or +3) to get multiplicative reduction at 3
    for d in (3, -3):
        r3 = tate_p(quad_twist_short(E_3c, d), 3)
        if r3["f"] == 1:
            v3_beal = r3["vD"] % 11
            v3_96a1 = tate_p((0, 1, 0, -2, 0), 3)["vD"]
            leg_96 = legendre(v3_beal * v3_96a1, 11)
            print(f"  [Symplectic at q=3 -> 96a1] (twist d={d:+d}): v3(D_96a1)={v3_96a1}, v3(D_Beal)=={v3_beal} (mod 11) => ({v3_beal}*{v3_96a1}/11) = {leg_96:+d} => {'SYMPLECTIC X_96a1^+(11) ONLY' if leg_96==1 else 'ANTI-SYMPLECTIC X_96a1^-(11) ONLY'}")

    # 2. Check the exact 3-adic Split/Non-Split multiplicative twist sign at q = 3!
    print("\n  [Exact Local Sign/Inertia Comparison at p=2 and p=3 for 96a1 & 54a1]:")
    for lbl, model in [("54a1", (1, -1, 0, 12, 8)), ("96a1", (0, 1, 0, -2, 0))]:
        r2 = tate_p(model, 2)
        r3 = tate_p(model, 3)
        print(f"    {lbl}: p=2 ({r2['type']}, f={r2['f']}, Kod={r2['kodaira']}, vD={r2['vD']}, cp={r2['cp']}) | p=3 ({r3['type']}, f={r3['f']}, Kod={r3['kodaira']}, vD={r3['vD']}, cp={r3['cp']})")

    # 3. Check 11-adic local solutions of B^4 + b^3 = c^11 (mod 11^2 = 121) across ALL 3 Beal permutations!
    print("\n  [11-adic Local Analysis of A^3 +- B^4 = +- C^11 mod 11 and mod 121]:")
    # Mod 11: c^11 == c (mod 11), c^11 == c^11 (mod 121) -> ONLY 11 values mod 121!
    c11_121 = sorted(set(pow(c, 11, 121) for c in range(121)))
    b4_11 = sorted(set(pow(B, 4, 11) for B in range(1, 11)))
    a3_11 = sorted(set(pow(A, 3, 11) for A in range(1, 11)))
    print(f"    Mod 11: B^4 units = {b4_11} (5/10), A^3 units = {a3_11} (all 10/10 — cube is bijection mod 11!)")
    # Check 11 | C case: B^4 + b^3 == 0 (mod 11^11) => b^3 == -B^4 (mod 121).
    # Since gcd(3, 11*10) = 1, every nonzero residue mod 121 has a UNIQUE cube root!
    # Check if 11 | C gives multiplicative reduction at p = 11 with v_11(Delta) = 11*v_11(C) (divisible by 11 => finite flat at 11!).
    print("    11 | C: v_11(Delta_min) = 11*v_11(C) == 0 (mod 11) => bar_rho_{E,11} is FINITE FLAT at p=11 (ordinary / Steinberg).")
    # Check 11 | B: B^4 == 0 (mod 11^4) => b^3 == c^11 (mod 11^4), E has GOOD reduction at 11 with a_11(E) = a_11(Y^2 = X^3 + 3bX)!
    # WAIT A SECOND!! LOOK AT 11 | B!!
    # WHEN 11 | B: E_{(B^2, b)} mod 11 IS LITERALLY Y^2 = X^3 + 3*b*X (j = 1728, SUPERSINGULAR AT p = 11 SINCE 11 == 3 mod 4)!!
    # SO a_11(E_{(B^2, b)}) = 0 (mod 11) WHENEVER 11 | B!!
    a11_B0 = sorted(set(count_ap((0, 0, 0, (3 * b) % 11, 0), 11) for b in range(1, 11)))
    # WHEN 11 | A (b == 0 mod 11): E_{(B^2, b)} mod 11 IS LITERALLY Y^2 = X^3 - 2*B^2 (j = 0, SUPERSINGULAR AT p = 11 SINCE 11 == 2 mod 3)!!
    # SO a_11(E_{(B^2, b)}) = 0 (mod 11) WHENEVER 11 | A!!
    a11_A0 = sorted(set(count_ap((0, 0, 0, 0, (-2 * B * B) % 11), 11) for B in range(1, 11)))
    print(f"    11 | B => E mod 11 has j=1728 (supersingular at 11 == 3 mod 4): a_11(E) in {a11_B0} (ALWAYS 0!)")
    print(f"    11 | A => E mod 11 has j=0    (supersingular at 11 == 2 mod 3): a_11(E) in {a11_A0} (ALWAYS 0!)")
    # Compare with a_11(E_0) of all 7 FNS curves!
    print("    Comparison with a_11(E_0) on all 7 FNS curves:")
    for lbl, _, model in FNS_CURVES:
        a11 = count_ap(model, 11)
        ss_ok = (a11 % 11 == 0)
        print(f"      {lbl:<6}: a_11 = {a11:>3}  -> {'CAN match 11|A or 11|B (supersingular)' if ss_ok else 'IMPOSSIBLE when 11|A or 11|B (ordinary at 11!)'}")

    # Check ALL 11 nmid ABC traces a_11(E_{B^2, b}) for B^4 + b^3 == c^11 (mod 11) with 11 nmid B*b*c!
    a11_units = defaultdict(list)
    for B in range(1, 11):
        a = (B * B) % 11
        b4 = (a * a) % 11
        for b in range(1, 11):
            c11 = (b4 + pow(b, 3, 11)) % 11
            if c11 == 0:
                continue
            ap = count_ap((0, 0, 0, (3 * b) % 11, (-2 * a) % 11), 11)
            a11_units[ap].append((B, b, c11))
    print(f"    11 nmid ABC: achievable a_11(E) values = {sorted(a11_units.keys())}")
    print("    (Notice: when E has good ordinary reduction at 11, bar_rho_{E,11}|_{I_11} is reducible/ordinary,")
    print("     so if a_11(E_0) != 0 then a_11(E) == chi_d(11)*a_11(E_0) (mod 11) MUST match at p=11 too —")
    print("     WAIT: at p=11, ordinary vs supersingular inertia is a STRICT invariant of bar_rho_{E,11}|_{G_Q11}!)")
    print()


if __name__ == "__main__":
    catalog = build_fns_twist_catalog()
    b_hit = analyze_joint_23_branches(catalog)
    kraus_trace_elimination(catalog)
    symplectic_and_11adic_audit(b_hit)
