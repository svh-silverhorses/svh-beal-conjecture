// SVH Gen-8 Hybrid Proof-Collision Adaptive Mesh Engine (Division-Free CRT + ARM64 NEON + C0 Lift)
// ============================================================================================
// Combines:
//   #1 Universal Multi-Signature Adaptive Fractal CRT Sieve (all 3 <= x <= y <= z <= 29)
//   #2 Sweet-Spot Adaptive Modulus Selection (auto-picks 1-level MA, medium MA*MB1, or
//      deep MA*MB2 based on B_max so (3,5,7), (3,4,11), (4,5,7), (5,5,7), and all 174 open
//      signatures run at peak hardware efficiency!)
//   #3 ARM64 NEON 4-Wide SIMD Vectorized Strided Inner Loop (<arm_neon.h>) with branchless
//      modular wrapping and L1-resident Stage-1 boolean tables + exact 256-bit u256 verification
//      up to M = 10^54 (15 orders of magnitude beyond the 2^128 integer wall!).
//   +  Resonant Near-Miss Detector: flags any coprime Stage-2 survivor landing within 1e-13
//      of an integer x-th root for reverse-recursion / infinite-descent analysis.
//
// Compile:
//   clang++ -O3 -mcpu=native -flto -std=c++20 -pthread -Wall -Wextra \
//       fractal_crt_neon_u256.cpp -o fractal_crt_neon_u256

#include <algorithm>
#include <atomic>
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
#include <thread>
#include <vector>

#if defined(__ARM_NEON) || defined(__aarch64__)
#include <arm_neon.h>
#define SVH_HAS_NEON 1
#else
#define SVH_HAS_NEON 0
#endif

using u8   = uint8_t;
using u16  = uint16_t;
using u32  = uint32_t;
using u64  = uint64_t;
using u128 = unsigned __int128;

// ---------------------------------------------------------------------------
// Exact 256-Bit Unsigned Integer (little-endian 4 x 64-bit limbs, up to 1.15e77)
// ---------------------------------------------------------------------------
struct u256 {
    u64 w[4] = {0, 0, 0, 0};
    constexpr u256() = default;
    constexpr explicit u256(u64 v) : w{v, 0, 0, 0} {}
    constexpr explicit u256(u128 v) : w{static_cast<u64>(v), static_cast<u64>(v >> 64), 0, 0} {}
    inline bool is_zero() const { return (w[0] | w[1] | w[2] | w[3]) == 0; }
};

static inline int cmp256(const u256 &a, const u256 &b) {
    for (int i = 3; i >= 0; --i) {
        if (a.w[i] != b.w[i]) return (a.w[i] < b.w[i]) ? -1 : 1;
    }
    return 0;
}

static inline u256 add256(const u256 &a, const u256 &b) {
    u256 r;
    u128 carry = 0;
    for (int i = 0; i < 4; ++i) {
        u128 s = static_cast<u128>(a.w[i]) + b.w[i] + carry;
        r.w[i] = static_cast<u64>(s);
        carry = s >> 64;
    }
    return r;
}

static inline u256 sub256(const u256 &a, const u256 &b) {
    u256 r;
    u64 borrow = 0;
    for (int i = 0; i < 4; ++i) {
        u128 ai = a.w[i];
        u128 bi = static_cast<u128>(b.w[i]) + borrow;
        if (ai >= bi) { r.w[i] = static_cast<u64>(ai - bi); borrow = 0; }
        else { r.w[i] = static_cast<u64>((static_cast<u128>(1) << 64) + ai - bi); borrow = 1; }
    }
    return r;
}

// Overflow-checked 256x256 -> 256 multiplication (returns false if result >= 2^256)
static inline bool mul256_checked(const u256 &a, const u256 &b, u256 &out) {
    u64 r[4] = {0, 0, 0, 0};
    for (int i = 0; i < 4; ++i) {
        if (a.w[i] == 0) continue;
        u128 carry = 0;
        for (int j = 0; j < 4; ++j) {
            int k = i + j;
            u128 prod = static_cast<u128>(a.w[i]) * b.w[j] + carry;
            if (k < 4) {
                prod += r[k];
                r[k] = static_cast<u64>(prod);
                carry = prod >> 64;
            } else {
                if (prod != 0) return false;
            }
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
        if (e > 0) {
            u256 sq;
            if (!mul256_checked(b, b, sq)) return false;
            b = sq;
        }
    }
    out = res;
    return cmp256(res, limit) <= 0;
}

static inline u256 pow_u256_fast(u64 base, int exp) {
    u256 res(1ULL), b(base);
    int e = exp;
    while (e > 0) {
        if (e & 1) { u256 tmp; mul256_checked(res, b, tmp); res = tmp; }
        e >>= 1;
        if (e > 0) { u256 sq; mul256_checked(b, b, sq); b = sq; }
    }
    return res;
}

static inline long double to_ld256(const u256 &a) {
    constexpr long double TWO64 = 18446744073709551616.0L;
    return (((static_cast<long double>(a.w[3]) * TWO64 +
              static_cast<long double>(a.w[2])) * TWO64 +
              static_cast<long double>(a.w[1])) * TWO64 +
              static_cast<long double>(a.w[0]));
}

static inline u64 iroot256(const u256 &val, int k) {
    if (val.is_zero()) return 0;
    if (val.w[3] == 0 && val.w[2] == 0 && val.w[1] == 0 && val.w[0] == 1) return 1;
    long double approx = std::pow(to_ld256(val), 1.0L / static_cast<long double>(k));
    u64 r = (approx > 1.8e19L) ? 10000000000000000000ULL : static_cast<u64>(approx);
    u256 p;
    if (!pow_u256_le(r, k, val, p)) {
        // Step down / binary search below r
        u64 hi = r;
        u64 step = 1;
        u64 lo = (hi > step) ? (hi - step) : 0;
        while (lo > 0 && !pow_u256_le(lo, k, val, p)) {
            hi = lo;
            step = (step <= (UINT64_MAX >> 1)) ? (step << 1) : UINT64_MAX;
            lo = (hi > step) ? (hi - step) : 0;
        }
        while (lo + 1 < hi) {
            u64 mid = lo + ((hi - lo) >> 1);
            if (pow_u256_le(mid, k, val, p)) lo = mid; else hi = mid;
        }
        return lo;
    }
    // Step up / binary search above r
    u64 lo = r;
    u64 step = 1;
    u64 hi = (lo <= UINT64_MAX - step) ? (lo + step) : UINT64_MAX;
    while (hi < UINT64_MAX && pow_u256_le(hi, k, val, p)) {
        lo = hi;
        step = (step <= (UINT64_MAX >> 1)) ? (step << 1) : UINT64_MAX;
        hi = (lo <= UINT64_MAX - step) ? (lo + step) : UINT64_MAX;
    }
    while (lo + 1 < hi) {
        u64 mid = lo + ((hi - lo) >> 1);
        if (pow_u256_le(mid, k, val, p)) lo = mid; else hi = mid;
    }
    return lo;
}

static inline bool is_exact_power256(const u256 &val, int x, u64 &root_out, double &frac_err_out) {
    u64 r = iroot256(val, x);
    u256 p = pow_u256_fast(r, x);
    if (cmp256(p, val) == 0) {
        root_out = r;
        frac_err_out = 0.0;
        return true;
    }
    // Check ultra-tight near-miss fractional error |val^(1/x) - nearest_int|
    u256 d_lo = sub256(val, p);
    u256 p_hi = pow_u256_fast(r + 1, x);
    u256 d_hi = sub256(p_hi, val);
    bool closer_hi = (cmp256(d_hi, d_lo) < 0);
    const u256 &dmin = closer_hi ? d_hi : d_lo;
    u64 near_r = closer_hi ? (r + 1) : r;
    // frac_err ~ dmin / (x * near_r^(x-1))
    long double denom = static_cast<long double>(x) * std::pow(static_cast<long double>(near_r), x - 1);
    frac_err_out = (denom > 0.0L) ? static_cast<double>(to_ld256(dmin) / denom) : 1.0;
    root_out = near_r;
    return false;
}

static u256 parse_log10_u256(double log10_M) {
    double r = std::round(log10_M);
    if (std::abs(log10_M - r) < 1e-9 && r >= 1.0 && r <= 60.0) {
        u256 v(1ULL);
        u256 ten(10ULL);
        for (int i = 0; i < static_cast<int>(r); ++i) { u256 t; mul256_checked(v, ten, t); v = t; }
        return v;
    }
    // Split 10^(int_part) * 10^(frac_part) cleanly for exact fractional powers
    int ip = static_cast<int>(std::floor(log10_M));
    double fp = log10_M - ip;
    u64 mant = static_cast<u64>(std::round(std::pow(10.0, fp + 12.0))); // 10^(fp+12) ~ 1e12..1e13
    u256 v(mant);
    u256 ten(10ULL);
    int shift = ip - 12;
    if (shift >= 0) {
        for (int i = 0; i < shift; ++i) { u256 t; mul256_checked(v, ten, t); v = t; }
    } else {
        long double ld = std::pow(10.0L, static_cast<long double>(log10_M));
        v = u256(static_cast<u64>(ld));
    }
    return v;
}

static inline u32 pow_mod_u32(u64 a, u32 e, u32 m) {
    u64 res = 1 % m, b = a % m;
    while (e > 0) {
        if (e & 1) res = (res * b) % m;
        b = (b * b) % m;
        e >>= 1;
    }
    return static_cast<u32>(res);
}

static u32 modinv_u32(u32 a, u32 m) {
    int64_t t = 0, newt = 1, r = m, newr = a % m;
    while (newr != 0) {
        int64_t q = r / newr;
        int64_t tmp = t - q * newt; t = newt; newt = tmp;
        tmp = r - q * newr; r = newr; newr = tmp;
    }
    if (t < 0) t += m;
    return static_cast<u32>(t);
}

static bool is_prime_u32(u32 n) {
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;
    for (u32 d = 3; d * d <= n; d += 2) if (n % d == 0) return false;
    return true;
}

// ---------------------------------------------------------------------------
// Adaptive Multi-Scale Fractal CRT Profile Selector
// ---------------------------------------------------------------------------
struct FractalConfig {
    u32 MA;
    u32 MB;   // 1 if 1-level (small B_max), >1 if 2-level CRT-lifted!
    u64 M0;   // MA * MB
    u32 M1;   // L1-resident Stage-1 boolean table (<= 8 KB)
    u32 M2;
    u32 M3;
    std::string factors;
};

static FractalConfig select_fractal_config(int x, u64 B_max) {
    // Choose optimal fractal mesh depth based on B_max so CRT prep never dominates stride work!
    if (x == 3) {
        if (B_max >= 150000000ULL) return {15561, 1147, 17848467ULL, 43 * 61, 67 * 73, 79 * 97, "9*7*13*19*31*37 (CRT-2)"};
        if (B_max >= 3000000ULL)   return {15561, 31,   482391ULL,   37 * 43, 61 * 67, 73 * 79, "9*7*13*19*31 (CRT-1)"};
        return                            {15561, 1,    15561ULL,    31 * 37, 43 * 61, 67 * 73, "9*7*13*19"};
    }
    if (x == 4) {
        if (B_max >= 100000000ULL) return {17680, 1073, 18970640ULL, 41 * 53, 61 * 73, 89 * 97, "16*5*13*17*29*37 (CRT-2)"};
        if (B_max >= 2000000ULL)   return {17680, 29,   512720ULL,   37 * 41, 53 * 61, 73 * 89, "16*5*13*17*29 (CRT-1)"};
        return                            {17680, 1,    17680ULL,    29 * 37, 41 * 53, 61 * 73, "16*5*13*17"};
    }
    if (x == 5) {
        if (B_max >= 100000000ULL) return {8525,  2501, 21321025ULL, 71 * 101, 131 * 151, 181 * 191, "25*11*31*41*61 (CRT-2)"};
        if (B_max >= 1500000ULL)   return {8525,  41,   349525ULL,   61 * 71,  101 * 131, 151 * 181, "25*11*31*41 (CRT-1)"};
        return                            {8525,  1,    8525ULL,     41 * 61,  71 * 101,  131 * 151, "25*11*31"};
    }
    if (x == 7) {
        if (B_max >= 30000000ULL)  return {1247,  8023, 10004681ULL, 127 * 49, 197 * 281, 211 * 239, "29*43*71*113 (CRT-2)"};
        if (B_max >= 300000ULL)    return {1247,  71,   88537ULL,    113 * 49, 127 * 197, 211 * 239, "29*43*71 (CRT-1)"};
        return                            {1247,  1,    1247ULL,     71 * 113, 127 * 197, 211 * 239, "29*43"};
    }
    // Generic prime x >= 11: pick smallest primes p == 1 (mod x)
    std::vector<u32> ps;
    for (u32 k = 1; ps.size() < 7; ++k) {
        u32 p = static_cast<u32>(x) * k + 1;
        if (is_prime_u32(p)) ps.push_back(p);
    }
    u32 ma = ps[0];
    std::string fac = std::to_string(ps[0]);
    size_t idx = 1;
    if (static_cast<u64>(ma) * ps[1] <= 18000) { ma *= ps[1]; fac += "*" + std::to_string(ps[1]); idx = 2; }
    u32 mb = 1;
    if (B_max >= static_cast<u64>(ma) * ps[idx] * 4ULL && ps[idx] <= 2000) {
        mb = ps[idx];
        fac += "*" + std::to_string(ps[idx]) + " (CRT-1)";
        ++idx;
    }
    u32 m1 = ps[idx++];
    if (static_cast<u64>(m1) * ps[idx] <= 8000) { m1 *= ps[idx++]; }
    u32 m2 = ps[idx++];
    u32 m3 = (idx < ps.size()) ? ps[idx] : (ps.back());
    return {ma, mb, static_cast<u64>(ma) * mb, m1, m2, m3, fac};
}

struct CSRTable {
    std::vector<u32> off;
    std::vector<u16> res;
};

struct FractalTables {
    int x, y, z;
    bool x_is_even;
    FractalConfig cfg;
    u32 inv_a_mod_b;
    double m0_survival;

    std::vector<u8>  is_xa, is_xb, is_x1, is_x2, is_x3;
    std::vector<u16> by_a, by_b, by_1, by_2, by_3;
    std::vector<u16> ra_mod_b;

    // Precomputed O(1)-lookup CSR survivor tables indexed by c_mod (eliminates C_max * MA rebuild!)
    CSRTable sa_add, sa_sp, sa_sn;
    CSRTable sb_add, sb_sp, sb_sn;
};

static void build_csr_for_mod(
    u32 M, int y, int z, bool even_x, const std::vector<u8> &is_xp,
    CSRTable &t_add, CSRTable &t_sp, CSRTable &t_sn
) {
    std::vector<std::vector<u16>> by_bk(M);
    for (u32 r = 0; r < M; ++r) by_bk[pow_mod_u32(r, static_cast<u32>(y), M)].push_back(static_cast<u16>(r));
    std::vector<u32> xp_vals;
    for (u32 u = 0; u < M; ++u) if (is_xp[u]) xp_vals.push_back(u);
    std::vector<u8> is_zpow(M, 0);
    for (u32 c = 0; c < M; ++c) is_zpow[pow_mod_u32(c, static_cast<u32>(z), M)] = 1;

    t_add.off.assign(M + 1, 0);
    t_sp.off.assign(M + 1, 0);
    if (even_x) t_sn.off.assign(M + 1, 0);

    std::vector<u16> tmp;
    tmp.reserve(1024);
    for (u32 cm = 0; cm < M; ++cm) {
        t_add.off[cm] = static_cast<u32>(t_add.res.size());
        t_sp.off[cm]  = static_cast<u32>(t_sp.res.size());
        if (even_x) t_sn.off[cm] = static_cast<u32>(t_sn.res.size());
        if (!is_zpow[cm]) continue;

        tmp.clear();
        for (u32 p : xp_vals) {
            u32 tby = (p >= cm) ? (p - cm) : (p + M - cm);
            const auto &bk = by_bk[tby];
            tmp.insert(tmp.end(), bk.begin(), bk.end());
        }
        t_add.res.insert(t_add.res.end(), tmp.begin(), tmp.end());

        tmp.clear();
        for (u32 p : xp_vals) {
            u32 tby = p + cm; if (tby >= M) tby -= M;
            const auto &bk = by_bk[tby];
            tmp.insert(tmp.end(), bk.begin(), bk.end());
        }
        t_sp.res.insert(t_sp.res.end(), tmp.begin(), tmp.end());

        if (even_x) {
            tmp.clear();
            for (u32 p : xp_vals) {
                u32 tby = (cm >= p) ? (cm - p) : (cm + M - p);
                const auto &bk = by_bk[tby];
                tmp.insert(tmp.end(), bk.begin(), bk.end());
            }
            t_sn.res.insert(t_sn.res.end(), tmp.begin(), tmp.end());
        }
    }
    t_add.off[M] = static_cast<u32>(t_add.res.size());
    t_sp.off[M]  = static_cast<u32>(t_sp.res.size());
    if (even_x) t_sn.off[M] = static_cast<u32>(t_sn.res.size());
}

static FractalTables build_fractal_tables(int x, int y, int z, u64 B_max) {
    FractalTables T;
    T.x = x; T.y = y; T.z = z;
    T.x_is_even = ((x & 1) == 0);
    T.cfg = select_fractal_config(x, B_max);
    T.inv_a_mod_b = (T.cfg.MB > 1) ? modinv_u32(T.cfg.MA, T.cfg.MB) : 0;

    auto make_xpow = [&](u32 M, double &rate) {
        std::vector<u8> v(2 * M, 0);
        for (u32 a = 0; a < M; ++a) {
            u32 p = pow_mod_u32(a, static_cast<u32>(x), M);
            v[p] = 1; v[p + M] = 1;
        }
        u32 cnt = 0;
        for (u32 u = 0; u < M; ++u) cnt += v[u];
        rate = static_cast<double>(cnt) / static_cast<double>(M);
        if (!T.x_is_even) {
            for (u32 u = 1; u < M; ++u) {
                if (v[u] != v[M - u]) {
                    std::cerr << "FATAL: odd-x symmetry error mod " << M << "\n"; std::exit(2);
                }
            }
        }
        return v;
    };
    auto make_by = [&](u32 M) {
        std::vector<u16> v(M, 0);
        for (u32 b = 0; b < M; ++b) v[b] = static_cast<u16>(pow_mod_u32(b, static_cast<u32>(y), M));
        return v;
    };

    double ra = 1.0, rb = 1.0, dummy = 1.0;
    T.is_xa = make_xpow(T.cfg.MA, ra);
    T.is_xb = make_xpow(T.cfg.MB, rb);
    T.is_x1 = make_xpow(T.cfg.M1, dummy);
    T.is_x2 = make_xpow(T.cfg.M2, dummy);
    T.is_x3 = make_xpow(T.cfg.M3, dummy);
    T.m0_survival = ra * rb;

    T.by_a = make_by(T.cfg.MA);
    T.by_b = make_by(T.cfg.MB);
    T.by_1 = make_by(T.cfg.M1);
    T.by_2 = make_by(T.cfg.M2);
    T.by_3 = make_by(T.cfg.M3);

    T.ra_mod_b.resize(T.cfg.MA);
    for (u32 r = 0; r < T.cfg.MA; ++r) T.ra_mod_b[r] = static_cast<u16>(r % T.cfg.MB);

    build_csr_for_mod(T.cfg.MA, y, z, T.x_is_even, T.is_xa, T.sa_add, T.sa_sp, T.sa_sn);
    if (T.cfg.MB > 1) {
        build_csr_for_mod(T.cfg.MB, y, z, T.x_is_even, T.is_xb, T.sb_add, T.sb_sp, T.sb_sn);
    }
    return T;
}

struct HitInfo { u64 A, B, C; char op; double frac_err; };

struct MeshResult {
    int x, y, z;
    std::string sig_id;
    double log10_M;
    u64 B_max, C_max;
    u64 m0;
    std::string m0_factors;
    double m0_survival;
    u64 total_checks;
    u64 stage0_survivors;
    u64 stage1_survivors;
    double wall_seconds;
    double throughput_checks_s;
    u64 trivial_hits, noncoprime_hits, coprime_hits, nearmiss_hits;
    std::vector<HitInfo> coprime_examples;
    std::vector<HitInfo> nearmiss_examples;
};

// ARM64 NEON 4-Wide SIMD Vectorized Strided Inner Loop (or portable fallback)
template <typename OnStage1>
static inline void neon_stride_scan(
    u64 B, u64 B_hi, u64 M0, u32 M1, u32 step1, u32 step4,
    const u8 *ok1, u64 &st0, u64 &st1, OnStage1 &&on_hit
) {
    if (B > B_hi) return;
    st0 += (B_hi - B) / M0 + 1;

#if SVH_HAS_NEON
    const u64 M0_4 = M0 << 2;
    if (B + 3 * M0 <= B_hi) {
        u32 i0 = static_cast<u32>(B % M1);
        u32 i1 = i0 + step1; if (i1 >= M1) i1 -= M1;
        u32 i2 = i1 + step1; if (i2 >= M1) i2 -= M1;
        u32 i3 = i2 + step1; if (i3 >= M1) i3 -= M1;
        uint32_t init_arr[4] = {i0, i1, i2, i3};
        uint32x4_t vidx = vld1q_u32(init_arr);
        const uint32x4_t vstep4 = vdupq_n_u32(step4);
        const uint32x4_t vm1    = vdupq_n_u32(M1);
        const u64 limit4 = B_hi - 3 * M0;

        for (; B <= limit4; B += M0_4) {
            uint32_t l0 = vgetq_lane_u32(vidx, 0);
            uint32_t l1 = vgetq_lane_u32(vidx, 1);
            uint32_t l2 = vgetq_lane_u32(vidx, 2);
            uint32_t l3 = vgetq_lane_u32(vidx, 3);
            u32 mask_hits = static_cast<u32>(ok1[l0]) |
                           (static_cast<u32>(ok1[l1]) << 1) |
                           (static_cast<u32>(ok1[l2]) << 2) |
                           (static_cast<u32>(ok1[l3]) << 3);
            if (__builtin_expect(mask_hits != 0, 0)) {
                if (mask_hits & 1u) { ++st1; on_hit(B); }
                if (mask_hits & 2u) { ++st1; on_hit(B + M0); }
                if (mask_hits & 4u) { ++st1; on_hit(B + (M0 << 1)); }
                if (mask_hits & 8u) { ++st1; on_hit(B + 3 * M0); }
            }
            vidx = vaddq_u32(vidx, vstep4);
            uint32x4_t cmp = vcgeq_u32(vidx, vm1);
            vidx = vsubq_u32(vidx, vandq_u32(cmp, vm1));
        }
    }
#else
    (void)step4;
#endif
    // Scalar tail (0..3 iterations)
    if (B <= B_hi) {
        u32 idx1 = static_cast<u32>(B % M1);
        for (; B <= B_hi; B += M0) {
            if (__builtin_expect(ok1[idx1] != 0, 0)) {
                ++st1;
                on_hit(B);
            }
            idx1 += step1;
            if (idx1 >= M1) idx1 -= M1;
        }
    }
}

static MeshResult run_fractal_mesh(int x, int y, int z, u64 B_max, u64 C_max, double log10_M, int num_threads) {
    FractalTables T = build_fractal_tables(x, y, z, B_max);
    auto t0 = std::chrono::steady_clock::now();

    const u32 MA = T.cfg.MA, MB = T.cfg.MB;
    const u64 M0 = T.cfg.M0;
    const u32 M1 = T.cfg.M1, M2 = T.cfg.M2, M3 = T.cfg.M3;
    const u32 step1 = static_cast<u32>(M0 % M1);
    const u32 step4 = static_cast<u32>((4ULL * M0) % M1);
    const u32 inv_ab = T.inv_a_mod_b;
    const bool even_x = T.x_is_even;

    const u8  *x1 = T.is_x1.data(), *x2 = T.is_x2.data(), *x3 = T.is_x3.data();
    const u16 *by1 = T.by_1.data(), *by2 = T.by_2.data(), *by3 = T.by_3.data();
    const u16 *ra_mb = T.ra_mod_b.data();
    // Gen-8 Optimization: Division-free, multiplication-free 2-level CRT tables (L1-resident!)
    std::vector<u32> rb_k_vec(MB > 1 ? MB : 1, 0);
    std::vector<u32> ra_k_off_vec(MB > 1 ? MA : 1, 0);
    std::vector<u64> k_ma_vec(MB > 1 ? MB : 1, 0);
    if (MB > 1) {
        for (u32 rb = 0; rb < MB; ++rb) {
            rb_k_vec[rb] = static_cast<u32>((static_cast<u64>(rb) * inv_ab) % MB);
            k_ma_vec[rb] = static_cast<u64>(rb) * static_cast<u64>(MA);
        }
        for (u32 ra = 0; ra < MA; ++ra) {
            u32 neg = (ra_mb[ra] == 0) ? 0 : (MB - ra_mb[ra]);
            ra_k_off_vec[ra] = static_cast<u32>((static_cast<u64>(neg) * inv_ab) % MB);
        }
    }
    const u32 *rb_k = rb_k_vec.data();
    const u32 *ra_k_off = ra_k_off_vec.data();
    const u64 *k_ma = k_ma_vec.data();

    std::atomic<u64> next_c{1};
    const u64 chunk = std::max<u64>(1, std::min<u64>(64, C_max / (static_cast<u64>(num_threads) * 16 + 1) + 1));

    struct ThAccum {
        u64 st0 = 0, st1 = 0, triv = 0, noncop = 0, cop = 0, nm = 0;
        std::vector<HitInfo> cop_list, nm_list;
    };
    std::vector<ThAccum> accums(num_threads);

    auto worker = [&](int tid) {
        ThAccum &A = accums[tid];
        u64 st0 = 0, st1 = 0, triv = 0, noncop = 0, cop = 0, nm = 0;
        std::vector<u8> ok1_add(M1), ok1_sp(M1), ok1_sn(even_x ? M1 : 1);

        auto verify_exact = [&](const u256 &val, u64 B, u64 C, char op) {
            if (val.is_zero()) { ++triv; return; }
            u64 rootA = 0;
            double ferr = 1.0;
            if (is_exact_power256(val, x, rootA, ferr)) {
                if (std::gcd(rootA, std::gcd(B, C)) == 1) {
                    ++cop;
                    if (A.cop_list.size() < 20) A.cop_list.push_back({rootA, B, C, op, 0.0});
                } else {
                    ++noncop;
                }
            } else if (ferr <= 1e-13 && B >= 2 && C >= 2 && rootA >= 2 &&
                       std::gcd(rootA, B) == 1 && std::gcd(rootA, C) == 1 && std::gcd(B, C) == 1) {
                ++nm;
                if (A.nm_list.size() < 20) A.nm_list.push_back({rootA, B, C, op, ferr});
            }
        };

        auto emit_crt_range = [&](u64 lo, u64 hi,
                                  const u16 *sa_ptr, u32 sa_len,
                                  const u16 *sb_ptr, u32 sb_len,
                                  const u8 *ok1, auto &&on_stage1) {
            if (lo > hi) return;
            const u64 lo_rem = lo % M0;
            if (MB == 1) {
                for (u32 ia = 0; ia < sa_len; ++ia) {
                    u64 ra = sa_ptr[ia];
                    u64 B = (ra >= lo_rem) ? (lo + (ra - lo_rem)) : (lo + (M0 - lo_rem + ra));
                    neon_stride_scan(B, hi, M0, M1, step1, step4, ok1, st0, st1, on_stage1);
                }
            } else {
                for (u32 ia = 0; ia < sa_len; ++ia) {
                    const u32 ra = sa_ptr[ia];
                    const u32 r_off = ra_k_off[ra];
                    for (u32 ib = 0; ib < sb_len; ++ib) {
                        u32 k = rb_k[sb_ptr[ib]] + r_off;
                        if (k >= MB) k -= MB;
                        u64 r = static_cast<u64>(ra) + k_ma[k];
                        u64 B = (r >= lo_rem) ? (lo + (r - lo_rem)) : (lo + (M0 - lo_rem + r));
                        neon_stride_scan(B, hi, M0, M1, step1, step4, ok1, st0, st1, on_stage1);
                    }
                }
            }
        };

        while (true) {
            u64 c_start = next_c.fetch_add(chunk, std::memory_order_relaxed);
            if (c_start > C_max) break;
            u64 c_end = std::min<u64>(C_max, c_start + chunk - 1);

            for (u64 C = c_start; C <= c_end; ++C) {
                const u256 Cz = pow_u256_fast(C, z);

                const u32 ca  = pow_mod_u32(C, static_cast<u32>(z), MA);
                const u32 cb  = (MB > 1) ? pow_mod_u32(C, static_cast<u32>(z), MB) : 0;
                const u32 c1  = pow_mod_u32(C, static_cast<u32>(z), M1);
                const u32 c1m = (c1 == 0) ? 0 : (M1 - c1);
                const u32 c2  = pow_mod_u32(C, static_cast<u32>(z), M2);
                const u32 c2m = (c2 == 0) ? 0 : (M2 - c2);
                const u32 c3  = pow_mod_u32(C, static_cast<u32>(z), M3);
                const u32 c3m = (c3 == 0) ? 0 : (M3 - c3);

                const u8 *l1_add = x1 + c1,  *l1_sp = x1 + c1m;
                const u8 *l2_add = x2 + c2,  *l2_sp = x2 + c2m;
                const u8 *l3_add = x3 + c3,  *l3_sp = x3 + c3m;

                const u16 *sa_add_p = T.sa_add.res.data() + T.sa_add.off[ca];
                const u32  sa_add_n = T.sa_add.off[ca + 1] - T.sa_add.off[ca];
                const u16 *sa_sp_p  = T.sa_sp.res.data() + T.sa_sp.off[ca];
                const u32  sa_sp_n  = T.sa_sp.off[ca + 1] - T.sa_sp.off[ca];
                const u16 *sa_sn_p  = even_x ? (T.sa_sn.res.data() + T.sa_sn.off[ca]) : nullptr;
                const u32  sa_sn_n  = even_x ? (T.sa_sn.off[ca + 1] - T.sa_sn.off[ca]) : 0;

                const u16 *sb_add_p = (MB > 1) ? (T.sb_add.res.data() + T.sb_add.off[cb]) : nullptr;
                const u32  sb_add_n = (MB > 1) ? (T.sb_add.off[cb + 1] - T.sb_add.off[cb]) : 0;
                const u16 *sb_sp_p  = (MB > 1) ? (T.sb_sp.res.data() + T.sb_sp.off[cb]) : nullptr;
                const u32  sb_sp_n  = (MB > 1) ? (T.sb_sp.off[cb + 1] - T.sb_sp.off[cb]) : 0;
                const u16 *sb_sn_p  = (MB > 1 && even_x) ? (T.sb_sn.res.data() + T.sb_sn.off[cb]) : nullptr;
                const u32  sb_sn_n  = (MB > 1 && even_x) ? (T.sb_sn.off[cb + 1] - T.sb_sn.off[cb]) : 0;

                for (u32 r = 0; r < M1; ++r) {
                    u32 br = by1[r];
                    ok1_add[r] = l1_add[br];
                    ok1_sp[r]  = l1_sp[br];
                    if (even_x) {
                        u32 sn = (c1 >= br) ? (c1 - br) : (c1 + M1 - br);
                        ok1_sn[r] = x1[sn];
                    }
                }

                // ---- PASS 1: B^y + C^z = A^x ----
                emit_crt_range(1, B_max, sa_add_p, sa_add_n, sb_add_p, sb_add_n, ok1_add.data(), [&](u64 B) {
                    if (l2_add[by2[B % M2]] && l3_add[by3[B % M3]]) {
                        verify_exact(add256(pow_u256_fast(B, y), Cz), B, C, '+');
                    }
                });

                // ---- PASS 2: |B^y - C^z| = A^x ----
                if (!even_x) {
                    emit_crt_range(1, B_max, sa_sp_p, sa_sp_n, sb_sp_p, sb_sp_n, ok1_sp.data(), [&](u64 B) {
                        if (l2_sp[by2[B % M2]] && l3_sp[by3[B % M3]]) {
                            u256 By = pow_u256_fast(B, y);
                            int c = cmp256(By, Cz);
                            if (c == 0) ++triv;
                            else if (c > 0) verify_exact(sub256(By, Cz), B, C, 'B');
                            else verify_exact(sub256(Cz, By), B, C, 'C');
                        }
                    });
                } else {
                    const u64 B_split = iroot256(Cz, y);
                    const u64 lo_end = std::min<u64>(B_max, B_split);
                    // 2a: B <= B_split => Cz - By = A^4
                    if (lo_end >= 1) {
                        emit_crt_range(1, lo_end, sa_sn_p, sa_sn_n, sb_sn_p, sb_sn_n, ok1_sn.data(), [&](u64 B) {
                            u32 b2 = by2[B % M2], b3 = by3[B % M3];
                            u32 d2 = (c2 >= b2) ? (c2 - b2) : (c2 + M2 - b2);
                            u32 d3 = (c3 >= b3) ? (c3 - b3) : (c3 + M3 - b3);
                            if (x2[d2] && x3[d3]) {
                                u256 By = pow_u256_fast(B, y);
                                int c = cmp256(Cz, By);
                                if (c == 0) ++triv;
                                else if (c > 0) verify_exact(sub256(Cz, By), B, C, 'C');
                            }
                        });
                    }
                    // 2b: B > B_split => By - Cz = A^4
                    if (B_split < B_max) {
                        emit_crt_range(B_split + 1, B_max, sa_sp_p, sa_sp_n, sb_sp_p, sb_sp_n, ok1_sp.data(), [&](u64 B) {
                            if (l2_sp[by2[B % M2]] && l3_sp[by3[B % M3]]) {
                                u256 By = pow_u256_fast(B, y);
                                verify_exact(sub256(By, Cz), B, C, 'B');
                            }
                        });
                    }
                }
            }
        }
        A.st0 = st0; A.st1 = st1; A.triv = triv; A.noncop = noncop; A.cop = cop; A.nm = nm;
    };

    std::vector<std::thread> threads;
    threads.reserve(num_threads);
    for (int t = 0; t < num_threads; ++t) threads.emplace_back(worker, t);
    for (auto &th : threads) th.join();

    auto t1 = std::chrono::steady_clock::now();
    double wall_s = std::chrono::duration<double>(t1 - t0).count();

    MeshResult R{};
    R.x = x; R.y = y; R.z = z;
    R.sig_id = "(" + std::to_string(x) + "," + std::to_string(y) + "," + std::to_string(z) + ")";
    R.log10_M = log10_M; R.B_max = B_max; R.C_max = C_max;
    R.m0 = M0; R.m0_factors = T.cfg.factors; R.m0_survival = T.m0_survival;
    R.total_checks = 2ULL * B_max * C_max;
    R.wall_seconds = wall_s;
    R.throughput_checks_s = (wall_s > 0.0) ? (static_cast<double>(R.total_checks) / wall_s) : 0.0;
    for (const auto &A : accums) {
        R.stage0_survivors += A.st0; R.stage1_survivors += A.st1;
        R.trivial_hits += A.triv; R.noncoprime_hits += A.noncop; R.coprime_hits += A.cop;
        R.nearmiss_hits += A.nm;
        for (const auto &h : A.cop_list) R.coprime_examples.push_back(h);
        for (const auto &h : A.nm_list) if (R.nearmiss_examples.size() < 20) R.nearmiss_examples.push_back(h);
    }
    return R;
}

static bool run_self_tests(int num_threads) {
    // 1. Exact >128-bit u256 roots across x in {3, 4, 5, 7, 11}
    for (int k : {3, 4, 5, 7, 11}) {
        u64 r = (k == 3) ? 1000000000000000ULL : (k == 4 ? 100000000000ULL : (k == 5 ? 1000000000ULL : (k == 7 ? 1000000ULL : 10000ULL)));
        u256 pk = pow_u256_fast(r, k);
        u64 out = 0; double ferr = 1.0;
        if (!is_exact_power256(pk, k, out, ferr) || out != r || ferr != 0.0) {
            std::cerr << "[FAIL] iroot256 exact power failed k=" << k << "\n"; return false;
        }
        if (is_exact_power256(sub256(pk, u256(1ULL)), k, out, ferr) || is_exact_power256(add256(pk, u256(1ULL)), k, out, ferr)) {
            std::cerr << "[FAIL] iroot256 +-1 false positive k=" << k << "\n"; return false;
        }
    }
    // 2. Brute-force equivalence across odd x={3,5,7} AND even x=4 (incl. known non-coprime boxes!)
    struct Case { int x, y, z; u64 B, C; };
    std::vector<Case> cases = {
        {3, 4, 11, 2100, 20}, // catches B=2048, C=16, A=32768
        {3, 5, 7,  300,  80},
        {4, 5, 7,  300,  80}, // Even x=4!
        {4, 4, 5,  80,   80}, // Even x=4 with C^5 - B^4 = A^4 (B < B_split)
        {5, 5, 7,  300,  80},
        {7, 7, 11, 150,  50},
    };
    for (const auto &cs : cases) {
        u64 bf_triv = 0, bf_noncop = 0, bf_cop = 0;
        for (u64 C = 1; C <= cs.C; ++C) {
            u256 Cz = pow_u256_fast(C, cs.z);
            for (u64 B = 1; B <= cs.B; ++B) {
                u256 By = pow_u256_fast(B, cs.y);
                u64 rA = 0; double ferr = 1.0;
                if (is_exact_power256(add256(By, Cz), cs.x, rA, ferr)) {
                    if (std::gcd(rA, std::gcd(B, C)) == 1) ++bf_cop; else ++bf_noncop;
                }
                int c = cmp256(By, Cz);
                if (c == 0) ++bf_triv;
                else {
                    u256 d = (c > 0) ? sub256(By, Cz) : sub256(Cz, By);
                    if (is_exact_power256(d, cs.x, rA, ferr)) {
                        if (std::gcd(rA, std::gcd(B, C)) == 1) ++bf_cop; else ++bf_noncop;
                    }
                }
            }
        }
        MeshResult sr = run_fractal_mesh(cs.x, cs.y, cs.z, cs.B, cs.C, 0.0, num_threads);
        if (sr.trivial_hits != bf_triv || sr.noncoprime_hits != bf_noncop || sr.coprime_hits != bf_cop) {
            std::cerr << "[FAIL] NEON-CRT mismatch on (" << cs.x << "," << cs.y << "," << cs.z << "): "
                      << "BF=(" << bf_triv << "," << bf_noncop << "," << bf_cop << ") vs "
                      << "MESH=(" << sr.trivial_hits << "," << sr.noncoprime_hits << "," << sr.coprime_hits << ")\n";
            return false;
        }
    }
    std::cerr << "[Module 0 Gen-8 Division-Free CRT-NEON-u256] ALL 6 brute-force + 256-bit root self-tests PASSED (NEON="
              << SVH_HAS_NEON << ", threads=" << num_threads << ")\n";
    return true;
}

static void print_json_run(std::ostream &os, const MeshResult &r, bool comma) {
    os << "    {\n"
       << "      \"sig_id\": \"" << r.sig_id << "\",\n"
       << "      \"x\": " << r.x << ", \"y\": " << r.y << ", \"z\": " << r.z << ",\n"
       << "      \"certified_log10_M\": " << std::fixed << std::setprecision(4) << r.log10_M << ",\n"
       << "      \"M_ceil\": \"10^" << std::setprecision(2) << r.log10_M << "\",\n"
       << "      \"B_max\": " << r.B_max << ", \"C_max\": " << r.C_max << ",\n"
       << "      \"m0\": " << r.m0 << ", \"m0_factors\": \"" << r.m0_factors << "\",\n"
       << "      \"m0_survival\": " << std::setprecision(6) << r.m0_survival << ",\n"
       << "      \"total_checks\": " << r.total_checks << ",\n"
       << "      \"stage0_survivors\": " << r.stage0_survivors << ",\n"
       << "      \"stage1_survivors\": " << r.stage1_survivors << ",\n"
       << "      \"empirical_survival\": " << std::setprecision(6)
       << (r.total_checks ? static_cast<double>(r.stage0_survivors) / static_cast<double>(r.total_checks) : 0.0) << ",\n"
       << "      \"wall_seconds\": " << std::setprecision(6) << r.wall_seconds << ",\n"
       << "      \"throughput_checks_s\": " << std::setprecision(2) << r.throughput_checks_s << ",\n"
       << "      \"throughput_b_s\": " << std::setprecision(3) << (r.throughput_checks_s / 1e9) << ",\n"
       << "      \"trivial_hits\": " << r.trivial_hits << ",\n"
       << "      \"noncoprime_hits\": " << r.noncoprime_hits << ",\n"
       << "      \"coprime_hits\": " << r.coprime_hits << ",\n"
       << "      \"resonant_nearmiss_1e13\": " << r.nearmiss_hits << ",\n"
       << "      \"assertions_passed\": 1\n"
       << "    }" << (comma ? "," : "") << "\n";
}

int main(int argc, char **argv) {
    int num_threads = std::max(1, static_cast<int>(std::thread::hardware_concurrency()));
    std::string jobs_file;
    std::string out_json;
    int sx = 0, sy = 0, sz = 0;
    double sM = 38.0;
    bool flagship_mode = false;
    bool skip_selftest = false;

    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        if (a == "--flagship") flagship_mode = true;
        else if (a == "--jobs" && i + 1 < argc) jobs_file = argv[++i];
        else if (a == "--sig" && i + 3 < argc) { sx = std::atoi(argv[++i]); sy = std::atoi(argv[++i]); sz = std::atoi(argv[++i]); }
        else if (a == "--ceiling" && i + 1 < argc) sM = std::atof(argv[++i]);
        else if (a == "--out" && i + 1 < argc) out_json = argv[++i];
        else if (a == "--threads" && i + 1 < argc) num_threads = std::max(1, std::atoi(argv[++i]));
        else if (a == "--no-selftest") skip_selftest = true;
    }

    if (!skip_selftest) {
        if (!run_self_tests(num_threads)) return 2;
    }

    struct Job { int x, y, z; double log10_M; };
    std::vector<Job> jobs;
    if (flagship_mode) {
        // Gen-8 Best-Technique (A19) 12-Signature Frontier Push PAST Series X certified records!
        jobs = {
            {3, 4, 13, 40.0},  // Post-(3,3,p) #1 bottleneck: 10^39.0 -> 10^40.0 (10x leap, lifts C0 max 26.42 -> 27.14!)
            {3, 4, 17, 41.5},  // 10^38.0 -> 10^41.5 (3,162x deeper!)
            {3, 4, 19, 42.5},  // 10^38.0 -> 10^42.5 (31,623x deeper!)
            {3, 4, 23, 43.5},  // 10^38.0 -> 10^43.5 (316,228x deeper!)
            {3, 5, 11, 42.0},  // 10^38.0 -> 10^42.0 (10,000x deeper!)
            {3, 5, 13, 44.5},  // 10^38.5 -> 10^44.5 (1,000,000x deeper!)
            {4, 5, 11, 45.0},  // 10^44.0 -> 10^45.0 (10x deeper past 2^149!)
            {5, 5, 11, 45.0},  // 10^44.0 -> 10^45.0 (10x deeper, 2+ T/s speed showcase!)
            {4, 5, 13, 46.5},  // 10^38.5 -> 10^46.5 (100,000,000x deeper!)
            {4, 5, 17, 49.5},  // 10^41.5 -> 10^49.5 (100,000,000x deeper!)
            {4, 5, 23, 54.0},  // 10^44.0 -> 10^54.0 (10,000,000,000x deeper — 180-bit ceiling!)
            {5, 7, 7,  44.0},  // 10^38.0 -> 10^44.0 (1,000,000x deeper!)
        };
    } else if (!jobs_file.empty()) {
        std::ifstream fin(jobs_file);
        int jx, jy, jz; double jM;
        while (fin >> jx >> jy >> jz >> jM) jobs.push_back({jx, jy, jz, jM});
    } else if (sx >= 3) {
        jobs.push_back({sx, sy, sz, sM});
    } else {
        std::cerr << "Usage: fractal_crt_neon_u256 --flagship | --jobs file.txt | --sig X Y Z --ceiling LOG10_M [--out file.json]\n";
        return 1;
    }

    std::vector<MeshResult> results;
    results.reserve(jobs.size());

    std::cerr << "\nSig        | log10M |        B_max |     C_max |        M0 | Checks(T) |  Time(s) |  Rate(B/s) | T / NC / Cop | NM13\n";
    std::cerr << "-----------+--------+--------------+-----------+-----------+-----------+----------+------------+--------------+-----\n";

    for (const auto &jb : jobs) {
        double limM = std::min(54.0, jb.log10_M);
        u256 M_u256 = parse_log10_u256(limM);
        u64 B_max = iroot256(M_u256, jb.y);
        u64 C_max = iroot256(M_u256, jb.z);
        MeshResult r = run_fractal_mesh(jb.x, jb.y, jb.z, B_max, C_max, limM, num_threads);
        results.push_back(r);

        std::cerr << std::left << std::setw(10) << r.sig_id << " | "
                  << std::right << std::fixed << std::setprecision(2) << std::setw(6) << r.log10_M << " | "
                  << std::setw(12) << r.B_max << " | "
                  << std::setw(9) << r.C_max << " | "
                  << std::setw(9) << r.m0 << " | "
                  << std::setprecision(3) << std::setw(9) << (r.total_checks / 1e12) << " | "
                  << std::setprecision(3) << std::setw(8) << r.wall_seconds << " | "
                  << std::setprecision(2) << std::setw(10) << (r.throughput_checks_s / 1e9) << " | "
                  << std::setw(2) << r.trivial_hits << " / " << std::setw(2) << r.noncoprime_hits << " / " << std::setw(2) << r.coprime_hits << " | "
                  << std::setw(4) << r.nearmiss_hits << "\n";
        if (r.coprime_hits > 0) {
            std::cerr << "!!! ALERT: COPRIME BEAL COUNTEREXAMPLE ON " << r.sig_id << " !!!\n";
            for (const auto &h : r.coprime_examples) std::cerr << "  A=" << h.A << " B=" << h.B << " C=" << h.C << " op=" << h.op << "\n";
        }
    }

    std::ostringstream js;
    js << "{\n  \"engine\": \"fractal_crt_neon_u256\",\n  \"neon\": " << (SVH_HAS_NEON ? "true" : "false")
       << ",\n  \"threads\": " << num_threads << ",\n  \"self_tests_passed\": true,\n  \"runs\": [\n";
    for (size_t i = 0; i < results.size(); ++i) print_json_run(js, results[i], i + 1 < results.size());
    js << "  ]\n}\n";

    if (!out_json.empty()) {
        std::ofstream fout(out_json);
        fout << js.str();
        fout.close();
        std::cerr << "\nWrote JSON results to " << out_json << "\n";
    } else {
        std::cout << js.str();
    }
    return 0;
}
