#!/usr/bin/env python3
"""
SVH Deep Live Experimental Probes for Gate 2 (A08: 121b1 to 50*P0)
& Gate 3 (A05: Genus-3 Darmon C_7 Full Degree-6 Weil Polynomial L_q(T))
"""

from fractions import Fraction
import json
import math
import os


def ec_add_121b1(P, Q):
    if P is None:
        return Q
    if Q is None:
        return P
    x1, y1 = P
    x2, y2 = Q
    if x1 == x2:
        if y1 + y2 + 1 == 0:
            return None
        lam = (3 * x1 * x1 - 2 * x1 - 7) / (2 * y1 + 1)
    else:
        lam = (y2 - y1) / (x2 - x1)
    x3 = lam * lam + 1 - x1 - x2
    y3 = -(lam * (x3 - x1) + y1 + 1)
    return (x3, y3)


# ---- Finite field F_{q^2} and F_{q^3} exact arithmetic for C_7 Weil L_q(T) ----
def fq_nonresidue(q):
    for a in range(2, q):
        if pow(a, (q - 1) // 2, q) == q - 1:
            return a
    raise RuntimeError("No QNR")


def fq2_mul(a, b, d, q):
    return ((a[0] * b[0] + d * a[1] * b[1]) % q, (a[0] * b[1] + a[1] * b[0]) % q)


def fq2_is_square(v, d, q):
    if v == (0, 0):
        return 0
    # Norm N(v) = v0^2 - d*v1^2 in F_q: v is a square in F_{q^2} iff N(v)^((q-1)/2) == 1 mod q!
    # Check: v^((q^2 - 1)/2) = (v^(q+1))^((q-1)/2) = N(v)^((q-1)/2)!! ONE LINE!!
    norm = (v[0] * v[0] - d * v[1] * v[1]) % q
    r = pow(norm, (q - 1) // 2, q)
    return 1 if r == 1 else -1


def poly_mod_mul(a, b, mod_poly, q):
    # Multiply two degree<=2 polynomials mod cubic t^3 + c1*t + c0 (mod_poly = (c0, c1))
    # Represent polynomial as (a0, a1, a2)
    r0 = a[0] * b[0]
    r1 = a[0] * b[1] + a[1] * b[0]
    r2 = a[0] * b[2] + a[1] * b[1] + a[2] * b[0]
    r3 = a[1] * b[2] + a[2] * b[1]
    r4 = a[2] * b[2]
    # Reduce t^3 = -c1*t - c0, t^4 = -c1*t^2 - c0*t
    c0, c1 = mod_poly
    out2 = (r2 - c1 * r4) % q
    out1 = (r1 - c1 * r3 - c0 * r4) % q
    out0 = (r0 - c0 * r3) % q
    return (out0, out1, out2)


def fq3_pow(a, exp, mod_poly, q):
    res = (1, 0, 0)
    base = a
    while exp > 0:
        if exp & 1:
            res = poly_mod_mul(res, base, mod_poly, q)
        base = poly_mod_mul(base, base, mod_poly, q)
        exp >>= 1
    return res


def find_irred_cubic(q):
    # Find t^3 + c1*t + c0 irreducible over F_q (no root in F_q!)
    for c1 in range(q):
        for c0 in range(1, q):
            if all((x * x * x + c1 * x + c0) % q != 0 for x in range(q)):
                return (c0, c1)
    raise RuntimeError("No irreducible cubic")


def eval_c7_fq1(x, W, C0, q):
    # W * (x^7 - 7x^5 + 14x^3 - 7x) + C0
    x2 = (x * x) % q
    x3 = (x2 * x) % q
    x5 = (x3 * x2) % q
    x7 = (x5 * x2) % q
    return (W * (x7 - 7 * x5 + 14 * x3 - 7 * x) + C0) % q


def count_c7_weil(A, B, q):
    W = (A ** 3 + B ** 5) % q
    C0 = (2 * (A ** 3 - B ** 5)) % q
    # 1. N1 = #C_7(F_q)
    leg = [-1] * q
    leg[0] = 0
    for r in range(1, q):
        leg[(r * r) % q] = 1
    N1 = 1
    for x in range(q):
        N1 += 1 + leg[eval_c7_fq1(x, W, C0, q)]

    # 2. N2 = #C_7(F_{q^2})
    d = fq_nonresidue(q)
    N2 = 1
    for a0 in range(q):
        for a1 in range(q):
            x = (a0, a1)
            x2 = fq2_mul(x, x, d, q)
            x3 = fq2_mul(x2, x, d, q)
            x5 = fq2_mul(x3, x2, d, q)
            x7 = fq2_mul(x5, x2, d, q)
            p0 = (W * (x7[0] - 7 * x5[0] + 14 * x3[0] - 7 * x[0]) + C0) % q
            p1 = (W * (x7[1] - 7 * x5[1] + 14 * x3[1] - 7 * x[1])) % q
            N2 += 1 + fq2_is_square((p0, p1), d, q)

    # 3. N3 = #C_7(F_{q^3})
    mp = find_irred_cubic(q)
    exp_half = (q ** 3 - 1) // 2
    N3 = 1
    for a0 in range(q):
        for a1 in range(q):
            for a2 in range(q):
                x = (a0, a1, a2)
                x2 = poly_mod_mul(x, x, mp, q)
                x3 = poly_mod_mul(x2, x, mp, q)
                x5 = poly_mod_mul(x3, x2, mp, q)
                x7 = poly_mod_mul(x5, x2, mp, q)
                v = (
                    (W * (x7[0] - 7 * x5[0] + 14 * x3[0] - 7 * x[0]) + C0) % q,
                    (W * (x7[1] - 7 * x5[1] + 14 * x3[1] - 7 * x[1])) % q,
                    (W * (x7[2] - 7 * x5[2] + 14 * x3[2] - 7 * x[2])) % q,
                )
                if v == (0, 0, 0):
                    N3 += 1
                else:
                    r = fq3_pow(v, exp_half, mp, q)
                    N3 += 2 if r == (1, 0, 0) else 0

    s1 = q + 1 - N1
    s2 = q * q + 1 - N2
    s3 = q ** 3 + 1 - N3
    e1 = s1
    assert (s1 * s1 - s2) % 2 == 0
    e2 = (s1 * s1 - s2) // 2
    assert (s1 ** 3 - 3 * s1 * s2 + 2 * s3) % 6 == 0
    e3 = (s1 ** 3 - 3 * s1 * s2 + 2 * s3) // 6

    # Reduced cubic h_q(u) = u^3 - A1*u^2 + A2*u - A3 where L_q(T) = T^3 * h_q(T^-1 + q*T)
    A1 = e1
    A2 = e2 - 3 * q
    A3 = e3 - 2 * q * e1
    disc_h = A1 * A1 * A2 * A2 - 4 * A2 ** 3 - 4 * A1 ** 3 * A3 - 27 * A3 * A3 + 18 * A1 * A2 * A3
    is_sq_disc = disc_h >= 0 and math.isqrt(disc_h) ** 2 == disc_h
    is_7_div_sq = is_sq_disc and (math.isqrt(disc_h) % 7 == 0)
    return {
        "q": q, "q_mod_7": q % 7,
        "N1": N1, "N2": N2, "N3": N3,
        "e1": e1, "e2": e2, "e3": e3,
        "A1": A1, "A2": A2, "A3": A3,
        "disc_h": disc_h,
        "disc_is_square": is_sq_disc,
        "sqrt_disc": math.isqrt(disc_h) if is_sq_disc else None,
        "sqrt_disc_div_by_7": is_7_div_sq,
    }


def main():
    print("=============================================================================")
    print("LIVE TEST 3 (GATE 2 — A08): 121b1 MORDELL-WEIL DEEP LADDER (n = 1 .. 50)")
    print("=============================================================================")
    P0 = (Fraction(4), Fraction(5))
    pt = None
    mw_rows = []
    for n in range(1, 51):
        pt = ec_add_121b1(pt, P0)
        x, y = pt
        assert y * y + y == x ** 3 - x ** 2 - 7 * x + 10
        h = math.log(max(abs(x.numerator), x.denominator))
        mw_rows.append({
            "n": n,
            "num_digits": len(str(abs(x.numerator))),
            "den_digits": len(str(x.denominator)),
            "h_naive": round(h, 4),
            "h_over_n2": round(h / (n * n), 6),
        })
        if n in (1, 5, 10, 20, 30, 40, 50):
            print(f"  {n:>2}*P_0: x_num={mw_rows[-1]['num_digits']:>3} digits, x_den={mw_rows[-1]['den_digits']:>3} digits | "
                  f"h_naive = {h:7.3f} | h/n^2 = {h/(n*n):.6f}")

    print("\n=============================================================================")
    print("LIVE TEST 4 (GATE 3 — A05): GENUS-3 DARMON C_7 EXACT DEGREE-6 WEIL L_q(T)")
    print("=============================================================================")
    weil_rows = []
    for q in [11, 13, 17, 19]:
        r = count_c7_weil(2, 3, q)
        weil_rows.append(r)
        kind = "SPLIT (q==+-1 mod 7)" if r["q_mod_7"] in (1, 6) else "INERT (deg-3 in Q(z7)+)"
        print(f"  q={q:>2} [{kind}]")
        print(f"    #C_7(F_q)={r['N1']}, #C_7(F_q^2)={r['N2']}, #C_7(F_q^3)={r['N3']}")
        print(f"    L_q(T) = 1 {(-r['e1']):+d}T {r['e2']:+d}T^2 {(-r['e3']):+d}T^3 {q*r['e2']:+d}T^4 {(-q*q*r['e1']):+d}T^5 +{q**3}T^6")
        print(f"    Reduced cubic h_q(u) = u^3 {(-r['A1']):+d}u^2 {r['A2']:+d}u {(-r['A3']):+d}")
        print(f"    disc(h_q) = {r['disc_h']}  |  PERFECT SQUARE? {r['disc_is_square']} (sqrt={r['sqrt_disc']}, 7|sqrt? {r['sqrt_disc_div_by_7']})")

    out_path = os.path.join(os.path.dirname(os.path.abspath(__file__)), "../results/gate23_deep_probe_results.json")
    with open(out_path, "w", encoding="utf-8") as f:
        json.dump({"mw_50": mw_rows, "c7_weil": weil_rows}, f, indent=2)
    print(f"\nWrote deep Gate 2 & 3 results to {out_path}")


if __name__ == "__main__":
    main()
