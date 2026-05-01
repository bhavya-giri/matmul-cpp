# Stage 0: minimal build (understanding-first; no CMake required).
CXX := clang++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2
CPPFLAGS := -Iinclude

BENCH_BIN = bench/stage0_verify

.PHONY: all clean run-stage0

all: $(BENCH_BIN)

$(BENCH_BIN): bench/stage0_verify.cpp include/matrix_utils.h include/timing.h
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ bench/stage0_verify.cpp

run-stage0: $(BENCH_BIN)
	./$(BENCH_BIN)

clean:
	rm -f $(BENCH_BIN)
