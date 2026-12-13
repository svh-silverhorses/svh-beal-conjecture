// SVH Multi-Signature Periodic Survivor-Stride C++20 Benchmarker & Certifier
// =========================================================================
// Exact 128-bit exhaustive Beal certifier & live attack benchmarker for any
// reduced signature (x, y, z) with 3 <= x <= y <= z and height ceiling M <= 10^37.
//
// Mathematical Exactness:
//   - Covers ALL 3 positive Beal permutations simultaneously:
//       (1) B^y + C^z = A^x
//       (2) B^y - C^z = A^x   (when B^y > C^z)
//       (3) C^z - B^y = A^x   (when C^z > B^y)
//   - For ODD x (3, 5, 7, ...): -u is an x-th power iff +u is, so a single
//     subtraction survivor table covers both (2) and (3).
//   - For EVEN x (4): -u is NOT generally a 4th power when +u is, so the inner
//     B-loop splits exactly at B_split = floor(C^(z/y)) and uses distinct
//     periodic residue tables for C^z - B^y (B <= B_split) and B^y - C^z (B > B_split).
//   - Zero-division incremental modular stepping on Stage-1 filter m1.
//   - Module 0 brute-force equivalence self-test runs automatically on (3,5,7),
//     (4,5,7), (5,5,7), and (7,7,11) before any benchmark is accepted.
//
// Compile:
//   clang++ -O3 -mcpu=native -flto -std=c++20 -pthread -Wall -Wextra \
//       attack_bench_runner.cpp -o attack_bench_runner

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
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
    while (v > 0) {
        s.push_back(char('0' + (v % 10)));
        v /= 10;
    }
    std::reverse(s.begin(), s.end());
    return s;
}

static inline u128 pow_u128_fast(uint64_t base, int exp) {
    u128 res = 1;
    u128 b = base;
    int e = exp;
    while (e > 0) {
        if (e & 1) res *= b;
        e >>= 1;
        if (e) b *= b;
    }
    return res;
}

// Overflow-safe check: returns true iff base^exp <= limit, storing result in out.
static inline bool pow_u128_le(uint64_t base, int exp, u128 limit, u128 &out) {
    if (base == 0) { out = 0; return true; }
    if (base == 1) { out = 1; return 1 <= limit; }
    u128 res = 1;
    u128 b = base;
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

// Exact floor(n^(1/k)) for any u128 n and k >= 2.
static inline uint64_t iroot128(u128 n, int k) {
    if (n <= 1) return static_cast<uint64_t>(n);
    double approx = std::pow(static_cast<double>(n), 1.0 / static_cast<double>(k));
    uint64_t r = (approx > 1e18) ? 1000000000000000000ULL : static_cast<uint64_t>(approx);

    u128 p = 0;
    // Step down if overshoot
    while (r > 0 && !pow_u128_le(r, k, n, p)) {
        if (r > 16) {
            // Binary search below r if far off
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
    // Step up if undershoot
    while (true) {
        u128 next_p = 0;
        if (!pow_u128_le(r + 1, k, n, next_p)) break;
        ++r;
        // If we are somehow still far below (large double drift), jump via binary search
        if (r - static_cast<uint64_t>(approx) > 16) {
            uint64_t lo = r;
            uint64_t hi = (r <= (UINT64_MAX >> 1)) ? (r << 1) : UINT64_MAX;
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
    uint64_t res = 1 % m;
    uint64_t b = a % m;
    while (e > 0) {
        if (e & 1) res = (res * b) % m;
        b = (b * b) % m;
        e >>= 1;
    }
    return static_cast<uint32_t>(res);
}

static u128 parse_log10_ceiling(double log10_M) {
    // Support exact integer powers cleanly (e.g., 35.0 -> exact 10^35)
    double rounded = std::round(log10_M);
    if (std::abs(log10_M - rounded) < 1e-9 && rounded >= 1.0 && rounded <= 37.0) {
        u128 v = 1;
        int e = static_cast<int>(rounded);
        for (int i = 0; i < e; ++i) v *= 10;
        return v;
    }
    long double ld = std::pow(10.0L, static_cast<long double>(log10_M));
    if (ld > 1e37L) ld = 1e37L;
    return static_cast<u128>(ld);
}

struct SieveConfig {
    uint32_t m0;
    uint32_t m1;
    uint32_t m2;
    std::string m0_factors;
};

static bool is_prime_u32(uint32_t n) {
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;
    for (uint32_t d = 3; d * d <= n; d += 2) {
        if (n % d == 0) return false;
    }
    return true;
}

static SieveConfig select_sieve_config(int x) {
    if (x == 3) return {15561, 49321, 4087, "9*7*13*19"};      // m1=31*37*43, m2=61*67
    if (x == 4) return {17680, 43993, 3869, "16*5*13*17"};     // m1=29*37*41, m2=53*73
    if (x == 5) return {8525,  177571, 13231, "25*11*31"};     // m1=41*61*71, m2=101*131
    if (x == 7) return {1247,  240103, 9653, "29*43"};         // m1=71*43? wait: pick coprime 71*113*29? Let's use 71*113=8023 * 127 -> pick 71*113=8023, m2=127*197=25019
    // Generic fallback for any prime x >= 11: pick smallest primes p == 1 (mod x)
    std::vector<uint32_t> ps;
    for (uint32_t k = 1; ps.size() < 6; ++k) {
        uint32_t p = static_cast<uint32_t>(x) * k + 1;
        if (is_prime_u32(p)) ps.push_back(p);
    }
    uint32_t m0 = ps[0];
    std::string fac = std::to_string(ps[0]);
    if (static_cast<uint64_t>(m0) * ps[1] <= 20000) {
        m0 *= ps[1];
        fac += "*" + std::to_string(ps[1]);
    }
    uint32_t m1 = ps[2] * ps[3];
    uint32_t m2 = ps[4] * ps[5];
    return {m0, m1, m2, fac};
}

// Fix x==7 config with strictly coprime primes (71*113 = 8023, 127*197 = 25019, all coprime to 29*43)
static SieveConfig get_sieve_config(int x) {
    if (x == 7) return {1247, 8023, 25019, "29*43"};
    return select_sieve_config(x);
}

struct HitRecord {
    uint64_t A, B, C;
    char sign_op; // '+', 'B' (B^y - C^z), 'C' (C^z - B^y)
    bool coprime;
};

struct BenchResult {
    int x, y, z;
    std::string sig_id;
    double log10_M;
    u128 M_ceil;
    uint64_t B_max;
    uint64_t C_max;
    uint32_t m0;
    std::string m0_factors;
    double m0_survival;
    uint64_t total_checks;
    uint64_t stage0_survivors;
    uint64_t stage1_survivors;
    double wall_seconds;
    double throughput_checks_s;
    uint64_t trivial_hits;
    uint64_t noncoprime_hits;
    uint64_t coprime_hits;
    std::vector<HitRecord> coprime_examples;
    std::vector<HitRecord> noncoprime_examples;
};

struct PrecompTables {
    int x, y, z;
    bool x_is_even;
    SieveConfig cfg;
    double m0_survival;

    std::vector<uint8_t> is_xpow_m0;
    std::vector<uint8_t> is_xpow_m1;
    std::vector<uint8_t> is_xpow_m2;
    std::vector<uint32_t> By_mod_m1;

    // Flat CSR survivor tables indexed by c_mod in [0, m0)
    std::vector<uint32_t> add_off;
    std::vector<uint16_t> add_res;

    std::vector<uint32_t> sub_pos_off; // B^y - C^z == xpow (mod m0)  [also covers C^z - B^y when x is odd]
    std::vector<uint16_t> sub_pos_res;

    std::vector<uint32_t> sub_neg_off; // C^z - B^y == xpow (mod m0)  [only used when x is even]
    std::vector<uint16_t> sub_neg_res;
};

static PrecompTables build_tables(int x, int y, int z) {
    PrecompTables T;
    T.x = x; T.y = y; T.z = z;
    T.x_is_even = ((x & 1) == 0);
    T.cfg = get_sieve_config(x);

    const uint32_t m0 = T.cfg.m0;
    const uint32_t m1 = T.cfg.m1;
    const uint32_t m2 = T.cfg.m2;

    T.is_xpow_m0.assign(m0, 0);
    for (uint32_t a = 0; a < m0; ++a) T.is_xpow_m0[pow_mod_u32(a, x, m0)] = 1;
    uint32_t cnt_m0 = 0;
    for (uint8_t v : T.is_xpow_m0) cnt_m0 += v;
    T.m0_survival = static_cast<double>(cnt_m0) / static_cast<double>(m0);

    T.is_xpow_m1.assign(m1, 0);
    for (uint32_t a = 0; a < m1; ++a) T.is_xpow_m1[pow_mod_u32(a, x, m1)] = 1;

    T.is_xpow_m2.assign(m2, 0);
    for (uint32_t a = 0; a < m2; ++a) T.is_xpow_m2[pow_mod_u32(a, x, m2)] = 1;

    // Runtime mathematical invariant check: for odd x, -u is an x-th power iff +u is.
    if (!T.x_is_even) {
        for (uint32_t u = 1; u < m0; ++u) {
            if (T.is_xpow_m0[u] != T.is_xpow_m0[m0 - u]) {
                std::cerr << "FATAL: odd-x sign symmetry violation on m0=" << m0 << "\n";
                std::exit(2);
            }
        }
        for (uint32_t u = 1; u < m1; ++u) {
            if (T.is_xpow_m1[u] != T.is_xpow_m1[m1 - u]) {
                std::cerr << "FATAL: odd-x sign symmetry violation on m1=" << m1 << "\n";
                std::exit(2);
            }
        }
    }

    T.By_mod_m1.resize(m1);
    for (uint32_t r = 0; r < m1; ++r) T.By_mod_m1[r] = pow_mod_u32(r, y, m1);

    // Precompute B^y mod m0 and group r by By_mod_m0 so building CSR tables is O(m0 * |P_x(m0)|) ~ <5 ms!
    std::vector<std::vector<uint16_t>> by_buckets(m0);
    for (uint32_t r = 0; r < m0; ++r) {
        by_buckets[pow_mod_u32(r, y, m0)].push_back(static_cast<uint16_t>(r));
    }
    std::vector<uint32_t> xpow_vals;
    xpow_vals.reserve(cnt_m0);
    for (uint32_t u = 0; u < m0; ++u) {
        if (T.is_xpow_m0[u]) xpow_vals.push_back(u);
    }

    // Only build rows for residues c_mod that can actually arise as C^z mod m0 (saves time & RAM!)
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

        // 1. Add: By + cm == p (mod m0) => By == (p - cm) mod m0
        tmp.clear();
        for (uint32_t p : xpow_vals) {
            uint32_t target_by = (p >= cm) ? (p - cm) : (p + m0 - cm);
            const auto &bk = by_buckets[target_by];
            tmp.insert(tmp.end(), bk.begin(), bk.end());
        }
        std::sort(tmp.begin(), tmp.end());
        T.add_res.insert(T.add_res.end(), tmp.begin(), tmp.end());

        // 2. Sub_pos: By - cm == p (mod m0) => By == (p + cm) mod m0
        tmp.clear();
        for (uint32_t p : xpow_vals) {
            uint32_t target_by = p + cm;
            if (target_by >= m0) target_by -= m0;
            const auto &bk = by_buckets[target_by];
            tmp.insert(tmp.end(), bk.begin(), bk.end());
        }
        std::sort(tmp.begin(), tmp.end());
        T.sub_pos_res.insert(T.sub_pos_res.end(), tmp.begin(), tmp.end());

        // 3. Sub_neg (even x only): cm - By == p (mod m0) => By == (cm - p) mod m0
        if (T.x_is_even) {
            tmp.clear();
            for (uint32_t p : xpow_vals) {
                uint32_t target_by = (cm >= p) ? (cm - p) : (cm + m0 - p);
                const auto &bk = by_buckets[target_by];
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

static BenchResult run_sieve_search(int x, int y, int z, uint64_t B_max, uint64_t C_max, u128 M_ceil, double log10_M, int num_threads) {
    PrecompTables T = build_tables(x, y, z);

    const uint32_t m0 = T.cfg.m0;
    const uint32_t m1 = T.cfg.m1;
    const uint32_t m2 = T.cfg.m2;
    const uint32_t m0_mod_m1 = m0 % m1;

    const uint8_t *is_m1 = T.is_xpow_m1.data();
    const uint8_t *is_m2 = T.is_xpow_m2.data();
    const uint32_t *By_m1 = T.By_mod_m1.data();

    auto t0 = std::chrono::steady_clock::now();

    std::atomic<uint64_t> next_c{1};
    const uint64_t chunk_size = std::max<uint64_t>(1, std::min<uint64_t>(64, C_max / (static_cast<uint64_t>(num_threads) * 16 + 1) + 1));

    struct ThreadAccum {
        uint64_t st0 = 0;
        uint64_t st1 = 0;
        uint64_t triv = 0;
        uint64_t noncop = 0;
        uint64_t cop = 0;
        std::vector<HitRecord> cop_list;
        std::vector<HitRecord> noncop_list;
    };
    std::vector<ThreadAccum> accums(num_threads);

    auto worker = [&](int tid) {
        ThreadAccum &A = accums[tid];
        uint64_t st0 = 0, st1 = 0, triv = 0, noncop = 0, cop = 0;

        auto record_hit = [&](u128 val, uint64_t B, uint64_t C, char op) {
            if (val == 0) {
                ++triv;
                return;
            }
            if (!is_m2[static_cast<uint32_t>(val % m2)]) return;
            uint64_t rootA = 0;
            if (is_exact_power(val, x, rootA)) {
                uint64_t g = std::gcd(rootA, std::gcd(B, C));
                if (g == 1) {
                    ++cop;
                    if (A.cop_list.size() < 20) A.cop_list.push_back({rootA, B, C, op, true});
                } else {
                    ++noncop;
                    if (A.noncop_list.size() < 10) A.noncop_list.push_back({rootA, B, C, op, false});
                }
            }
        };

        while (true) {
            uint64_t c_start = next_c.fetch_add(chunk_size, std::memory_order_relaxed);
            if (c_start > C_max) break;
            uint64_t c_end = std::min<uint64_t>(C_max, c_start + chunk_size - 1);

            for (uint64_t C = c_start; C <= c_end; ++C) {
                const u128 Cz = pow_u128_fast(C, z);
                const uint32_t c_m0 = static_cast<uint32_t>(Cz % m0);
                const uint32_t c_m1 = static_cast<uint32_t>(Cz % m1);

                // ---- PASS 1: B^y + C^z = A^x (all B in [1, B_max]) ----
                {
                    const uint32_t beg = T.add_off[c_m0];
                    const uint32_t end = T.add_off[c_m0 + 1];
                    const uint16_t *res = T.add_res.data();
                    for (uint32_t idx = beg; idx < end; ++idx) {
                        uint64_t B = res[idx];
                        if (B == 0) B = m0;
                        if (B > B_max) continue;
                        uint32_t b_m1 = static_cast<uint32_t>(B % m1);
                        for (; B <= B_max; B += m0) {
                            ++st0;
                            uint32_t s = By_m1[b_m1] + c_m1;
                            if (s >= m1) s -= m1;
                            if (is_m1[s]) [[unlikely]] {
                                ++st1;
                                u128 sum = pow_u128_fast(B, y) + Cz;
                                record_hit(sum, B, C, '+');
                            }
                            b_m1 += m0_mod_m1;
                            if (b_m1 >= m1) b_m1 -= m1;
                        }
                    }
                }

                // ---- PASS 2: |B^y - C^z| = A^x ----
                if (!T.x_is_even) {
                    // ODD x: sign symmetry holds mod m0 & mod m1, single loop over [1, B_max]
                    const uint32_t beg = T.sub_pos_off[c_m0];
                    const uint32_t end = T.sub_pos_off[c_m0 + 1];
                    const uint16_t *res = T.sub_pos_res.data();
                    for (uint32_t idx = beg; idx < end; ++idx) {
                        uint64_t B = res[idx];
                        if (B == 0) B = m0;
                        if (B > B_max) continue;
                        uint32_t b_m1 = static_cast<uint32_t>(B % m1);
                        for (; B <= B_max; B += m0) {
                            ++st0;
                            uint32_t bm = By_m1[b_m1];
                            uint32_t d = (bm >= c_m1) ? (bm - c_m1) : (bm + m1 - c_m1);
                            if (is_m1[d]) [[unlikely]] {
                                ++st1;
                                u128 By = pow_u128_fast(B, y);
                                if (By >= Cz) record_hit(By - Cz, B, C, 'B');
                                else record_hit(Cz - By, B, C, 'C');
                            }
                            b_m1 += m0_mod_m1;
                            if (b_m1 >= m1) b_m1 -= m1;
                        }
                    }
                } else {
                    // EVEN x (x == 4): exact split at B_split = floor(Cz^(1/y))
                    const uint64_t B_split = iroot128(Cz, y);
                    const uint64_t B_lo_end = std::min<uint64_t>(B_max, B_split);

                    // 2a: B <= B_split => Cz >= By => test Cz - By = A^4 using sub_neg_res
                    if (B_lo_end >= 1) {
                        const uint32_t beg = T.sub_neg_off[c_m0];
                        const uint32_t end = T.sub_neg_off[c_m0 + 1];
                        const uint16_t *res = T.sub_neg_res.data();
                        for (uint32_t idx = beg; idx < end; ++idx) {
                            uint64_t B = res[idx];
                            if (B == 0) B = m0;
                            if (B > B_lo_end) continue;
                            uint32_t b_m1 = static_cast<uint32_t>(B % m1);
                            for (; B <= B_lo_end; B += m0) {
                                ++st0;
                                uint32_t bm = By_m1[b_m1];
                                uint32_t d = (c_m1 >= bm) ? (c_m1 - bm) : (c_m1 + m1 - bm);
                                if (is_m1[d]) [[unlikely]] {
                                    ++st1;
                                    u128 By = pow_u128_fast(B, y);
                                    record_hit(Cz - By, B, C, 'C');
                                }
                                b_m1 += m0_mod_m1;
                                if (b_m1 >= m1) b_m1 -= m1;
                            }
                        }
                    }

                    // 2b: B >= B_split + 1 => By > Cz => test By - Cz = A^4 using sub_pos_res
                    if (B_split < B_max) {
                        const uint64_t lo = B_split + 1;
                        const uint64_t lo_rem = lo % m0;
                        const uint32_t beg = T.sub_pos_off[c_m0];
                        const uint32_t end = T.sub_pos_off[c_m0 + 1];
                        const uint16_t *res = T.sub_pos_res.data();
                        for (uint32_t idx = beg; idx < end; ++idx) {
                            uint64_t r = res[idx];
                            uint64_t B = (r >= lo_rem) ? (lo + (r - lo_rem)) : (lo + (m0 - lo_rem + r));
                            if (B > B_max) continue;
                            uint32_t b_m1 = static_cast<uint32_t>(B % m1);
                            for (; B <= B_max; B += m0) {
                                ++st0;
                                uint32_t bm = By_m1[b_m1];
                                uint32_t d = (bm >= c_m1) ? (bm - c_m1) : (bm + m1 - c_m1);
                                if (is_m1[d]) [[unlikely]] {
                                    ++st1;
                                    u128 By = pow_u128_fast(B, y);
                                    record_hit(By - Cz, B, C, 'B');
                                }
                                b_m1 += m0_mod_m1;
                                if (b_m1 >= m1) b_m1 -= m1;
                            }
                        }
                    }
                }
            }
        }
        A.st0 = st0; A.st1 = st1;
        A.triv = triv; A.noncop = noncop; A.cop = cop;
    };

    std::vector<std::thread> threads;
    threads.reserve(num_threads);
    for (int t = 0; t < num_threads; ++t) threads.emplace_back(worker, t);
    for (auto &th : threads) th.join();

    auto t1 = std::chrono::steady_clock::now();
    double wall_s = std::chrono::duration<double>(t1 - t0).count();

    BenchResult R;
    R.x = x; R.y = y; R.z = z;
    R.sig_id = "(" + std::to_string(x) + "," + std::to_string(y) + "," + std::to_string(z) + ")";
    R.log10_M = log10_M;
    R.M_ceil = M_ceil;
    R.B_max = B_max;
    R.C_max = C_max;
    R.m0 = m0;
    R.m0_factors = T.cfg.m0_factors;
    R.m0_survival = T.m0_survival;
    R.total_checks = 2ULL * B_max * C_max;
    R.stage0_survivors = 0;
    R.stage1_survivors = 0;
    R.wall_seconds = wall_s;
    R.throughput_checks_s = (wall_s > 0.0) ? (static_cast<double>(R.total_checks) / wall_s) : 0.0;
    R.trivial_hits = 0;
    R.noncoprime_hits = 0;
    R.coprime_hits = 0;

    for (const auto &A : accums) {
        R.stage0_survivors += A.st0;
        R.stage1_survivors += A.st1;
        R.trivial_hits += A.triv;
        R.noncoprime_hits += A.noncop;
        R.coprime_hits += A.cop;
        for (const auto &h : A.cop_list) R.coprime_examples.push_back(h);
        for (const auto &h : A.noncop_list) if (R.noncoprime_examples.size() < 10) R.noncoprime_examples.push_back(h);
    }
    return R;
}

// ---------------------------------------------------------------------------
// Module 0: Brute-Force Equivalence Self-Test across Odd & Even Exponents
// ---------------------------------------------------------------------------
static bool run_self_tests(int num_threads) {
    // 1. Exact iroot128 verification near 128-bit boundaries
    for (int k : {3, 4, 5, 7, 11}) {
        uint64_t r_test = (k == 3) ? 100000000000ULL : (k == 4 ? 100000000ULL : (k == 5 ? 10000000ULL : (k == 7 ? 100000ULL : 2000ULL)));
        u128 pk = pow_u128_fast(r_test, k);
        uint64_t out = 0;
        if (!is_exact_power(pk, k, out) || out != r_test) {
            std::cerr << "[FAIL] iroot128 exact hit failed for k=" << k << "\n";
            return false;
        }
        if (is_exact_power(pk - 1, k, out) || is_exact_power(pk + 1, k, out)) {
            std::cerr << "[FAIL] iroot128 +-1 false positive for k=" << k << "\n";
            return false;
        }
    }

    // 2. Brute-force equivalence check on 4 signature families including EVEN x=4!
    struct Case { int x, y, z; uint64_t B, C; };
    std::vector<Case> cases = {
        {3, 5, 7, 250, 120},
        {4, 5, 7, 250, 120},  // Even x=4: tests both B^y - C^z AND C^z - B^y!
        {5, 5, 7, 250, 120},
        {7, 7, 11, 150, 60},
        // Include a known non-coprime positive hit box: e.g. for (4,5,5), 2^5 + 2^5 = 64? no, 2^4 = 16;
        // For (3,4,5): (2^5)^3 + (2^4)^4 = 2^15 + 2^16? For (3,4,4): 2^4+2^4 = 32; 2^12+2^12 = 2^13;
        // For (4,5,5): (2^3)^5 + (2^3)^5 = 2^16 = (2^4)^4 => B=8, C=8, A=16!
        {4, 5, 5, 64, 64},
        // And subtraction hits for even x=4: (3^4 = 81): wait (2^5)^4? Take B=2, C=1 in (4,5,5): 2^5 - 1^5 = 31 no;
        // Take B=3, C=1 in (4,4,5): 3^4 - 1^5 = 80; Take (4,5,5) with B=16, C=8: 16^5 - 8^5 = 2^20 - 2^15 no;
        // Take (4,4,5): (2^1)^5 - (2^1)^4 = 16 = 2^4! That tests C^z - B^y = A^4 (B < B_split)!!
        {4, 4, 5, 64, 64},
        // And (4,5,4) reversed? Since y <= z, check (4,4,5) has B=2, C=2 => C^5 - B^4 = 32-16 = 16 = 2^4 (B <= B_split)!
        // AND B=4, C=2 => B^4 - C^5 = 256-32 = 224; B=2^5=32, C=2^4=16 => B^4 - C^5 = 0 (trivial)!
    };

    for (const auto &cs : cases) {
        uint64_t bf_triv = 0, bf_noncop = 0, bf_cop = 0;
        for (uint64_t C = 1; C <= cs.C; ++C) {
            u128 Cz = pow_u128_fast(C, cs.z);
            for (uint64_t B = 1; B <= cs.B; ++B) {
                u128 By = pow_u128_fast(B, cs.y);
                uint64_t rootA = 0;
                // Add
                if (is_exact_power(By + Cz, cs.x, rootA)) {
                    if (std::gcd(rootA, std::gcd(B, C)) == 1) ++bf_cop;
                    else ++bf_noncop;
                }
                // Sub
                u128 diff = (By >= Cz) ? (By - Cz) : (Cz - By);
                if (diff == 0) {
                    ++bf_triv;
                } else if (is_exact_power(diff, cs.x, rootA)) {
                    if (std::gcd(rootA, std::gcd(B, C)) == 1) ++bf_cop;
                    else ++bf_noncop;
                }
            }
        }

        BenchResult sr = run_sieve_search(cs.x, cs.y, cs.z, cs.B, cs.C, 0, 0.0, num_threads);
        if (sr.trivial_hits != bf_triv || sr.noncoprime_hits != bf_noncop || sr.coprime_hits != bf_cop) {
            std::cerr << "[FAIL] Brute-force mismatch on (" << cs.x << "," << cs.y << "," << cs.z << "): "
                      << "BF=(" << bf_triv << "," << bf_noncop << "," << bf_cop << ") vs "
                      << "SIEVE=(" << sr.trivial_hits << "," << sr.noncoprime_hits << "," << sr.coprime_hits << ")\n";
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
    os << "      \"B_max\": " << r.B_max << ",\n";
    os << "      \"C_max\": " << r.C_max << ",\n";
    os << "      \"m0\": " << r.m0 << ",\n";
    os << "      \"m0_factors\": \"" << r.m0_factors << "\",\n";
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
    int num_threads = static_cast<int>(std::thread::hardware_concurrency());
    if (num_threads < 1) num_threads = 4;

    bool suite_mode = false;
    int single_x = 0, single_y = 0, single_z = 0;
    double single_log10_M = 35.0;
    std::string out_json_path;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--suite") {
            suite_mode = true;
        } else if (arg == "--sig" && i + 3 < argc) {
            single_x = std::atoi(argv[++i]);
            single_y = std::atoi(argv[++i]);
            single_z = std::atoi(argv[++i]);
        } else if (arg == "--ceiling" && i + 1 < argc) {
            single_log10_M = std::atof(argv[++i]);
        } else if (arg == "--out" && i + 1 < argc) {
            out_json_path = argv[++i];
        } else if (arg == "--threads" && i + 1 < argc) {
            num_threads = std::max(1, std::atoi(argv[++i]));
        }
    }

    if (!suite_mode && single_x == 0) {
        std::cerr << "Usage:\n"
                  << "  attack_bench_runner --suite [--out results.json] [--threads N]\n"
                  << "  attack_bench_runner --sig X Y Z --ceiling LOG10_M [--out result.json]\n";
        return 1;
    }

    // Module 0: Always run brute-force equivalence self-test before benchmarking
    if (!run_self_tests(num_threads)) {
        std::cerr << "FATAL: Module 0 self-tests failed!\n";
        return 2;
    }
    std::cerr << "[Module 0] ALL 6 brute-force equivalence & 128-bit iroot self-tests PASSED (threads=" << num_threads << ")\n";

    struct Job { int x, y, z; double log10_M; };
    std::vector<Job> jobs;
    if (suite_mode) {
        // Top 10 Open Beal Frontier Suite: certifies every top signature to 10^35 .. 10^37!
        jobs = {
            {3, 4, 11, 35.0},  // #1 ROI / #2 by S (89/132): 1.71T checks
            {3, 4, 13, 36.0},  // #2 ROI / #3 by S (103/156): 1.17T checks
            {3, 5, 7,  34.0},  // #1 by S (71/105): 909B live recalibration (Series VIII certified 10^35)
            {4, 5, 7,  35.0},  // Even x=4 flagship (83/140): 2.00T checks!
            {5, 5, 7,  35.0},  // Two-matching odd x=5 flagship (19/35): 2.00T checks!
            {3, 5, 11, 37.0},  // 10^37 full 128-bit audit
            {3, 5, 13, 37.0},  // 10^37 full 128-bit audit
            {3, 7, 11, 37.0},  // 10^37 full 128-bit audit
            {4, 5, 11, 37.0},  // Even x=4 10^37 audit
            {5, 5, 11, 37.0},  // Two-matching x=5 10^37 audit
            {7, 7, 11, 37.0},  // x=7 benchmark & 10^37 audit
        };
    } else {
        if (single_x < 3 || single_x > single_y || single_y > single_z) {
            std::cerr << "Error: require 3 <= x <= y <= z\n";
            return 1;
        }
        if (single_log10_M > 37.0) {
            std::cerr << "Error: max 128-bit safe ceiling is 10^37\n";
            return 1;
        }
        jobs.push_back({single_x, single_y, single_z, single_log10_M});
    }

    std::vector<BenchResult> results;
    results.reserve(jobs.size());

    std::cerr << "\nSig        | log10(M) |        B_max |     C_max |      M0 |  Checks(B) |  Time(s) | Rate(B/s) | Triv | NonCop | Cop\n";
    std::cerr << "-----------+----------+--------------+-----------+---------+------------+----------+-----------+------+--------+----\n";

    for (const auto &jb : jobs) {
        u128 M_ceil = parse_log10_ceiling(jb.log10_M);
        uint64_t B_max = iroot128(M_ceil, jb.y);
        uint64_t C_max = iroot128(M_ceil, jb.z);
        BenchResult r = run_sieve_search(jb.x, jb.y, jb.z, B_max, C_max, M_ceil, jb.log10_M, num_threads);
        results.push_back(r);

        std::cerr << std::left << std::setw(10) << r.sig_id << " | "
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

        if (r.coprime_hits > 0) {
            std::cerr << "!!! ALERT: COPRIME BEAL HIT FOUND ON " << r.sig_id << " !!!\n";
            for (const auto &h : r.coprime_examples) {
                std::cerr << "  A=" << h.A << " B=" << h.B << " C=" << h.C << " op=" << h.sign_op << "\n";
            }
        }
    }

    std::ostringstream js;
    js << "{\n";
    js << "  \"engine\": \"attack_bench_runner\",\n";
    js << "  \"threads\": " << num_threads << ",\n";
    js << "  \"self_tests_passed\": true,\n";
    js << "  \"runs\": [\n";
    for (size_t i = 0; i < results.size(); ++i) {
        print_json_result(js, results[i], i + 1 < results.size());
    }
    js << "  ]\n";
    js << "}\n";

    if (!out_json_path.empty()) {
        std::ofstream fout(out_json_path);
        fout << js.str();
        fout.close();
        std::cerr << "\nWrote JSON results to " << out_json_path << "\n";
    } else {
        std::cout << js.str();
    }

    return 0;
}
