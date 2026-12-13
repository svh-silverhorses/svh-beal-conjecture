CXX      := clang++
CXXFLAGS := -O3 -std=c++20 -pthread -Wall -Wextra

TARGETS := fractal_crt_neon_u256 beal_3411_u256_engine nearmiss_descent_feedback \
           attack_bench_runner attack_bench_runner_v2 gate2_kraus_deep svh_gen8_adaptive_mesh

.PHONY: all clean

all: $(TARGETS)

%: %.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

clean:
	rm -f $(TARGETS)
