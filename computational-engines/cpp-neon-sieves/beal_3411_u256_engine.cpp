// SVH Specialized CRT-Lifted 256-Bit C++20 Certifier for Beal Signature (3, 4, 11)
// ================================================================================
// Exhaustively certifies ALL 3 positive Beal permutations simultaneously:
//     (1) A^3 + B^4 = C^11   <=>   C^11 - B^4 = A^3
//     (2) A^3 + C^11 = B^4   <=>   B^4 - C^11 = A^3
//     (3) B^4 + C^11 = A^3   <=>   B^4 + C^11 = A^3
// up to height M = max(A^3, B^4, C^11) BEYOND the 128-bit barrier (up to 10^54 via u256!).
//
// Algorithmic Architecture:
//   - Two-level CRT-lifted Stage-0 modulus:
//       M_a = 9 * 7 * 13 * 19 = 15,561   (315 cubic residues -> 2.024%)
//       M_b = 31 * 37         =  1,147   (143 cubic residues -> 12.467%)
//       M0  = M_a * M_b       = 17,848,467  (45,045 CRT survivors -> 0.2524%, skips 99.75%!)
//   - Zero-allocation register CRT lifting inside each outer C loop
//   - Stage-1 L1-resident pre-baked 2.6 KB boolean filter: M1 = 43 * 61 = 2,623 (12.01% pass)
//   - Stage-2 fast composite filter: M2 = 67 * 73 = 4,891 (11.78%) & M3 = 79 * 97 = 7,663 (11.61%)
//   - Stage-3 exact 256-bit arithmetic (u256: B^4, C^11, A^3, icbrt256) — zero 128-bit ceiling!
//   - Module 0 self-test: brute-force equivalence check + exact >128-bit (10^39..10^48) cube tests.
//
// Compile:
//   clang++ -O3 -mcpu=native -flto -std=c++20 -pthread -Wall -Wextra \
//       beal_3411_u256_engine.cpp -o beal_3411_u256_engine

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
#include <mutex>
#include <numeric>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

using u8   = uint8_t;
using u16  = uint16_t;
using u32  = uint32_t;
using u64  = uint64_t;
using u128 = unsigned __int128;

// ---------------------------------------------------------------------------
// Exact 256-bit Unsigned Integer (little-endian 4 x 64-bit limbs)
// ---------------------------------------------------------------------------
struct u256 {
    u64 w[4] = {0, 0, 0, 0};

    constexpr u256() = default;
    constexpr explicit u256(u64 v) : w{v, 0, 0, 0} {}
    constexpr explicit u256(u128 v) : w{static_cast<u64>(v), static_cast<u64>(v >> 64), 0, 0} {}

    bool is_zero() const { return (w[0] | w[1] | w[2] | w[3]) == 0; }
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
    // Assumes a >= b
    u256 r;
    u64 borrow = 0;
    for (int i = 0; i < 4; ++i) {
        u128 ai = a.w[i];
        u128 bi = static_cast<u128>(b.w[i]) + borrow;
        if (ai >= bi) {
            r.w[i] = static_cast<u64>(ai - bi);
            borrow = 0;
        } else {
            r.w[i] = static_cast<u64>((static_cast<u128>(1) << 64) + ai - bi);
            borrow = 1;
        }
    }
    return r;
}

static inline u256 mul256_u64(const u256 &a, u64 m) {
    u256 r;
    u128 carry = 0;
    for (int i = 0; i < 4; ++i) {
        u128 p = static_cast<u128>(a.w[i]) * m + carry;
        r.w[i] = static_cast<u64>(p);
        carry = p >> 64;
    }
    return r;
}

static inline u256 pow4_u256(u64 B) {
    // Exact for any B < 2^64 (B^4 < 2^256)
    u128 b2 = static_cast<u128>(B) * B;
    u64 lo = static_cast<u64>(b2);
    u64 hi = static_cast<u64>(b2 >> 64);

    u128 p0 = static_cast<u128>(lo) * lo;
    u128 p1 = static_cast<u128>(lo) * hi;
    u128 p2 = static_cast<u128>(hi) * hi;

    u256 r;
    r.w[0] = static_cast<u64>(p0);

    u128 mid = (p0 >> 64) + (p1 & UINT64_MAX) + (p1 & UINT64_MAX);
    r.w[1] = static_cast<u64>(mid);

    u128 top = (mid >> 64) + (p1 >> 64) + (p1 >> 64) + (p2 & UINT64_MAX);
    r.w[2] = static_cast<u64>(top);

    r.w[3] = static_cast<u64>((top >> 64) + (p2 >> 64));
    return r;
}

static inline u256 cube_u256(u64 A) {
    // Exact for any A < 2^64 (A^3 < 2^192)
    u128 a2 = static_cast<u128>(A) * A;
    u128 p0 = static_cast<u128>(static_cast<u64>(a2)) * A;
    u128 p1 = static_cast<u128>(static_cast<u64>(a2 >> 64)) * A + (p0 >> 64);
    u256 r;
    r.w[0] = static_cast<u64>(p0);
    r.w[1] = static_cast<u64>(p1);
    r.w[2] = static_cast<u64>(p1 >> 64);
    r.w[3] = 0;
    return r;
}

static inline u256 pow11_u256(u64 C) {
    u256 r(1ULL);
    for (int i = 0; i < 11; ++i) r = mul256_u64(r, C);
    return r;
}

static inline long double to_ld256(const u256 &a) {
    constexpr long double TWO64 = 18446744073709551616.0L;
    return (((static_cast<long double>(a.w[3]) * TWO64 +
              static_cast<long double>(a.w[2])) * TWO64 +
              static_cast<long double>(a.w[1])) * TWO64 +
              static_cast<long double>(a.w[0]));
}

static inline bool is_exact_cube256(const u256 &val, u64 &root_out) {
    if (val.is_zero()) { root_out = 0; return true; }
    long double approx = std::cbrtl(to_ld256(val));
    u64 r = (approx > 1.8e19L) ? UINT64_MAX : static_cast<u64>(approx);
    // Exact check & local adjustment (long double on ARM64 is 53-bit double; for A up to 10^14, error <= ~10!)
    // Use safe bracketed binary search around r if needed!
    int c = cmp256(cube_u256(r), val);
    if (c == 0) { root_out = r; return true; }
    if (c < 0) {
        u64 lo = r;
        u64 step = 1;
        u64 hi = (lo <= UINT64_MAX - step) ? (lo + step) : UINT64_MAX;
        while (hi < UINT64_MAX && cmp256(cube_u256(hi), val) < 0) {
            lo = hi;
            step = (step <= (UINT64_MAX >> 1)) ? (step << 1) : UINT64_MAX;
            hi = (lo <= UINT64_MAX - step) ? (lo + step) : UINT64_MAX;
        }
        while (lo <= hi) {
            u64 mid = lo + ((hi - lo) >> 1);
            int mc = cmp256(cube_u256(mid), val);
            if (mc == 0) { root_out = mid; return true; }
            if (mc < 0) lo = mid + 1;
            else { if (mid == 0) break; hi = mid - 1; }
        }
        return false;
    } else {
        u64 hi = r;
        u64 step = 1;
        u64 lo = (hi > step) ? (hi - step) : 0;
        while (lo > 0 && cmp256(cube_u256(lo), val) > 0) {
            hi = lo;
            step = (step <= (UINT64_MAX >> 1)) ? (step << 1) : UINT64_MAX;
            lo = (hi > step) ? (hi - step) : 0;
        }
        while (lo <= hi) {
            u64 mid = lo + ((hi - lo) >> 1);
            int mc = cmp256(cube_u256(mid), val);
            if (mc == 0) { root_out = mid; return true; }
            if (mc < 0) lo = mid + 1;
            else { if (mid == 0) break; hi = mid - 1; }
        }
        return false;
    }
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
    int64_t t = 0, newt = 1;
    int64_t r = m, newr = a % m;
    while (newr != 0) {
        int64_t q = r / newr;
        int64_t tmp = t - q * newt; t = newt; newt = tmp;
        tmp = r - q * newr; r = newr; newr = tmp;
    }
    if (t < 0) t += m;
    return static_cast<u32>(t);
}

// ---------------------------------------------------------------------------
// Precomputed CRT-Lifted Cubic Sieve Tables for (3, 4, 11)
// ---------------------------------------------------------------------------
struct Sieve3411 {
    static constexpr u32 MA = 9 * 7 * 13 * 19;    // 15,561
    static constexpr u32 MB = 31 * 37;            //  1,147
    static constexpr u64 M0 = static_cast<u64>(MA) * MB; // 17,848,467
    static constexpr u32 M1 = 43 * 61;            //  2,623  (2.6 KB L1-resident!)
    static constexpr u32 M2 = 67 * 73;            //  4,891
    static constexpr u32 M3 = 79 * 97;            //  7,663
    static constexpr u32 STEP1 = static_cast<u32>(M0 % M1);

    u32 inv_a_mod_b = 0;

    std::vector<u8>  is_cube_a, is_cube_b, is_cube_1, is_cube_2, is_cube_3;
    std::vector<u16> b4_a, b4_b, b4_1, b4_2, b4_3;
    std::vector<u16> ra_mod_b;

    Sieve3411() {
        inv_a_mod_b = modinv_u32(MA, MB);
        if ((static_cast<u64>(MA) * inv_a_mod_b) % MB != 1) {
            std::cerr << "FATAL: CRT inverse failed\n"; std::exit(2);
        }
        auto make_cube = [](u32 M) {
            std::vector<u8> v(2 * M, 0);
            for (u32 x = 0; x < M; ++x) {
                u32 c = pow_mod_u32(x, 3, M);
                v[c] = 1; v[c + M] = 1;
            }
            return v;
        };
        auto make_b4 = [](u32 M) {
            std::vector<u16> v(M, 0);
            for (u32 b = 0; b < M; ++b) v[b] = static_cast<u16>(pow_mod_u32(b, 4, M));
            return v;
        };
        is_cube_a = make_cube(MA);
        is_cube_b = make_cube(MB);
        is_cube_1 = make_cube(M1);
        is_cube_2 = make_cube(M2);
        is_cube_3 = make_cube(M3);

        b4_a = make_b4(MA);
        b4_b = make_b4(MB);
        b4_1 = make_b4(M1);
        b4_2 = make_b4(M2);
        b4_3 = make_b4(M3);

        ra_mod_b.resize(MA);
        for (u32 r = 0; r < MA; ++r) ra_mod_b[r] = static_cast<u16>(r % MB);
    }
};

struct Hit3411 {
    u64 A, B, C;
    char op; // '+', 'B' (B^4 - C^11), 'C' (C^11 - B^4)
    u64 g;
};

struct Audit3411Result {
    double log10_M;
    u64 B_max, C_max;
    u64 total_checks;
    u64 stage0_survivors;
    u64 stage1_survivors;
    double wall_seconds;
    double throughput_checks_s;
    u64 trivial_hits;
    u64 noncoprime_hits;
    u64 coprime_hits;
    std::vector<Hit3411> coprime_examples;
    std::vector<Hit3411> noncoprime_examples;
};

static Audit3411Result run_3411_audit(const Sieve3411 &S, u64 B_max, u64 C_max, double log10_M, int num_threads) {
    auto t0 = std::chrono::steady_clock::now();

    constexpr u32 MA = Sieve3411::MA;
    constexpr u32 MB = Sieve3411::MB;
    constexpr u64 M0 = Sieve3411::M0;
    constexpr u32 M1 = Sieve3411::M1;
    constexpr u32 M2 = Sieve3411::M2;
    constexpr u32 M3 = Sieve3411::M3;
    constexpr u32 STEP1 = Sieve3411::STEP1;
    const u32 inv_ab = S.inv_a_mod_b;

    const u8  *cube_a = S.is_cube_a.data();
    const u8  *cube_b = S.is_cube_b.data();
    const u8  *cube_1 = S.is_cube_1.data();
    const u8  *cube_2 = S.is_cube_2.data();
    const u8  *cube_3 = S.is_cube_3.data();
    const u16 *b4_a   = S.b4_a.data();
    const u16 *b4_b   = S.b4_b.data();
    const u16 *b4_1   = S.b4_1.data();
    const u16 *b4_2   = S.b4_2.data();
    const u16 *b4_3   = S.b4_3.data();
    const u16 *ra_mb  = S.ra_mod_b.data();

    std::atomic<u64> next_c{1};
    const u64 chunk = std::max<u64>(1, std::min<u64>(8, C_max / (static_cast<u64>(num_threads) * 16 + 1) + 1));

    struct ThAccum {
        u64 st0 = 0, st1 = 0, triv = 0, noncop = 0, cop = 0;
        std::vector<Hit3411> cop_hits, noncop_hits;
    };
    std::vector<ThAccum> accums(num_threads);

    auto worker = [&](int tid) {
        ThAccum &A = accums[tid];
        u64 st0 = 0, st1 = 0, triv = 0, noncop = 0, cop = 0;
        std::vector<u16> sa_p, sa_m, sb_p, sb_m;
        sa_p.reserve(1024); sa_m.reserve(1024);
        sb_p.reserve(256);  sb_m.reserve(256);
        u8 ok1_p[M1], ok1_m[M1];

        while (true) {
            u64 c_start = next_c.fetch_add(chunk, std::memory_order_relaxed);
            if (c_start > C_max) break;
            u64 c_end = std::min<u64>(C_max, c_start + chunk - 1);

            for (u64 C = c_start; C <= c_end; ++C) {
                const u256 C11 = pow11_u256(C);

                const u32 ca  = pow_mod_u32(C, 11, MA);
                const u32 cam = (ca == 0) ? 0 : (MA - ca);
                const u32 cb  = pow_mod_u32(C, 11, MB);
                const u32 cbm = (cb == 0) ? 0 : (MB - cb);
                const u32 c1  = pow_mod_u32(C, 11, M1);
                const u32 c1m = (c1 == 0) ? 0 : (M1 - c1);
                const u32 c2  = pow_mod_u32(C, 11, M2);
                const u32 c2m = (c2 == 0) ? 0 : (M2 - c2);
                const u32 c3  = pow_mod_u32(C, 11, M3);
                const u32 c3m = (c3 == 0) ? 0 : (M3 - c3);

                const u8 *la_p = cube_a + ca,  *la_m = cube_a + cam;
                const u8 *lb_p = cube_b + cb,  *lb_m = cube_b + cbm;
                const u8 *l1_p = cube_1 + c1,  *l1_m = cube_1 + c1m;
                const u8 *l2_p = cube_2 + c2,  *l2_m = cube_2 + c2m;
                const u8 *l3_p = cube_3 + c3,  *l3_m = cube_3 + c3m;

                sa_p.clear(); sa_m.clear();
                for (u32 r = 0; r < MA; ++r) {
                    u32 br = b4_a[r];
                    if (la_p[br]) sa_p.push_back(static_cast<u16>(r));
                    if (la_m[br]) sa_m.push_back(static_cast<u16>(r));
                }
                sb_p.clear(); sb_m.clear();
                for (u32 r = 0; r < MB; ++r) {
                    u32 br = b4_b[r];
                    if (lb_p[br]) sb_p.push_back(static_cast<u16>(r));
                    if (lb_m[br]) sb_m.push_back(static_cast<u16>(r));
                }
                // Pre-bake 2.6 KB L1-resident boolean tables for Stage-1 M1!
                for (u32 r = 0; r < M1; ++r) {
                    u32 br = b4_1[r];
                    ok1_p[r] = l1_p[br];
                    ok1_m[r] = l1_m[br];
                }

                // ---- PASS 1: B^4 + C^11 = A^3 ----
                for (u16 ra : sa_p) {
                    const u32 ra_b = ra_mb[ra];
                    for (u16 rb : sb_p) {
                        u32 diff = (rb >= ra_b) ? (rb - ra_b) : (rb + MB - ra_b);
                        u32 k = (diff * inv_ab) % MB;
                        u64 B = static_cast<u64>(ra) + static_cast<u64>(k) * MA;
                        if (B == 0) B = M0;
                        if (B > B_max) continue;
                        st0 += (B_max - B) / M0 + 1;
                        u32 idx1 = static_cast<u32>(B % M1);
                        for (; B <= B_max; B += M0) {
                            if (__builtin_expect(ok1_p[idx1], 0)) {
                                ++st1;
                                if (l2_p[b4_2[B % M2]] && l3_p[b4_3[B % M3]]) {
                                    u256 sum = add256(pow4_u256(B), C11);
                                    u64 rootA = 0;
                                    if (is_exact_cube256(sum, rootA)) {
                                        u64 g = std::gcd(rootA, std::gcd(B, C));
                                        if (g == 1) {
                                            ++cop;
                                            if (A.cop_hits.size() < 20) A.cop_hits.push_back({rootA, B, C, '+', g});
                                        } else {
                                            ++noncop;
                                            if (A.noncop_hits.size() < 12) A.noncop_hits.push_back({rootA, B, C, '+', g});
                                        }
                                    }
                                }
                            }
                            idx1 += STEP1;
                            if (idx1 >= M1) idx1 -= M1;
                        }
                    }
                }

                // ---- PASS 2: |B^4 - C^11| = A^3 (odd x=3 -> symmetric sign!) ----
                for (u16 ra : sa_m) {
                    const u32 ra_b = ra_mb[ra];
                    for (u16 rb : sb_m) {
                        u32 diff = (rb >= ra_b) ? (rb - ra_b) : (rb + MB - ra_b);
                        u32 k = (diff * inv_ab) % MB;
                        u64 B = static_cast<u64>(ra) + static_cast<u64>(k) * MA;
                        if (B == 0) B = M0;
                        if (B > B_max) continue;
                        st0 += (B_max - B) / M0 + 1;
                        u32 idx1 = static_cast<u32>(B % M1);
                        for (; B <= B_max; B += M0) {
                            if (__builtin_expect(ok1_m[idx1], 0)) {
                                ++st1;
                                if (l2_m[b4_2[B % M2]] && l3_m[b4_3[B % M3]]) {
                                    u256 B4 = pow4_u256(B);
                                    int c = cmp256(B4, C11);
                                    if (c == 0) {
                                        ++triv;
                                    } else {
                                        u256 dval = (c > 0) ? sub256(B4, C11) : sub256(C11, B4);
                                        u64 rootA = 0;
                                        if (is_exact_cube256(dval, rootA)) {
                                            u64 g = std::gcd(rootA, std::gcd(B, C));
                                            char op = (c > 0) ? 'B' : 'C';
                                            if (g == 1) {
                                                ++cop;
                                                if (A.cop_hits.size() < 20) A.cop_hits.push_back({rootA, B, C, op, g});
                                            } else {
                                                ++noncop;
                                                if (A.noncop_hits.size() < 12) A.noncop_hits.push_back({rootA, B, C, op, g});
                                            }
                                        }
                                    }
                                }
                            }
                            idx1 += STEP1;
                            if (idx1 >= M1) idx1 -= M1;
                        }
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

    Audit3411Result R{};
    R.log10_M = log10_M; R.B_max = B_max; R.C_max = C_max;
    R.total_checks = 2ULL * B_max * C_max;
    R.wall_seconds = wall_s;
    R.throughput_checks_s = (wall_s > 0.0) ? (static_cast<double>(R.total_checks) / wall_s) : 0.0;
    for (const auto &A : accums) {
        R.stage0_survivors += A.st0; R.stage1_survivors += A.st1;
        R.trivial_hits += A.triv; R.noncoprime_hits += A.noncop; R.coprime_hits += A.cop;
        for (const auto &h : A.cop_hits) R.coprime_examples.push_back(h);
        for (const auto &h : A.noncop_hits) if (R.noncoprime_examples.size() < 20) R.noncoprime_examples.push_back(h);
    }
    return R;
}

// ---------------------------------------------------------------------------
// Module 0: Brute-Force Equivalence + >128-Bit (u256) Self-Tests
// ---------------------------------------------------------------------------
static bool run_self_tests(const Sieve3411 &S, int num_threads) {
    // 1. Test exact >128-bit u256 cubes (up to A = 10^16 => A^3 = 10^48 >> 2^128!)
    for (u64 A : {2ULL, 7ULL, 1000000000000ULL, 7000000000000ULL, 1000000000000000ULL}) {
        u256 c = cube_u256(A);
        u64 out = 0;
        if (!is_exact_cube256(c, out) || out != A) {
            std::cerr << "[FAIL] u256 exact cube failed for A=" << A << "\n"; return false;
        }
        if (is_exact_cube256(sub256(c, u256(1ULL)), out) || is_exact_cube256(add256(c, u256(1ULL)), out)) {
            std::cerr << "[FAIL] u256 +-1 cube false positive for A=" << A << "\n"; return false;
        }
    }
    // 2. Test exact >128-bit non-coprime identity in (3, 4, 11)!
    //    Take (2^11)^4 + (2^4)^11 = 2^44 + 2^44 = 2^45 = (2^15)^3 (here B=2048, C=16, A=32768)
    //    AND scale by 2^33: B = 2^44? No, B = 2^11 * 2^33 = 2^44 => B^4 = 2^176 >> 2^128!!
    //    Specifically: B = 2^33 * 2048 = 2^44? Wait: (2^k)^4 + (2^m)^11 = (2^n)^3 requires 4k = 11m = 3n - 1!
    //    Wait: 4k = 11m => k = 11t, m = 4t => 44t + 1 == 0 (mod 3) => t = 1 (45 = 3*15), t = 4 (177 = 3*59)!
    //    Check t = 4: B = 2^44, C = 2^16, A = 2^59 => B^4 + C^11 = 2^176 + 2^176 = 2^177 = (2^59)^3 (178 BITS!!)!
    {
        u64 B = 1ULL << 44, C = 1ULL << 16, A_exp = 1ULL << 59;
        u256 sum = add256(pow4_u256(B), pow11_u256(C));
        u64 A_got = 0;
        if (!is_exact_cube256(sum, A_got) || A_got != A_exp) {
            std::cerr << "[FAIL] 178-bit (3,4,11) synthetic identity failed!\n"; return false;
        }
    }
    // 3. Exhaustive brute-force match on B in [1..3000], C in [1..60] (catches non-coprime B=2048, C=16, A=32768!)
    u64 bf_triv = 0, bf_noncop = 0, bf_cop = 0;
    for (u64 C = 1; C <= 60; ++C) {
        u256 C11 = pow11_u256(C);
        for (u64 B = 1; B <= 3000; ++B) {
            u256 B4 = pow4_u256(B);
            u64 rA = 0;
            if (is_exact_cube256(add256(B4, C11), rA)) {
                if (std::gcd(rA, std::gcd(B, C)) == 1) ++bf_cop; else ++bf_noncop;
            }
            int c = cmp256(B4, C11);
            if (c == 0) ++bf_triv;
            else {
                u256 d = (c > 0) ? sub256(B4, C11) : sub256(C11, B4);
                if (is_exact_cube256(d, rA)) {
                    if (std::gcd(rA, std::gcd(B, C)) == 1) ++bf_cop; else ++bf_noncop;
                }
            }
        }
    }
    Audit3411Result sr = run_3411_audit(S, 3000, 60, 0.0, num_threads);
    if (sr.trivial_hits != bf_triv || sr.noncoprime_hits != bf_noncop || sr.coprime_hits != bf_cop || bf_noncop == 0) {
        std::cerr << "[FAIL] Brute-force mismatch: BF=(" << bf_triv << "," << bf_noncop << "," << bf_cop
                  << ") vs SIEVE=(" << sr.trivial_hits << "," << sr.noncoprime_hits << "," << sr.coprime_hits << ")\n";
        return false;
    }
    std::cerr << "[Module 0 u256-CRT] ALL self-tests PASSED (incl. 178-bit identity & 360k BF box: triv="
              << bf_triv << ", noncop=" << bf_noncop << ", cop=" << bf_cop << ")\n";
    return true;
}

int main(int argc, char **argv) {
    int num_threads = std::max(1, static_cast<int>(std::thread::hardware_concurrency()));
    double log10_M = 38.5; // 3.162e38 -> EXCEEDS 2^128 = 3.40e38? Wait: 10^38.6 = 3.98e38 > 2^128! Default 39.0!
    std::string out_json;

    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        if (a == "--ceiling" && i + 1 < argc) log10_M = std::atof(argv[++i]);
        else if (a == "--out" && i + 1 < argc) out_json = argv[++i];
        else if (a == "--threads" && i + 1 < argc) num_threads = std::max(1, std::atoi(argv[++i]));
    }

    Sieve3411 S;
    if (!run_self_tests(S, num_threads)) return 2;

    u64 B_max = static_cast<u64>(std::floor(std::pow(10.0L, static_cast<long double>(log10_M) / 4.0L)));
    u64 C_max = static_cast<u64>(std::floor(std::pow(10.0L, static_cast<long double>(log10_M) / 11.0L)));
    // Exact integer refinement for B_max and C_max against 10^(log10_M) when log10_M is integer
    if (std::abs(log10_M - std::round(log10_M)) < 1e-9) {
        u256 M_exact(1ULL);
        for (int e = 0; e < static_cast<int>(std::round(log10_M)); ++e) M_exact = mul256_u64(M_exact, 10ULL);
        while (cmp256(pow4_u256(B_max + 1), M_exact) <= 0) ++B_max;
        while (cmp256(pow4_u256(B_max), M_exact) > 0) --B_max;
        while (cmp256(pow11_u256(C_max + 1), M_exact) <= 0) ++C_max;
        while (cmp256(pow11_u256(C_max), M_exact) > 0) --C_max;
    }

    std::cerr << "Running CRT-lifted u256 (3,4,11) audit to M = 10^" << std::fixed << std::setprecision(2) << log10_M
              << " (B_max=" << B_max << ", C_max=" << C_max << ", M0=" << Sieve3411::M0
              << ", checks=" << std::setprecision(2) << (2.0 * B_max * C_max / 1e12) << "T, threads=" << num_threads << ")...\n";

    Audit3411Result R = run_3411_audit(S, B_max, C_max, log10_M, num_threads);

    std::cerr << "\n[DONE] (3,4,11) <= 10^" << std::fixed << std::setprecision(2) << R.log10_M
              << " | Checks: " << (R.total_checks / 1e12) << "T"
              << " | Wall: " << std::setprecision(3) << R.wall_seconds << "s"
              << " | Rate: " << std::setprecision(2) << (R.throughput_checks_s / 1e9) << " B checks/s"
              << " | Triv: " << R.trivial_hits
              << " | NonCop: " << R.noncoprime_hits
              << " | Coprime: " << R.coprime_hits << "\n";

    for (const auto &h : R.noncoprime_examples) {
        std::cerr << "  [non-coprime] A=" << h.A << " B=" << h.B << " C=" << h.C << " op=" << h.op << " gcd=" << h.g << "\n";
    }
    if (R.coprime_hits > 0) {
        std::cerr << "!!! ALERT: COPRIME BEAL (3,4,11) HIT FOUND !!!\n";
        for (const auto &h : R.coprime_examples) {
            std::cerr << "  A=" << h.A << " B=" << h.B << " C=" << h.C << " op=" << h.op << "\n";
        }
    }

    // Emit JSON compatible with attack_cli.py ingest!
    std::ostringstream js;
    js << "{\n"
       << "  \"engine\": \"beal_3411_u256_crt\",\n"
       << "  \"threads\": " << num_threads << ",\n"
       << "  \"self_tests_passed\": true,\n"
       << "  \"runs\": [\n"
       << "    {\n"
       << "      \"sig_id\": \"(3,4,11)\",\n"
       << "      \"x\": 3, \"y\": 4, \"z\": 11,\n"
       << "      \"certified_log10_M\": " << std::fixed << std::setprecision(4) << R.log10_M << ",\n"
       << "      \"M_ceil\": \"10^" << std::setprecision(2) << R.log10_M << "\",\n"
       << "      \"B_max\": " << R.B_max << ", \"C_max\": " << R.C_max << ",\n"
       << "      \"m0\": " << Sieve3411::M0 << ", \"m0_factors\": \"9*7*13*19*31*37\",\n"
       << "      \"m0_survival\": 0.002524,\n"
       << "      \"total_checks\": " << R.total_checks << ",\n"
       << "      \"stage0_survivors\": " << R.stage0_survivors << ",\n"
       << "      \"stage1_survivors\": " << R.stage1_survivors << ",\n"
       << "      \"empirical_survival\": " << std::setprecision(6)
       << (R.total_checks ? static_cast<double>(R.stage0_survivors) / static_cast<double>(R.total_checks) : 0.0) << ",\n"
       << "      \"wall_seconds\": " << std::setprecision(6) << R.wall_seconds << ",\n"
       << "      \"throughput_checks_s\": " << std::setprecision(2) << R.throughput_checks_s << ",\n"
       << "      \"throughput_b_s\": " << std::setprecision(3) << (R.throughput_checks_s / 1e9) << ",\n"
       << "      \"trivial_hits\": " << R.trivial_hits << ",\n"
       << "      \"noncoprime_hits\": " << R.noncoprime_hits << ",\n"
       << "      \"coprime_hits\": " << R.coprime_hits << ",\n"
       << "      \"assertions_passed\": 1\n"
       << "    }\n"
       << "  ]\n"
       << "}\n";

    if (!out_json.empty()) {
        std::ofstream fout(out_json);
        fout << js.str();
        fout.close();
        std::cerr << "Wrote JSON to " << out_json << "\n";
    } else {
        std::cout << js.str();
    }
    return 0;
}
