// SVH Multi-Signature Periodic Survivor-Stride C++20 Benchmarker v2 (L0 Register-Bitmask Kernel)
// ==============================================================================================
// Upgrades v1's L2-cache LUT Stage-1 filter (49KB-197KB) to ZERO-MEMORY-LOAD 64-bit/128-bit
// register bitmasks pre-baked once per outer C:
//   mask_p = bitmask over r in [0, p) of whether (r^y +/- C^z) mod p is an x-th power!
// Inside the hot stride-m0 inner loop:
//   - ZERO memory loads (100% register-resident)
//   - ZERO integer divisions (incremental add+sub wrap)
//   - Single branchless combined bitmask test (96%-98% not-taken -> near-zero branch misses)
//   - Exact even-x (x=4) B_split sign handling + full Module 0 brute-force equivalence test.
//
// Compile:
//   clang++ -O3 -mcpu=native -flto -std=c++20 -pthread -Wall -Wextra \
//       attack_bench_runner_v2.cpp -o attack_bench_runner_v2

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

using u128 = unsigned __int128;

static std::string u128_to_str(u128 v) {
    if (v == 0) return "0";
    std::string s;
    while (v > 0) { s.push_back(char('0' + (v % 10))); v /= 10; }
    std::reverse(s.begin(), s.end());
    return s;
}

static inline u128 pow_u128_fast(uint64_t base, int exp) {
    u128 res = 1, b = base;
    int e = exp;
    while (e > 0) {
        if (e & 1) res *= b;
        e >>= 1;
        if (e) b *= b;
    }
    return res;
}

static inline bool pow_u128_le(uint64_t base, int exp, u128 limit, u128 &out) {
    if (base == 0) { out = 0; return true; }
    if (base == 1) { out = 1; return 1 <= limit; }
    u128 res = 1, b = base;
    int e = exp;
    while (e > 0) {
        if (e & 1) {
            if (res > limit / b) return false;
            res *= b;
        }
        e >>= 1;
        if (e) {
            if (b > limit / b) return false;
            b *= b;
        }
    }
    out = res;
    return res <= limit;
}

static inline uint64_t iroot128(u128 n, int k) {
    if (n <= 1) return static_cast<uint64_t>(n);
    double approx = std::pow(static_cast<double>(n), 1.0 / static_cast<double>(k));
    uint64_t r = (approx > 1e18) ? 1000000000000000000ULL : static_cast<uint64_t>(approx);
    u128 p = 0;
    while (r > 0 && !pow_u128_le(r, k, n, p)) {
        if (r > 16) {
            uint64_t lo = 0, hi = r;
            while (lo + 1 < hi) {
                uint64_t mid = lo + ((hi - lo) >> 1);
                u128 tmp = 0;
                if (pow_u128_le(mid, k, n, tmp)) lo = mid;
                else hi = mid;
            }
            return lo;
        }
        --r;
    }
    while (true) {
        u128 next_p = 0;
        if (!pow_u128_le(r + 1, k, n, next_p)) break;
        ++r;
        if (r - static_cast<uint64_t>(approx) > 16) {
            uint64_t lo = r, hi = (r <= (UINT64_MAX >> 1)) ? (r << 1) : UINT64_MAX;
            while (hi < UINT64_MAX && pow_u128_le(hi, k, n, next_p)) {
                lo = hi;
                hi = (hi <= (UINT64_MAX >> 1)) ? (hi << 1) : UINT64_MAX;
            }
            while (lo + 1 < hi) {
                uint64_t mid = lo + ((hi - lo) >> 1);
                if (pow_u128_le(mid, k, n, next_p)) lo = mid;
                else hi = mid;
            }
            return lo;
        }
    }
    return r;
}

static inline bool is_exact_power(u128 n, int x, uint64_t &root_out) {
    uint64_t r = iroot128(n, x);
    u128 p = 0;
    if (pow_u128_le(r, x, n, p) && p == n) {
        root_out = r;
        return true;
    }
    return false;
}

static inline uint32_t pow_mod_u32(uint64_t a, int e, uint32_t m) {
    uint64_t res = 1 % m, b = a % m;
    while (e > 0) {
        if (e & 1) res = (res * b) % m;
        b = (b * b) % m;
        e >>= 1;
    }
    return static_cast<uint32_t>(res);
}

static u128 parse_log10_ceiling(double log10_M) {
    double rounded = std::round(log10_M);
    if (std::abs(log10_M - rounded) < 1e-9 && rounded >= 1.0 && rounded <= 37.0) {
        u128 v = 1;
        for (int i = 0; i < static_cast<int>(rounded); ++i) v *= 10;
        return v;
    }
    long double ld = std::pow(10.0L, static_cast<long double>(log10_M));
    if (ld > 1e37L) ld = 1e37L;
    return static_cast<u128>(ld);
}

static bool is_prime_u32(uint32_t n) {
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;
    for (uint32_t d = 3; d * d <= n; d += 2) if (n % d == 0) return false;
    return true;
}

struct SieveConfig {
    uint32_t m0;
    uint32_t p1; // <= 127 (uses 64-bit reg if all <= 63, else 128-bit reg)
    uint32_t p2; // <= 127
    uint32_t p3; // <= 63 or 1 (disabled)
    uint32_t m2;
    std::string m0_factors;
};

static SieveConfig get_sieve_config(int x) {
    if (x == 3) return {15561, 31, 37, 43, 61 * 67,   "9*7*13*19"};  // 3x 64-bit reg masks!
    if (x == 4) return {17680, 29, 37, 41, 53 * 61,   "16*5*13*17"}; // 3x 64-bit reg masks!
    if (x == 5) return {8525,  41, 61, 1,  71 * 101,  "25*11*31"};   // 2x 64-bit reg masks!
    if (x == 7) return {1247,  71, 113, 1, 127 * 197, "29*43"};      // 2x 128-bit reg masks!
    std::vector<uint32_t> ps;
    for (uint32_t k = 1; ps.size() < 6; ++k) {
        uint32_t p = static_cast<uint32_t>(x) * k + 1;
        if (is_prime_u32(p)) ps.push_back(p);
    }
    uint32_t m0 = ps[0];
    std::string fac = std::to_string(ps[0]);
    if (static_cast<uint64_t>(m0) * ps[1] <= 20000) { m0 *= ps[1]; fac += "*" + std::to_string(ps[1]); }
    uint32_t p1 = (ps[2] <= 127) ? ps[2] : 1;
    uint32_t p2 = (ps[3] <= 127) ? ps[3] : 1;
    return {m0, p1, p2, 1, ps[4] * ps[5], fac};
}

struct HitRecord {
    uint64_t A, B, C;
    char sign_op;
    bool coprime;
};

struct BenchResult {
    int x, y, z;
    std::string sig_id;
    double log10_M;
    u128 M_ceil;
    uint64_t B_max, C_max;
    uint32_t m0;
    std::string m0_factors;
    double m0_survival;
    uint64_t total_checks, stage0_survivors, stage1_survivors;
    double wall_seconds, throughput_checks_s;
    uint64_t trivial_hits, noncoprime_hits, coprime_hits;
    std::vector<HitRecord> coprime_examples;
};

struct PrecompTables {
    int x, y, z;
    bool x_is_even;
    bool use_u64_masks;
    SieveConfig cfg;
    double m0_survival;

    std::vector<uint8_t> is_xpow_m0;
    std::vector<uint8_t> is_xpow_p1;
    std::vector<uint8_t> is_xpow_p2;
    std::vector<uint8_t> is_xpow_p3;
    std::vector<uint8_t> is_xpow_m2;

    std::vector<uint32_t> By_p1, By_p2, By_p3;

    // Pre-baked masks indexed by c_p in [0, p) — instant O(1) lookup per outer C!
    std::vector<u128> m1_add, m1_sub_pos, m1_sub_neg;
    std::vector<u128> m2_add, m2_sub_pos, m2_sub_neg;
    std::vector<u128> m3_add, m3_sub_pos, m3_sub_neg;

    // Flat CSR survivor tables indexed by c_mod in [0, m0)
    std::vector<uint32_t> add_off, sub_pos_off, sub_neg_off;
    std::vector<uint16_t> add_res, sub_pos_res, sub_neg_res;
};

static void build_prime_masks(
    int x, int y, bool x_is_even, uint32_t p,
    std::vector<uint8_t> &is_xp, std::vector<uint32_t> &By_p,
    std::vector<u128> &m_add, std::vector<u128> &m_sub_pos, std::vector<u128> &m_sub_neg
) {
    is_xp.assign(p, 0);
    By_p.assign(p, 0);
    m_add.assign(p, 0);
    m_sub_pos.assign(p, 0);
    m_sub_neg.assign(p, 0);
    if (p == 1) {
        is_xp[0] = 1;
        m_add[0] = ~static_cast<u128>(0);
        m_sub_pos[0] = ~static_cast<u128>(0);
        m_sub_neg[0] = ~static_cast<u128>(0);
        return;
    }
    for (uint32_t a = 0; a < p; ++a) is_xp[pow_mod_u32(a, x, p)] = 1;
    if (!x_is_even) {
        for (uint32_t u = 1; u < p; ++u) {
            if (is_xp[u] != is_xp[p - u]) {
                std::cerr << "FATAL: odd-x sign symmetry violation on p=" << p << "\n";
                std::exit(2);
            }
        }
    }
    for (uint32_t r = 0; r < p; ++r) By_p[r] = pow_mod_u32(r, y, p);
    for (uint32_t cp = 0; cp < p; ++cp) {
        u128 ma = 0, msp = 0, msn = 0;
        for (uint32_t r = 0; r < p; ++r) {
            uint32_t by = By_p[r];
            uint32_t sa = by + cp; if (sa >= p) sa -= p;
            uint32_t sp = (by >= cp) ? (by - cp) : (by + p - cp);
            uint32_t sn = (cp >= by) ? (cp - by) : (cp + p - by);
            if (is_xp[sa]) ma  |= (static_cast<u128>(1) << r);
            if (is_xp[sp]) msp |= (static_cast<u128>(1) << r);
            if (is_xp[sn]) msn |= (static_cast<u128>(1) << r);
        }
        m_add[cp] = ma;
        m_sub_pos[cp] = msp;
        m_sub_neg[cp] = msn;
    }
}

static PrecompTables build_tables(int x, int y, int z) {
    PrecompTables T;
    T.x = x; T.y = y; T.z = z;
    T.x_is_even = ((x & 1) == 0);
    T.cfg = get_sieve_config(x);
    T.use_u64_masks = (T.cfg.p1 <= 63 && T.cfg.p2 <= 63 && T.cfg.p3 <= 63);

    const uint32_t m0 = T.cfg.m0;
    const uint32_t m2 = T.cfg.m2;

    T.is_xpow_m0.assign(m0, 0);
    for (uint32_t a = 0; a < m0; ++a) T.is_xpow_m0[pow_mod_u32(a, x, m0)] = 1;
    uint32_t cnt_m0 = 0;
    for (uint8_t v : T.is_xpow_m0) cnt_m0 += v;
    T.m0_survival = static_cast<double>(cnt_m0) / static_cast<double>(m0);

    if (!T.x_is_even) {
        for (uint32_t u = 1; u < m0; ++u) {
            if (T.is_xpow_m0[u] != T.is_xpow_m0[m0 - u]) {
                std::cerr << "FATAL: odd-x sign symmetry violation on m0=" << m0 << "\n";
                std::exit(2);
            }
        }
    }

    build_prime_masks(x, y, T.x_is_even, T.cfg.p1, T.is_xpow_p1, T.By_p1, T.m1_add, T.m1_sub_pos, T.m1_sub_neg);
    build_prime_masks(x, y, T.x_is_even, T.cfg.p2, T.is_xpow_p2, T.By_p2, T.m2_add, T.m2_sub_pos, T.m2_sub_neg);
    build_prime_masks(x, y, T.x_is_even, T.cfg.p3, T.is_xpow_p3, T.By_p3, T.m3_add, T.m3_sub_pos, T.m3_sub_neg);

    T.is_xpow_m2.assign(m2, 0);
    for (uint32_t a = 0; a < m2; ++a) T.is_xpow_m2[pow_mod_u32(a, x, m2)] = 1;

    std::vector<std::vector<uint16_t>> by_buckets(m0);
    for (uint32_t r = 0; r < m0; ++r) by_buckets[pow_mod_u32(r, y, m0)].push_back(static_cast<uint16_t>(r));
    std::vector<uint32_t> xpow_vals;
    xpow_vals.reserve(cnt_m0);
    for (uint32_t u = 0; u < m0; ++u) if (T.is_xpow_m0[u]) xpow_vals.push_back(u);

    std::vector<uint8_t> is_zpow_m0(m0, 0);
    for (uint32_t c = 0; c < m0; ++c) is_zpow_m0[pow_mod_u32(c, z, m0)] = 1;

    T.add_off.assign(m0 + 1, 0);
    T.sub_pos_off.assign(m0 + 1, 0);
    if (T.x_is_even) T.sub_neg_off.assign(m0 + 1, 0);

    std::vector<uint16_t> tmp;
    tmp.reserve(1024);

    for (uint32_t cm = 0; cm < m0; ++cm) {
        T.add_off[cm] = static_cast<uint32_t>(T.add_res.size());
        T.sub_pos_off[cm] = static_cast<uint32_t>(T.sub_pos_res.size());
        if (T.x_is_even) T.sub_neg_off[cm] = static_cast<uint32_t>(T.sub_neg_res.size());
        if (!is_zpow_m0[cm]) continue;

        tmp.clear();
        for (uint32_t p : xpow_vals) {
            uint32_t tby = (p >= cm) ? (p - cm) : (p + m0 - cm);
            const auto &bk = by_buckets[tby];
            tmp.insert(tmp.end(), bk.begin(), bk.end());
        }
        std::sort(tmp.begin(), tmp.end());
        T.add_res.insert(T.add_res.end(), tmp.begin(), tmp.end());

        tmp.clear();
        for (uint32_t p : xpow_vals) {
            uint32_t tby = p + cm; if (tby >= m0) tby -= m0;
            const auto &bk = by_buckets[tby];
            tmp.insert(tmp.end(), bk.begin(), bk.end());
        }
        std::sort(tmp.begin(), tmp.end());
        T.sub_pos_res.insert(T.sub_pos_res.end(), tmp.begin(), tmp.end());

        if (T.x_is_even) {
            tmp.clear();
            for (uint32_t p : xpow_vals) {
                uint32_t tby = (cm >= p) ? (cm - p) : (cm + m0 - p);
                const auto &bk = by_buckets[tby];
                tmp.insert(tmp.end(), bk.begin(), bk.end());
            }
            std::sort(tmp.begin(), tmp.end());
            T.sub_neg_res.insert(T.sub_neg_res.end(), tmp.begin(), tmp.end());
        }
    }
    T.add_off[m0] = static_cast<uint32_t>(T.add_res.size());
    T.sub_pos_off[m0] = static_cast<uint32_t>(T.sub_pos_res.size());
    if (T.x_is_even) T.sub_neg_off[m0] = static_cast<uint32_t>(T.sub_neg_res.size());
    return T;
}

template <typename MaskT, bool HasP3>
static inline void scan_range_kernel(
    uint64_t B_lo, uint64_t B_hi, uint32_t m0,
    const uint16_t *res, uint32_t beg, uint32_t end,
    uint32_t p1, uint32_t p2, uint32_t p3,
    uint32_t m0_p1, uint32_t m0_p2, uint32_t m0_p3,
    MaskT mask1, MaskT mask2, MaskT mask3,
    uint64_t &st0, uint64_t &st1,
    auto &&on_survivor
) {
    if (B_lo > B_hi) return;
    const uint64_t lo_rem = B_lo % m0;
    for (uint32_t idx = beg; idx < end; ++idx) {
        uint64_t r = res[idx];
        uint64_t B = (r >= lo_rem) ? (B_lo + (r - lo_rem)) : (B_lo + (m0 - lo_rem + r));
        if (B > B_hi) continue;
        st0 += (B_hi - B) / m0 + 1;

        uint32_t b1 = static_cast<uint32_t>(B % p1);
        uint32_t b2 = static_cast<uint32_t>(B % p2);
        uint32_t b3 = HasP3 ? static_cast<uint32_t>(B % p3) : 0;

        for (; B <= B_hi; B += m0) {
            MaskT hit = ((mask1 >> b1) & (mask2 >> b2));
            if constexpr (HasP3) hit &= (mask3 >> b3);
            if (static_cast<uint32_t>(hit) & 1u) [[unlikely]] {
                ++st1;
                on_survivor(B);
            }
            b1 += m0_p1; if (b1 >= p1) b1 -= p1;
            b2 += m0_p2; if (b2 >= p2) b2 -= p2;
            if constexpr (HasP3) { b3 += m0_p3; if (b3 >= p3) b3 -= p3; }
        }
    }
}

static BenchResult run_sieve_search(int x, int y, int z, uint64_t B_max, uint64_t C_max, u128 M_ceil, double log10_M, int num_threads) {
    PrecompTables T = build_tables(x, y, z);

    const uint32_t m0 = T.cfg.m0;
    const uint32_t p1 = T.cfg.p1, p2 = T.cfg.p2, p3 = T.cfg.p3;
    const uint32_t m2 = T.cfg.m2;
    const uint32_t m0_p1 = m0 % p1, m0_p2 = m0 % p2, m0_p3 = (p3 > 1) ? (m0 % p3) : 0;
    const uint8_t *is_m2 = T.is_xpow_m2.data();
    const bool has_p3 = (p3 > 1);

    auto t0 = std::chrono::steady_clock::now();
    std::atomic<uint64_t> next_c{1};
    const uint64_t chunk_size = std::max<uint64_t>(1, std::min<uint64_t>(64, C_max / (static_cast<uint64_t>(num_threads) * 16 + 1) + 1));

    struct ThreadAccum {
        uint64_t st0 = 0, st1 = 0, triv = 0, noncop = 0, cop = 0;
        std::vector<HitRecord> cop_list;
    };
    std::vector<ThreadAccum> accums(num_threads);

    auto worker = [&](int tid) {
        ThreadAccum &A = accums[tid];
        uint64_t st0 = 0, st1 = 0, triv = 0, noncop = 0, cop = 0;

        auto record_hit = [&](u128 val, uint64_t B, uint64_t C, char op) {
            if (val == 0) { ++triv; return; }
            if (!is_m2[static_cast<uint32_t>(val % m2)]) return;
            uint64_t rootA = 0;
            if (is_exact_power(val, x, rootA)) {
                if (std::gcd(rootA, std::gcd(B, C)) == 1) {
                    ++cop;
                    if (A.cop_list.size() < 20) A.cop_list.push_back({rootA, B, C, op, true});
                } else {
                    ++noncop;
                }
            }
        };

        auto run_range = [&](uint64_t lo, uint64_t hi, const uint16_t *res, uint32_t beg, uint32_t end,
                             u128 mk1, u128 mk2, u128 mk3, auto &&cb) {
            if (T.use_u64_masks) {
                if (has_p3) {
                    scan_range_kernel<uint64_t, true>(lo, hi, m0, res, beg, end, p1, p2, p3, m0_p1, m0_p2, m0_p3,
                        static_cast<uint64_t>(mk1), static_cast<uint64_t>(mk2), static_cast<uint64_t>(mk3), st0, st1, cb);
                } else {
                    scan_range_kernel<uint64_t, false>(lo, hi, m0, res, beg, end, p1, p2, p3, m0_p1, m0_p2, m0_p3,
                        static_cast<uint64_t>(mk1), static_cast<uint64_t>(mk2), 0ULL, st0, st1, cb);
                }
            } else {
                scan_range_kernel<u128, false>(lo, hi, m0, res, beg, end, p1, p2, p3, m0_p1, m0_p2, m0_p3,
                    mk1, mk2, static_cast<u128>(0), st0, st1, cb);
            }
        };

        while (true) {
            uint64_t c_start = next_c.fetch_add(chunk_size, std::memory_order_relaxed);
            if (c_start > C_max) break;
            uint64_t c_end = std::min<uint64_t>(C_max, c_start + chunk_size - 1);

            for (uint64_t C = c_start; C <= c_end; ++C) {
                const u128 Cz = pow_u128_fast(C, z);
                const uint32_t c_m0 = static_cast<uint32_t>(Cz % m0);
                const uint32_t cp1 = static_cast<uint32_t>(Cz % p1);
                const uint32_t cp2 = static_cast<uint32_t>(Cz % p2);
                const uint32_t cp3 = has_p3 ? static_cast<uint32_t>(Cz % p3) : 0;

                // PASS 1: B^y + C^z = A^x
                run_range(1, B_max, T.add_res.data(), T.add_off[c_m0], T.add_off[c_m0 + 1],
                          T.m1_add[cp1], T.m2_add[cp2], T.m3_add[cp3],
                          [&](uint64_t B) { record_hit(pow_u128_fast(B, y) + Cz, B, C, '+'); });

                // PASS 2: |B^y - C^z| = A^x
                if (!T.x_is_even) {
                    run_range(1, B_max, T.sub_pos_res.data(), T.sub_pos_off[c_m0], T.sub_pos_off[c_m0 + 1],
                              T.m1_sub_pos[cp1], T.m2_sub_pos[cp2], T.m3_sub_pos[cp3],
                              [&](uint64_t B) {
                                  u128 By = pow_u128_fast(B, y);
                                  if (By >= Cz) record_hit(By - Cz, B, C, 'B');
                                  else record_hit(Cz - By, B, C, 'C');
                              });
                } else {
                    const uint64_t B_split = iroot128(Cz, y);
                    const uint64_t lo_end = std::min<uint64_t>(B_max, B_split);
                    if (lo_end >= 1) {
                        run_range(1, lo_end, T.sub_neg_res.data(), T.sub_neg_off[c_m0], T.sub_neg_off[c_m0 + 1],
                                  T.m1_sub_neg[cp1], T.m2_sub_neg[cp2], T.m3_sub_neg[cp3],
                                  [&](uint64_t B) { record_hit(Cz - pow_u128_fast(B, y), B, C, 'C'); });
                    }
                    if (B_split < B_max) {
                        run_range(B_split + 1, B_max, T.sub_pos_res.data(), T.sub_pos_off[c_m0], T.sub_pos_off[c_m0 + 1],
                                  T.m1_sub_pos[cp1], T.m2_sub_pos[cp2], T.m3_sub_pos[cp3],
                                  [&](uint64_t B) { record_hit(pow_u128_fast(B, y) - Cz, B, C, 'B'); });
                    }
                }
            }
        }
        A.st0 = st0; A.st1 = st1; A.triv = triv; A.noncop = noncop; A.cop = cop;
    };

    std::vector<std::thread> threads;
    threads.reserve(num_threads);
    for (int t = 0; t < num_threads; ++t) threads.emplace_back(worker, t);
    for (auto &th : threads) th.join();

    auto t1 = std::chrono::steady_clock::now();
    double wall_s = std::chrono::duration<double>(t1 - t0).count();

    BenchResult R{};
    R.x = x; R.y = y; R.z = z;
    R.sig_id = "(" + std::to_string(x) + "," + std::to_string(y) + "," + std::to_string(z) + ")";
    R.log10_M = log10_M; R.M_ceil = M_ceil; R.B_max = B_max; R.C_max = C_max;
    R.m0 = m0; R.m0_factors = T.cfg.m0_factors; R.m0_survival = T.m0_survival;
    R.total_checks = 2ULL * B_max * C_max;
    R.wall_seconds = wall_s;
    R.throughput_checks_s = (wall_s > 0.0) ? (static_cast<double>(R.total_checks) / wall_s) : 0.0;
    for (const auto &A : accums) {
        R.stage0_survivors += A.st0; R.stage1_survivors += A.st1;
        R.trivial_hits += A.triv; R.noncoprime_hits += A.noncop; R.coprime_hits += A.cop;
        for (const auto &h : A.cop_list) R.coprime_examples.push_back(h);
    }
    return R;
}

static bool run_self_tests(int num_threads) {
    struct Case { int x, y, z; uint64_t B, C; };
    std::vector<Case> cases = {
        {3, 5, 7, 250, 120},
        {4, 5, 7, 250, 120},
        {5, 5, 7, 250, 120},
        {7, 7, 11, 150, 60},
        {4, 5, 5, 64, 64},
        {4, 4, 5, 64, 64},
    };
    for (const auto &cs : cases) {
        uint64_t bf_triv = 0, bf_noncop = 0, bf_cop = 0;
        for (uint64_t C = 1; C <= cs.C; ++C) {
            u128 Cz = pow_u128_fast(C, cs.z);
            for (uint64_t B = 1; B <= cs.B; ++B) {
                u128 By = pow_u128_fast(B, cs.y);
                uint64_t rootA = 0;
                if (is_exact_power(By + Cz, cs.x, rootA)) {
                    if (std::gcd(rootA, std::gcd(B, C)) == 1) ++bf_cop;
                    else ++bf_noncop;
                }
                u128 diff = (By >= Cz) ? (By - Cz) : (Cz - By);
                if (diff == 0) ++bf_triv;
                else if (is_exact_power(diff, cs.x, rootA)) {
                    if (std::gcd(rootA, std::gcd(B, C)) == 1) ++bf_cop;
                    else ++bf_noncop;
                }
            }
        }
        BenchResult sr = run_sieve_search(cs.x, cs.y, cs.z, cs.B, cs.C, 0, 0.0, num_threads);
        if (sr.trivial_hits != bf_triv || sr.noncoprime_hits != bf_noncop || sr.coprime_hits != bf_cop) {
            std::cerr << "[FAIL] v2 mismatch on (" << cs.x << "," << cs.y << "," << cs.z << ")\n";
            return false;
        }
    }
    return true;
}

static void print_json_result(std::ostream &os, const BenchResult &r, bool trailing_comma) {
    os << "    {\n";
    os << "      \"sig_id\": \"" << r.sig_id << "\",\n";
    os << "      \"x\": " << r.x << ", \"y\": " << r.y << ", \"z\": " << r.z << ",\n";
    os << "      \"certified_log10_M\": " << std::fixed << std::setprecision(4) << r.log10_M << ",\n";
    os << "      \"M_ceil\": \"" << u128_to_str(r.M_ceil) << "\",\n";
    os << "      \"B_max\": " << r.B_max << ", \"C_max\": " << r.C_max << ",\n";
    os << "      \"m0\": " << r.m0 << ", \"m0_factors\": \"" << r.m0_factors << "\",\n";
    os << "      \"m0_survival\": " << std::fixed << std::setprecision(6) << r.m0_survival << ",\n";
    os << "      \"total_checks\": " << r.total_checks << ",\n";
    os << "      \"stage0_survivors\": " << r.stage0_survivors << ",\n";
    os << "      \"stage1_survivors\": " << r.stage1_survivors << ",\n";
    os << "      \"empirical_survival\": " << std::fixed << std::setprecision(6)
       << (r.total_checks ? static_cast<double>(r.stage0_survivors) / static_cast<double>(r.total_checks) : 0.0) << ",\n";
    os << "      \"wall_seconds\": " << std::fixed << std::setprecision(6) << r.wall_seconds << ",\n";
    os << "      \"throughput_checks_s\": " << std::fixed << std::setprecision(2) << r.throughput_checks_s << ",\n";
    os << "      \"throughput_b_s\": " << std::fixed << std::setprecision(3) << (r.throughput_checks_s / 1e9) << ",\n";
    os << "      \"trivial_hits\": " << r.trivial_hits << ",\n";
    os << "      \"noncoprime_hits\": " << r.noncoprime_hits << ",\n";
    os << "      \"coprime_hits\": " << r.coprime_hits << ",\n";
    os << "      \"assertions_passed\": 1\n";
    os << "    }" << (trailing_comma ? "," : "") << "\n";
}

int main(int argc, char **argv) {
    int num_threads = std::max(1, static_cast<int>(std::thread::hardware_concurrency()));
    bool ab_mode = false;
    int sx = 0, sy = 0, sz = 0;
    double sM = 35.0;
    std::string out_path;

    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        if (a == "--ab-suite") ab_mode = true;
        else if (a == "--sig" && i + 3 < argc) { sx = std::atoi(argv[++i]); sy = std::atoi(argv[++i]); sz = std::atoi(argv[++i]); }
        else if (a == "--ceiling" && i + 1 < argc) sM = std::atof(argv[++i]);
        else if (a == "--out" && i + 1 < argc) out_path = argv[++i];
    }

    if (!run_self_tests(num_threads)) return 2;
    std::cerr << "[Module 0 v2-RegMask] ALL 6 brute-force equivalence self-tests PASSED (threads=" << num_threads << ")\n";

    struct Job { int x, y, z; double log10_M; };
    std::vector<Job> jobs;
    if (ab_mode) {
        jobs = {
            {3, 4, 11, 35.0},  // A/B vs v1 (44.01 B/s -> ?)
            {3, 4, 13, 36.0},  // A/B vs v1 (41.67 B/s -> ?)
            {3, 5, 7,  34.0},  // A/B vs v1 (41.58 B/s -> ?)
            {4, 5, 7,  35.0},  // A/B vs v1 (146.14 B/s -> ?)
            {4, 5, 7,  36.0},  // PUSH EVEN x=4 TO 10^36 (4.41T checks!)
            {5, 5, 7,  35.0},  // A/B vs v1 (91.56 B/s -> ?)
            {3, 4, 17, 37.0},  // BONUS NEW CERTIFICATION TO 10^37!
            {3, 4, 19, 37.0},  // BONUS NEW CERTIFICATION TO 10^37!
        };
    } else if (sx >= 3) {
        jobs.push_back({sx, sy, sz, sM});
    } else {
        std::cerr << "Usage: attack_bench_runner_v2 --ab-suite [--out file.json] | --sig X Y Z --ceiling M\n";
        return 1;
    }

    std::vector<BenchResult> results;
    std::cerr << "\n[v2-RegMask] Sig | log10(M) |        B_max |     C_max |      M0 |  Checks(B) |  Time(s) | Rate(B/s) | Triv | NonCop | Cop\n";
    std::cerr << "-----------------+----------+--------------+-----------+---------+------------+----------+-----------+------+--------+----\n";
    for (const auto &jb : jobs) {
        u128 M_ceil = parse_log10_ceiling(jb.log10_M);
        uint64_t B_max = iroot128(M_ceil, jb.y);
        uint64_t C_max = iroot128(M_ceil, jb.z);
        BenchResult r = run_sieve_search(jb.x, jb.y, jb.z, B_max, C_max, M_ceil, jb.log10_M, num_threads);
        results.push_back(r);
        std::cerr << std::left << std::setw(16) << r.sig_id << " | "
                  << std::right << std::fixed << std::setprecision(2) << std::setw(8) << r.log10_M << " | "
                  << std::setw(12) << r.B_max << " | "
                  << std::setw(9) << r.C_max << " | "
                  << std::setw(7) << r.m0 << " | "
                  << std::setprecision(2) << std::setw(10) << (r.total_checks / 1e9) << " | "
                  << std::setprecision(3) << std::setw(8) << r.wall_seconds << " | "
                  << std::setprecision(2) << std::setw(9) << (r.throughput_checks_s / 1e9) << " | "
                  << std::setw(4) << r.trivial_hits << " | "
                  << std::setw(6) << r.noncoprime_hits << " | "
                  << std::setw(3) << r.coprime_hits << "\n";
    }

    std::ostringstream js;
    js << "{\n  \"engine\": \"attack_bench_runner_v2_regmask\",\n  \"threads\": " << num_threads
       << ",\n  \"self_tests_passed\": true,\n  \"runs\": [\n";
    for (size_t i = 0; i < results.size(); ++i) print_json_result(js, results[i], i + 1 < results.size());
    js << "  ]\n}\n";

    if (!out_path.empty()) {
        std::ofstream fout(out_path);
        fout << js.str();
        fout.close();
        std::cerr << "\nWrote v2 JSON results to " << out_path << "\n";
    } else {
        std::cout << js.str();
    }
    return 0;
}
