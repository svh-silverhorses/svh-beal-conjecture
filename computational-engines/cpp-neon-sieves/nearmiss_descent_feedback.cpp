// SVH Ultra-Tight Near-Miss Harvester (|delta| <= 1e-13) & CF-Tangent Reverse-Recursion Editor
// ============================================================================================
// 1. Harvests GENUINE, non-degenerate, PAIRWISE-COPRIME 3-term near-misses:
//      A, B, C >= 2,  gcd(A,B) = gcd(A,C) = gcd(B,C) = 1
//    landing within |delta| <= 1e-13 (".0000000000001 of an integer") across Tier-4 targets
//    (3, 4, 11), (3, 5, 7), and (4, 5, 7) using exact 256-bit arithmetic (u256).
// 2. Feeds EVERY captured |delta| <= 1e-13 near-miss into an adaptive Reverse-Recursion /
//    Infinite-Descent Feedback Editor that uses each answer to edit the next recursion step:
//      - Exact 256-bit nonlinear projection + Continued-Fraction (CF) tangent-ridge convergents
//        of the dominant slope ratio (g_1 / g_0) combined with post-curvature 3rd-variable
//        residual cancellation (dX_2 = round(-R_mid / g_2))
//      - Exact p-adic Hensel valuation tracking (v_2, v_3, v_5, v_7, v_11 of |R_t|)
//      - Multi-step contracting feedback loop with exact nonlinear bounce-wall diagnosis.
//
// Compile:
//   clang++ -O3 -mcpu=native -flto -std=c++20 -pthread -Wall -Wextra \
//       nearmiss_descent_feedback.cpp -o nearmiss_descent_feedback

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

using u64  = uint64_t;
using u128 = unsigned __int128;

// ---------------------------------------------------------------------------
// Exact 256-Bit Unsigned Integer
// ---------------------------------------------------------------------------
struct u256 {
    u64 w[4] = {0, 0, 0, 0};
    constexpr u256() = default;
    constexpr explicit u256(u64 v) : w{v, 0, 0, 0} {}
    inline bool is_zero() const { return (w[0] | w[1] | w[2] | w[3]) == 0; }
};

static inline int cmp256(const u256 &a, const u256 &b) {
    for (int i = 3; i >= 0; --i) if (a.w[i] != b.w[i]) return (a.w[i] < b.w[i]) ? -1 : 1;
    return 0;
}

static inline u256 add256(const u256 &a, const u256 &b) {
    u256 r; u128 carry = 0;
    for (int i = 0; i < 4; ++i) {
        u128 s = static_cast<u128>(a.w[i]) + b.w[i] + carry;
        r.w[i] = static_cast<u64>(s); carry = s >> 64;
    }
    return r;
}

static inline u256 sub256(const u256 &a, const u256 &b) {
    u256 r; u64 borrow = 0;
    for (int i = 0; i < 4; ++i) {
        u128 ai = a.w[i], bi = static_cast<u128>(b.w[i]) + borrow;
        if (ai >= bi) { r.w[i] = static_cast<u64>(ai - bi); borrow = 0; }
        else { r.w[i] = static_cast<u64>((static_cast<u128>(1) << 64) + ai - bi); borrow = 1; }
    }
    return r;
}

static inline bool mul256_checked(const u256 &a, const u256 &b, u256 &out) {
    u64 r[4] = {0, 0, 0, 0};
    for (int i = 0; i < 4; ++i) {
        if (a.w[i] == 0) continue;
        u128 carry = 0;
        for (int j = 0; j < 4; ++j) {
            int k = i + j;
            u128 prod = static_cast<u128>(a.w[i]) * b.w[j] + carry;
            if (k < 4) { prod += r[k]; r[k] = static_cast<u64>(prod); carry = prod >> 64; }
            else if (prod != 0) return false;
        }
        if (carry != 0) return false;
    }
    out.w[0] = r[0]; out.w[1] = r[1]; out.w[2] = r[2]; out.w[3] = r[3];
    return true;
}

static inline bool pow_u256_le(u64 base, int exp, const u256 &limit, u256 &out) {
    if (base == 0) { out = u256(0ULL); return true; }
    if (base == 1) { out = u256(1ULL); return cmp256(out, limit) <= 0; }
    u256 res(1ULL), b(base);
    int e = exp;
    while (e > 0) {
        if (e & 1) {
            u256 tmp;
            if (!mul256_checked(res, b, tmp) || cmp256(tmp, limit) > 0) return false;
            res = tmp;
        }
        e >>= 1;
        if (e > 0) { u256 sq; if (!mul256_checked(b, b, sq)) return false; b = sq; }
    }
    out = res;
    return cmp256(res, limit) <= 0;
}

static inline bool pow_u256_safe(u64 base, int exp, u256 &out) {
    u256 res(1ULL), b(base);
    int e = exp;
    while (e > 0) {
        if (e & 1) { u256 tmp; if (!mul256_checked(res, b, tmp)) return false; res = tmp; }
        e >>= 1;
        if (e > 0) { u256 sq; if (!mul256_checked(b, b, sq)) return false; b = sq; }
    }
    out = res;
    return true;
}

static inline long double to_ld256(const u256 &a) {
    constexpr long double TWO64 = 18446744073709551616.0L;
    return (((static_cast<long double>(a.w[3]) * TWO64 +
              static_cast<long double>(a.w[2])) * TWO64 +
              static_cast<long double>(a.w[1])) * TWO64 +
              static_cast<long double>(a.w[0]));
}

static inline uint32_t mod256_u32(const u256 &a, uint32_t m) {
    u64 rem = 0;
    for (int i = 3; i >= 0; --i) {
        u128 cur = (static_cast<u128>(rem) << 64) | a.w[i];
        rem = static_cast<u64>(cur % m);
    }
    return static_cast<uint32_t>(rem);
}

static inline u256 div256_u32(const u256 &a, uint32_t d) {
    u256 q; u64 rem = 0;
    for (int i = 3; i >= 0; --i) {
        u128 cur = (static_cast<u128>(rem) << 64) | a.w[i];
        q.w[i] = static_cast<u64>(cur / d);
        rem = static_cast<u64>(cur % d);
    }
    return q;
}

static int val_p_u256(u256 v, uint32_t p) {
    if (v.is_zero()) return 999;
    int c = 0;
    while (mod256_u32(v, p) == 0) { v = div256_u32(v, p); ++c; }
    return c;
}

static inline u64 iroot256(const u256 &val, int k) {
    if (val.is_zero()) return 0;
    long double approx = std::pow(to_ld256(val), 1.0L / static_cast<long double>(k));
    u64 r = (approx > 1.8e19L) ? 10000000000000000000ULL : static_cast<u64>(approx);
    u256 p;
    if (!pow_u256_le(r, k, val, p)) {
        u64 hi = r, step = 1, lo = (hi > step) ? (hi - step) : 0;
        while (lo > 0 && !pow_u256_le(lo, k, val, p)) {
            hi = lo; step = (step <= (UINT64_MAX >> 1)) ? (step << 1) : UINT64_MAX;
            lo = (hi > step) ? (hi - step) : 0;
        }
        while (lo + 1 < hi) {
            u64 mid = lo + ((hi - lo) >> 1);
            if (pow_u256_le(mid, k, val, p)) lo = mid; else hi = mid;
        }
        return lo;
    }
    u64 lo = r, step = 1, hi = (lo <= UINT64_MAX - step) ? (lo + step) : UINT64_MAX;
    while (hi < UINT64_MAX && pow_u256_le(hi, k, val, p)) {
        lo = hi; step = (step <= (UINT64_MAX >> 1)) ? (step << 1) : UINT64_MAX;
        hi = (lo <= UINT64_MAX - step) ? (lo + step) : UINT64_MAX;
    }
    while (lo + 1 < hi) {
        u64 mid = lo + ((hi - lo) >> 1);
        if (pow_u256_le(mid, k, val, p)) lo = mid; else hi = mid;
    }
    return lo;
}

// ---------------------------------------------------------------------------
// Exact 256-Bit Evaluation of Any 3-Term Beal Near-Miss:
//   Equation form determined by `form`:
//     form == 0: A^x + C^z == B^y   (i.e. A^x ~ B^y - C^z, project A from (B, C))
//     form == 1: A^x + B^y == C^z   (i.e. C^z ~ A^x + B^y, project C or A from other two)
// ---------------------------------------------------------------------------
struct NearEval {
    bool valid = false;
    u64 A = 0, B = 0, C = 0;
    int form = 0;      // 0: A^x + C^z ~ B^y;  1: A^x + B^y ~ C^z
    char root_var = 'A'; // which root gives min |delta|
    u256 abs_R;
    int sign_R = 0;    // sign of (LHS - RHS), where form 0: (B^y - C^z) - A^x; form 1: (A^x + B^y) - C^z
    double abs_delta = 1.0; // min(|delta_A|, |delta_B|, |delta_C|) — exact root landing error!
    double delta_A = 1.0, delta_B = 1.0, delta_C = 1.0;
    double log10_M = 0.0;
    double log10_R = 0.0;
    double quality_proxy = 0.0;
};

static NearEval eval_triple(int x, int y, int z, u64 A, u64 B, u64 C, int form) {
    NearEval ev;
    if (A < 2 || B < 2 || C < 2) return ev;
    // Strict pairwise coprimality automatically rules out all 2-term degeneracies (A^x=B^y, etc.)!
    if (std::gcd(A, B) != 1 || std::gcd(A, C) != 1 || std::gcd(B, C) != 1) return ev;
    u256 Ax, By, Cz;
    if (!pow_u256_safe(A, x, Ax) || !pow_u256_safe(B, y, By) || !pow_u256_safe(C, z, Cz)) return ev;

    u256 lhs, rhs;
    if (form == 0) {
        // A^x + C^z vs B^y  =>  R = (B^y - C^z) - A^x = B^y - (A^x + C^z)
        if (Ax.w[3] > (UINT64_MAX >> 1) || Cz.w[3] > (UINT64_MAX >> 1)) return ev;
        rhs = add256(Ax, Cz);
        lhs = By;
    } else {
        // A^x + B^y vs C^z  =>  R = (A^x + B^y) - C^z
        if (Ax.w[3] > (UINT64_MAX >> 1) || By.w[3] > (UINT64_MAX >> 1)) return ev;
        lhs = add256(Ax, By);
        rhs = Cz;
    }
    int c = cmp256(lhs, rhs);
    ev.abs_R = (c >= 0) ? sub256(lhs, rhs) : sub256(rhs, lhs);
    ev.sign_R = (c == 0) ? 0 : (c > 0 ? +1 : -1);

    long double ld_R = to_ld256(ev.abs_R);
    long double ld_M = std::max({to_ld256(Ax), to_ld256(By), to_ld256(Cz)});
    long double gA = static_cast<long double>(x) * std::pow(static_cast<long double>(A), x - 1);
    long double gB = static_cast<long double>(y) * std::pow(static_cast<long double>(B), y - 1);
    long double gC = static_cast<long double>(z) * std::pow(static_cast<long double>(C), z - 1);

    ev.delta_A = static_cast<double>(ld_R / gA);
    ev.delta_B = static_cast<double>(ld_R / gB);
    ev.delta_C = static_cast<double>(ld_R / gC);
    ev.abs_delta = ev.delta_A;
    ev.root_var = 'A';
    if (ev.delta_B < ev.abs_delta) { ev.abs_delta = ev.delta_B; ev.root_var = 'B'; }
    if (ev.delta_C < ev.abs_delta) { ev.abs_delta = ev.delta_C; ev.root_var = 'C'; }

    ev.valid = true;
    ev.A = A; ev.B = B; ev.C = C; ev.form = form;
    ev.log10_M = static_cast<double>(std::log10(ld_M));
    ev.log10_R = (ld_R > 0.0L) ? static_cast<double>(std::log10(ld_R)) : -999.0;
    long double log_abc = std::log(static_cast<long double>(A)) +
                          std::log(static_cast<long double>(B)) +
                          std::log(static_cast<long double>(C));
    ev.quality_proxy = static_cast<double>(std::log(ld_M) / log_abc);
    return ev;
}

// Project nearest A given (B, C) for form 0 (A^x ~ B^y - C^z)
static NearEval project_A_form0(int x, int y, int z, u64 B, u64 C) {
    NearEval ev;
    if (B < 2 || C < 2 || std::gcd(B, C) != 1) return ev;
    u256 By, Cz;
    if (!pow_u256_safe(B, y, By) || !pow_u256_safe(C, z, Cz)) return ev;
    if (cmp256(By, Cz) <= 0) return ev;
    u256 tgt = sub256(By, Cz);
    u64 r = iroot256(tgt, x);
    if (r < 2) return ev;
    u256 p0, p1;
    if (!pow_u256_safe(r, x, p0) || !pow_u256_safe(r + 1, x, p1)) return ev;
    u64 A = (cmp256(sub256(p1, tgt), sub256(tgt, p0)) < 0) ? (r + 1) : r;
    return eval_triple(x, y, z, A, B, C, 0);
}

// Project nearest A given (B, C) for form 1 (A^x ~ C^z - B^y)
static NearEval project_A_form1(int x, int y, int z, u64 B, u64 C) {
    NearEval ev;
    if (B < 2 || C < 2 || std::gcd(B, C) != 1) return ev;
    u256 By, Cz;
    if (!pow_u256_safe(B, y, By) || !pow_u256_safe(C, z, Cz)) return ev;
    if (cmp256(Cz, By) <= 0) return ev;
    u256 tgt = sub256(Cz, By);
    u64 r = iroot256(tgt, x);
    if (r < 2) return ev;
    u256 p0, p1;
    if (!pow_u256_safe(r, x, p0) || !pow_u256_safe(r + 1, x, p1)) return ev;
    u64 A = (cmp256(sub256(p1, tgt), sub256(tgt, p0)) < 0) ? (r + 1) : r;
    return eval_triple(x, y, z, A, B, C, 1);
}

// ---------------------------------------------------------------------------
// Stage 1: Harvest Genuine Pairwise-Coprime Near-Misses with |delta| <= 1e-13
// ---------------------------------------------------------------------------
struct SeedHit {
    int x, y, z;
    std::string sig_id;
    std::string origin;
    NearEval ev;
};

static std::vector<SeedHit> harvest_nearmisses_1e13() {
    std::vector<SeedHit> all;
    constexpr double THRESH = 1e-13; // ".0000000000001 of an integer"

    // 1. (3, 4, 11): B = u^3 + 3k => B^4 - (u^4 + 4ku)^3 = 6 k^2 u^6 + 44 k^3 u^3 + 81 k^4 ~ C^11
    {
        std::vector<SeedHit> hits;
        for (int k = -18; k <= 18; ++k) {
            if (k == 0) continue;
            long double coef = 6.0L * static_cast<long double>(k) * k;
            for (u64 C = 2; C <= 2500; ++C) {
                long double C11 = std::pow(static_cast<long double>(C), 11.0L);
                long double u_est = std::pow(C11 / coef, 1.0L / 6.0L);
                if (u_est < 20.0L || u_est > 1.5e6L) continue;
                u64 u0 = static_cast<u64>(std::llround(u_est));
                for (int du = -2; du <= 2; ++du) {
                    if (du < 0 && u0 <= static_cast<u64>(-du)) continue;
                    u64 u = u0 + du;
                    int64_t Bs = static_cast<int64_t>(u) * static_cast<int64_t>(u) * static_cast<int64_t>(u) + 3LL * k;
                    if (Bs < 2) continue;
                    NearEval ev = project_A_form0(3, 4, 11, static_cast<u64>(Bs), C);
                    if (ev.valid && ev.abs_delta <= THRESH) {
                        hits.push_back({3, 4, 11, "(3,4,11)", "poly-cube-valley (k=" + std::to_string(k) + ")", ev});
                    }
                }
            }
        }
        std::sort(hits.begin(), hits.end(), [](const SeedHit &a, const SeedHit &b) {
            return a.ev.abs_delta < b.ev.abs_delta;
        });
        // Sample 6 diverse seeds spanning the full |delta| <= 1e-13 spectrum (from ~1e-13 down to best)
        const double fracs[6] = {0.99, 0.85, 0.65, 0.40, 0.15, 0.0};
        for (double fr : fracs) {
            if (hits.empty()) break;
            size_t idx = std::min(hits.size() - 1, static_cast<size_t>(fr * static_cast<double>(hits.size() - 1)));
            const auto &h = hits[idx];
            bool dup = false;
            for (const auto &ex : all) if (ex.sig_id == h.sig_id && ex.ev.B == h.ev.B && ex.ev.C == h.ev.C) dup = true;
            if (!dup) all.push_back(h);
        }
        std::cerr << "[Harvest (3,4,11)] Found " << hits.size() << " pairwise-coprime hits |delta| <= 1e-13 (best="
                  << (hits.empty() ? 1.0 : hits[0].ev.abs_delta) << ")\n";
    }

    // 2. (3, 5, 7): C = u^5 + 5k, B = u^7 + 7 k u^2 => C^7 - B^5 = 35 k^2 u^25 + 945 k^3 u^20 + ... ~ A^3!
    //    Landing error |delta_C| = |(A^3 + B^5)^(1/7) - C| ~ 2.3 * |k|^(4/3) * u^(-13.33) <= 1e-13 for u >= 12!
    {
        std::vector<SeedHit> hits;
        for (u64 u = 12; u <= 42; ++u) {
            u64 u2 = u * u, u5 = u2 * u2 * u, u7 = u5 * u2;
            for (int k = -12; k <= 12; ++k) {
                if (k == 0) continue;
                int64_t Cs = static_cast<int64_t>(u5) + 5LL * k;
                int64_t Bs = static_cast<int64_t>(u7) + 7LL * k * static_cast<int64_t>(u2);
                if (Cs < 2 || Bs < 2) continue;
                u64 C = static_cast<u64>(Cs), B = static_cast<u64>(Bs);
                for (int dB = -2; dB <= 2; ++dB) {
                    if (dB < 0 && B <= static_cast<u64>(-dB) + 1) continue;
                    NearEval ev = project_A_form1(3, 5, 7, B + dB, C);
                    if (ev.valid && ev.abs_delta <= THRESH) {
                        hits.push_back({3, 5, 7, "(3,5,7)", "quintic-septic-valley (u=" + std::to_string(u) + ",k=" + std::to_string(k) + ")", ev});
                    }
                }
            }
        }
        std::sort(hits.begin(), hits.end(), [](const SeedHit &a, const SeedHit &b) {
            return a.ev.abs_delta < b.ev.abs_delta;
        });
        const double fracs[6] = {0.99, 0.85, 0.65, 0.40, 0.15, 0.0};
        for (double fr : fracs) {
            if (hits.empty()) break;
            size_t idx = std::min(hits.size() - 1, static_cast<size_t>(fr * static_cast<double>(hits.size() - 1)));
            const auto &h = hits[idx];
            bool dup = false;
            for (const auto &ex : all) if (ex.sig_id == h.sig_id && ex.ev.B == h.ev.B && ex.ev.C == h.ev.C) dup = true;
            if (!dup) all.push_back(h);
        }
        std::cerr << "[Harvest (3,5,7)]  Found " << hits.size() << " pairwise-coprime hits |delta| <= 1e-13 (best="
                  << (hits.empty() ? 1.0 : hits[0].ev.abs_delta) << ")\n";
    }

    // 3. (4, 5, 7): B = u^4 + 4k => B^5 - (u^5 + 5ku)^4 = 10 k^2 u^12 + 140 k^3 u^8 + ... ~ C^7
    {
        std::vector<SeedHit> hits;
        for (int k = -16; k <= 16; ++k) {
            if (k == 0) continue;
            long double coef = 10.0L * static_cast<long double>(k) * k;
            for (u64 C = 2; C <= 180000; ++C) {
                long double C7 = std::pow(static_cast<long double>(C), 7.0L);
                long double u_est = std::pow(C7 / coef, 1.0L / 12.0L);
                if (u_est < 20.0L || u_est > 1.5e4L) continue;
                u64 u0 = static_cast<u64>(std::llround(u_est));
                for (int du = -1; du <= 1; ++du) {
                    if (du < 0 && u0 <= static_cast<u64>(-du)) continue;
                    u64 u = u0 + du;
                    int64_t Bs = static_cast<int64_t>(u) * u * u * u + 4LL * k;
                    if (Bs < 2) continue;
                    NearEval ev = project_A_form0(4, 5, 7, static_cast<u64>(Bs), C);
                    if (ev.valid && ev.abs_delta <= THRESH) {
                        hits.push_back({4, 5, 7, "(4,5,7)", "poly-quartic-valley (k=" + std::to_string(k) + ")", ev});
                    }
                }
            }
        }
        std::sort(hits.begin(), hits.end(), [](const SeedHit &a, const SeedHit &b) {
            return a.ev.abs_delta < b.ev.abs_delta;
        });
        const double fracs[6] = {0.99, 0.85, 0.65, 0.40, 0.15, 0.0};
        for (double fr : fracs) {
            if (hits.empty()) break;
            size_t idx = std::min(hits.size() - 1, static_cast<size_t>(fr * static_cast<double>(hits.size() - 1)));
            const auto &h = hits[idx];
            bool dup = false;
            for (const auto &ex : all) if (ex.sig_id == h.sig_id && ex.ev.B == h.ev.B && ex.ev.C == h.ev.C) dup = true;
            if (!dup) all.push_back(h);
        }
        std::cerr << "[Harvest (4,5,7)]  Found " << hits.size() << " pairwise-coprime hits |delta| <= 1e-13 (best="
                  << (hits.empty() ? 1.0 : hits[0].ev.abs_delta) << ")\n";
    }
    return all;
}

// Generate Continued-Fraction Convergent Denominators q_j of real number `alpha` (up to max_q)
static std::vector<int64_t> cf_denominators(long double alpha, int64_t max_q) {
    std::vector<int64_t> qs;
    long double x = std::abs(alpha);
    x -= std::floor(x);
    if (x < 1e-18L) return qs;
    int64_t q_prev2 = 0, q_prev1 = 1;
    for (int step = 0; step < 30; ++step) {
        if (x < 1e-16L) break;
        long double inv = 1.0L / x;
        if (inv > 1e15L) break;
        int64_t a = static_cast<int64_t>(std::floor(inv));
        if (a <= 0) break;
        // Also emit useful semiconvergents for denser tangent-ridge coverage
        for (int64_t m = 1; m <= std::min<int64_t>(a, 4); ++m) {
            int64_t sc = m * q_prev1 + q_prev2;
            if (sc > 0 && sc <= max_q) qs.push_back(sc);
        }
        if (a > max_q / std::max<int64_t>(1, q_prev1)) break;
        int64_t q_cur = a * q_prev1 + q_prev2;
        if (q_cur > max_q) break;
        qs.push_back(q_cur);
        q_prev2 = q_prev1;
        q_prev1 = q_cur;
        x = inv - static_cast<long double>(a);
    }
    std::sort(qs.begin(), qs.end());
    qs.erase(std::unique(qs.begin(), qs.end()), qs.end());
    return qs;
}

// ---------------------------------------------------------------------------
// Stage 2: CF-Tangent-Ridge Reverse-Recursion / Infinite-Descent Feedback Editor
// ---------------------------------------------------------------------------
struct DescentStepLog {
    int iter;
    u64 A, B, C;
    int64_t dA, dB, dC;
    double abs_delta;
    double log10_M;
    double log10_R;
    double contraction_ratio;
    double curvature_ratio;
    int v2_R, v3_R, v5_R, v7_R, v11_R;
    std::string edit_mode;
};

struct DescentTrajectory {
    SeedHit seed;
    std::vector<DescentStepLog> steps;
    double best_delta;
    double total_contraction;
    bool hit_exact_zero;
    std::string bounce_diagnosis;
};

static DescentTrajectory run_reverse_recursion_editor(const SeedHit &sh) {
    DescentTrajectory T;
    T.seed = sh;
    T.hit_exact_zero = false;

    NearEval cur = sh.ev;
    auto make_log = [&](int it, const NearEval &e, int64_t dA, int64_t dB, int64_t dC,
                        double cr, double kr, const std::string &mode) {
        DescentStepLog L;
        L.iter = it; L.A = e.A; L.B = e.B; L.C = e.C; L.dA = dA; L.dB = dB; L.dC = dC;
        L.abs_delta = e.abs_delta; L.log10_M = e.log10_M; L.log10_R = e.log10_R;
        L.contraction_ratio = cr; L.curvature_ratio = kr;
        L.v2_R  = val_p_u256(e.abs_R, 2);
        L.v3_R  = val_p_u256(e.abs_R, 3);
        L.v5_R  = val_p_u256(e.abs_R, 5);
        L.v7_R  = val_p_u256(e.abs_R, 7);
        L.v11_R = val_p_u256(e.abs_R, 11);
        L.edit_mode = mode;
        return L;
    };

    T.steps.push_back(make_log(0, cur, 0, 0, 0, 1.0, 0.0, "seed_nearmiss_<=1e-13"));

    // Run up to 5 adaptive multi-scale reverse-recursion feedback stages!
    // Each stage uses the updated near-miss answer (A_t, B_t, C_t, R_t) to re-linearize gradients,
    // recompute continued-fraction convergents, and adaptively widen the tangent-ridge edit cone!
    const int64_t form0_radii[5] = {40, 160, 480, 1200, 2400};
    const int64_t form1_radii[5] = {12, 48, 160, 400, 800};
    for (int iter = 1; iter <= 5; ++iter) {
        if (cur.abs_R.is_zero()) { T.hit_exact_zero = true; break; }

        NearEval best_next = cur;
        int64_t best_dA = 0, best_dB = 0, best_dC = 0;
        double best_curv = 0.0;
        std::string best_mode = "stalled_at_curvature_wall";

        long double gA = static_cast<long double>(sh.x) * std::pow(static_cast<long double>(cur.A), sh.x - 1);
        long double gB = static_cast<long double>(sh.y) * std::pow(static_cast<long double>(cur.B), sh.y - 1);
        long double gC = static_cast<long double>(sh.z) * std::pow(static_cast<long double>(cur.C), sh.z - 1);
        long double R_abs = to_ld256(cur.abs_R);

        auto try_candidate = [&](const NearEval &cand, const std::string &mode) {
            if (!cand.valid) return;
            if (cand.A == cur.A && cand.B == cur.B && cand.C == cur.C) return;
            if (cand.abs_delta < best_next.abs_delta * 0.999999) {
                int64_t dA = static_cast<int64_t>(cand.A) - static_cast<int64_t>(cur.A);
                int64_t dB = static_cast<int64_t>(cand.B) - static_cast<int64_t>(cur.B);
                int64_t dC = static_cast<int64_t>(cand.C) - static_cast<int64_t>(cur.C);
                long double cA = 0.5L * sh.x * (sh.x - 1) * std::pow(static_cast<long double>(cur.A), sh.x - 2) * dA * dA;
                long double cB = 0.5L * sh.y * (sh.y - 1) * std::pow(static_cast<long double>(cur.B), sh.y - 2) * dB * dB;
                long double cC = 0.5L * sh.z * (sh.z - 1) * std::pow(static_cast<long double>(cur.C), sh.z - 2) * dC * dC;
                double curv = static_cast<double>(std::max({cA, cB, cC}) / std::max(1.0L, R_abs));
                best_next = cand;
                best_dA = dA; best_dB = dB; best_dC = dC;
                best_curv = curv;
                best_mode = mode;
            }
        };

        if (cur.form == 0) {
            // Form 0: A^x + C^z ~ B^y  (e.g. (3,4,11), (4,5,7))
            // Adaptive radius + CF convergents + direct C-steered nonlinear B-projection!
            int64_t rad = form0_radii[iter - 1];
            std::vector<int64_t> dB_list;
            for (int64_t d = -rad; d <= rad; ++d) dB_list.push_back(d);
            auto qs = cf_denominators(gB / gA, std::min<int64_t>(rad * 200, static_cast<int64_t>(cur.B / 10)));
            for (int64_t q : qs) {
                for (int m = 1; m <= 3; ++m) {
                    dB_list.push_back(q * m);
                    dB_list.push_back(-q * m);
                }
            }
            std::sort(dB_list.begin(), dB_list.end());
            dB_list.erase(std::unique(dB_list.begin(), dB_list.end()), dB_list.end());

            u256 Cz_cur;
            pow_u256_safe(cur.C, sh.z, Cz_cur);

            for (int64_t dB : dB_list) {
                if (dB < 0 && cur.B <= static_cast<u64>(-dB) + 2) continue;
                u64 nB = static_cast<u64>(static_cast<int64_t>(cur.B) + dB);
                u256 By_new;
                if (!pow_u256_safe(nB, sh.y, By_new) || cmp256(By_new, Cz_cur) <= 0) continue;
                u256 T_mid = sub256(By_new, Cz_cur);
                u64 rA = iroot256(T_mid, sh.x);
                if (rA < 2) continue;
                u256 p0, p1;
                if (!pow_u256_safe(rA, sh.x, p0) || !pow_u256_safe(rA + 1, sh.x, p1)) continue;
                u256 d0 = sub256(T_mid, p0), d1 = sub256(p1, T_mid);
                bool hi = (cmp256(d1, d0) < 0);
                long double R_mid = hi ? -to_ld256(d1) : to_ld256(d0);
                long double dC_est = R_mid / gC;
                if (std::abs(dC_est) > static_cast<long double>(cur.C) * 0.25L) continue;
                int64_t dC0 = static_cast<int64_t>(std::llround(dC_est));
                std::string mtag = (std::abs(dB) <= rad) ? ("stage" + std::to_string(iter) + "_post_curv_dB_dC") : ("stage" + std::to_string(iter) + "_cf_ridge_dB_dC");
                for (int64_t off = -2; off <= 2; ++off) {
                    int64_t dC = dC0 + off;
                    if (dC < 0 && cur.C <= static_cast<u64>(-dC) + 2) continue;
                    u64 nC = static_cast<u64>(static_cast<int64_t>(cur.C) + dC);
                    try_candidate(project_A_form0(sh.x, sh.y, sh.z, nB, nC), mtag);
                }
            }
            // Also try valley-tangent dual projection: step C in [-rad/4, +rad/4], solve B along (A_cur^x + C'^z)^(1/y)!
            int64_t crad = std::max<int64_t>(8, rad / 6);
            u256 Ax_cur;
            pow_u256_safe(cur.A, sh.x, Ax_cur);
            for (int64_t dC = -crad; dC <= crad; ++dC) {
                if (dC == 0) continue;
                if (dC < 0 && cur.C <= static_cast<u64>(-dC) + 2) continue;
                u64 nC = static_cast<u64>(static_cast<int64_t>(cur.C) + dC);
                u256 Cz_new;
                if (!pow_u256_safe(nC, sh.z, Cz_new)) continue;
                if (Ax_cur.w[3] > (UINT64_MAX >> 1) || Cz_new.w[3] > (UINT64_MAX >> 1)) continue;
                u256 T_B = add256(Ax_cur, Cz_new);
                u64 B0 = iroot256(T_B, sh.y);
                for (int64_t off = -2; off <= 2; ++off) {
                    if (off < 0 && B0 <= static_cast<u64>(-off) + 2) continue;
                    try_candidate(project_A_form0(sh.x, sh.y, sh.z, static_cast<u64>(static_cast<int64_t>(B0) + off), nC),
                                  "stage" + std::to_string(iter) + "_dual_dC_projB");
                }
            }
        } else {
            // Form 1: A^x + B^y ~ C^z  (e.g. (3,5,7) with C^7 - B^5 ~ A^3)
            int64_t rad = form1_radii[iter - 1];
            std::vector<int64_t> dC_list;
            for (int64_t d = -rad; d <= rad; ++d) dC_list.push_back(d);
            auto qs = cf_denominators(gC / gB, std::min<int64_t>(rad * 200, static_cast<int64_t>(cur.C / 10)));
            for (int64_t q : qs) {
                for (int m = 1; m <= 2; ++m) {
                    dC_list.push_back(q * m);
                    dC_list.push_back(-q * m);
                }
            }
            std::sort(dC_list.begin(), dC_list.end());
            dC_list.erase(std::unique(dC_list.begin(), dC_list.end()), dC_list.end());

            u256 Ax_cur;
            pow_u256_safe(cur.A, sh.x, Ax_cur);

            for (int64_t dC : dC_list) {
                if (dC < 0 && cur.C <= static_cast<u64>(-dC) + 2) continue;
                u64 nC = static_cast<u64>(static_cast<int64_t>(cur.C) + dC);
                u256 Cz_new;
                if (!pow_u256_safe(nC, sh.z, Cz_new) || cmp256(Cz_new, Ax_cur) <= 0) continue;
                u256 T_B = sub256(Cz_new, Ax_cur);
                u64 B0 = iroot256(T_B, sh.y);
                if (B0 < 4) continue;
                std::string mtag = (std::abs(dC) <= rad) ? ("stage" + std::to_string(iter) + "_post_curv_dC_dB") : ("stage" + std::to_string(iter) + "_cf_ridge_dC_dB");
                for (int64_t off = -4; off <= 4; ++off) {
                    if (off < 0 && B0 <= static_cast<u64>(-off) + 2) continue;
                    u64 nB = static_cast<u64>(static_cast<int64_t>(B0) + off);
                    try_candidate(project_A_form1(sh.x, sh.y, sh.z, nB, nC), mtag);
                }
            }
        }

        if (best_dA == 0 && best_dB == 0 && best_dC == 0) {
            // Dynamically widen the tangent-ridge edit cone on the next stage!
            continue;
        }
        double cr = best_next.abs_delta / std::max(1e-300, cur.abs_delta);
        cur = best_next;
        T.steps.push_back(make_log(iter, cur, best_dA, best_dB, best_dC, cr, best_curv, best_mode));
        if (cur.abs_R.is_zero()) { T.hit_exact_zero = true; break; }
    }

    T.best_delta = cur.abs_delta;
    T.total_contraction = cur.abs_delta / std::max(1e-300, sh.ev.abs_delta);
    if (T.hit_exact_zero) {
        T.bounce_diagnosis = "EXACT_BEAL_SOLUTION_FOUND";
    } else if (T.steps.size() == 1) {
        T.bounce_diagnosis = "immediate_lattice_floor (local CF tangent cone cannot reduce |delta| further)";
    } else {
        double gain = sh.ev.abs_delta / std::max(1e-300, T.best_delta);
        std::ostringstream oss;
        oss << "contracted " << (T.steps.size() - 1) << " step(s) (" << std::fixed << std::setprecision(1)
            << gain << "x tighter) via CF-tangent post-curvature edit, then bounced off nonlinear/coprimality wall (final |delta|="
            << std::scientific << std::setprecision(2) << T.best_delta << ")";
        T.bounce_diagnosis = oss.str();
    }
    return T;
}

int main(int argc, char **argv) {
    std::string out_json = "nearmiss_descent_results.json";
    for (int i = 1; i < argc; ++i) {
        if (std::string(argv[i]) == "--out" && i + 1 < argc) out_json = argv[++i];
    }

    auto t0 = std::chrono::steady_clock::now();
    std::vector<SeedHit> seeds = harvest_nearmisses_1e13();
    std::vector<DescentTrajectory> trajs;
    trajs.reserve(seeds.size());

    std::cerr << "\n=== CF-TANGENT REVERSE-RECURSION / INFINITE-DESCENT FEEDBACK TRAJECTORIES (|delta| <= 1e-13) ===\n";
    std::cerr << "Sig      | Steps | Initial |delta| |  Edited |delta| |  Gain (x) | Root | Final 10^M | p-adic v(R) [2,3,5,7,11] | Last Mode\n";
    std::cerr << "---------+-------+-----------------+-----------------+-----------+------+------------+--------------------------+----------------------\n";

    for (const auto &s : seeds) {
        DescentTrajectory tr = run_reverse_recursion_editor(s);
        trajs.push_back(tr);
        const auto &fin = tr.steps.back();
        double gain = tr.seed.ev.abs_delta / std::max(1e-300, tr.best_delta);
        std::cerr << std::left << std::setw(8) << tr.seed.sig_id << " | "
                  << std::right << std::setw(5) << (tr.steps.size() - 1) << " | "
                  << std::scientific << std::setprecision(3) << std::setw(15) << tr.seed.ev.abs_delta << " | "
                  << std::setw(15) << tr.best_delta << " | "
                  << std::fixed << std::setprecision(1) << std::setw(9) << gain << " | "
                  << "  " << tr.seed.ev.root_var << "  | "
                  << "  10^" << std::setw(5) << std::setprecision(1) << fin.log10_M << " | "
                  << "[" << std::setw(2) << fin.v2_R << "," << std::setw(2) << fin.v3_R << ","
                  << std::setw(2) << fin.v5_R << "," << std::setw(2) << fin.v7_R << ","
                  << std::setw(2) << fin.v11_R << "]         | "
                  << fin.edit_mode << "\n";
    }

    auto t1 = std::chrono::steady_clock::now();
    double wall_s = std::chrono::duration<double>(t1 - t0).count();
    std::cerr << "\nCompleted " << trajs.size() << " near-miss reverse-recursion trajectories in "
              << std::fixed << std::setprecision(3) << wall_s << "s\n";

    std::ofstream fout(out_json);
    fout << "{\n"
         << "  \"engine\": \"nearmiss_descent_feedback\",\n"
         << "  \"threshold\": 1e-13,\n"
         << "  \"wall_seconds\": " << std::fixed << std::setprecision(4) << wall_s << ",\n"
         << "  \"trajectories\": [\n";
    for (size_t i = 0; i < trajs.size(); ++i) {
        const auto &tr = trajs[i];
        const auto &ini = tr.steps.front();
        const auto &fin = tr.steps.back();
        double gain = tr.seed.ev.abs_delta / std::max(1e-300, tr.best_delta);
        fout << "    {\n"
             << "      \"sig_id\": \"" << tr.seed.sig_id << "\",\n"
             << "      \"origin\": \"" << tr.seed.origin << "\",\n"
             << "      \"form\": \"" << (tr.seed.ev.form == 0 ? "A^x+C^z~B^y" : "A^x+B^y~C^z") << "\",\n"
             << "      \"root_var\": \"" << tr.seed.ev.root_var << "\",\n"
             << "      \"init_A\": " << ini.A << ", \"init_B\": " << ini.B << ", \"init_C\": " << ini.C << ",\n"
             << "      \"init_delta\": " << std::scientific << std::setprecision(6) << ini.abs_delta << ",\n"
             << "      \"init_log10_M\": " << std::fixed << std::setprecision(3) << ini.log10_M << ",\n"
             << "      \"final_A\": " << fin.A << ", \"final_B\": " << fin.B << ", \"final_C\": " << fin.C << ",\n"
             << "      \"final_delta\": " << std::scientific << std::setprecision(6) << fin.abs_delta << ",\n"
             << "      \"final_log10_M\": " << std::fixed << std::setprecision(3) << fin.log10_M << ",\n"
             << "      \"final_log10_R\": " << std::fixed << std::setprecision(3) << fin.log10_R << ",\n"
             << "      \"edit_steps\": " << (tr.steps.size() - 1) << ",\n"
             << "      \"contraction_gain_x\": " << std::fixed << std::setprecision(2) << gain << ",\n"
             << "      \"final_v_R\": \"" << fin.v2_R << "," << fin.v3_R << "," << fin.v5_R << "," << fin.v7_R << "," << fin.v11_R << "\",\n"
             << "      \"last_edit_mode\": \"" << fin.edit_mode << "\",\n"
             << "      \"hit_exact_zero\": " << (tr.hit_exact_zero ? "true" : "false") << ",\n"
             << "      \"diagnosis\": \"" << tr.bounce_diagnosis << "\",\n"
             << "      \"steps\": [";
        for (size_t j = 0; j < tr.steps.size(); ++j) {
            const auto &st = tr.steps[j];
            fout << "{\"iter\":" << st.iter
                 << ",\"A\":" << st.A << ",\"B\":" << st.B << ",\"C\":" << st.C
                 << ",\"dA\":" << st.dA << ",\"dB\":" << st.dB << ",\"dC\":" << st.dC
                 << ",\"delta\":" << std::scientific << std::setprecision(6) << st.abs_delta
                 << ",\"log10_M\":" << std::fixed << std::setprecision(3) << st.log10_M
                 << ",\"log10_R\":" << std::fixed << std::setprecision(3) << st.log10_R
                 << ",\"curv\":" << std::scientific << std::setprecision(3) << st.curvature_ratio
                 << ",\"v\":[" << st.v2_R << "," << st.v3_R << "," << st.v5_R << "," << st.v7_R << "," << st.v11_R << "]"
                 << ",\"mode\":\"" << st.edit_mode << "\"}"
                 << (j + 1 < tr.steps.size() ? "," : "");
        }
        fout << "]\n"
             << "    }" << (i + 1 < trajs.size() ? "," : "") << "\n";
    }
    fout << "  ]\n}\n";
    fout.close();
    std::cerr << "Wrote JSON to " << out_json << "\n";
    return 0;
}
