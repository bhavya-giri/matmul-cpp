/// Stage 0: naive matrix multiply + hand-checked 4×4 reference.

#include "matrix_utils.h"
#include "timing.h"

#include <cstdio>
#include <cstdlib>

/// C = A B with A: M×N, B: N×P, C: M×P (row-major).
static void matmul_naive(const double* A, const double* B, double* C, std::size_t M,
                         std::size_t N, std::size_t P) {
  for (std::size_t i = 0; i < M; ++i) {
    for (std::size_t j = 0; j < P; ++j) {
      double sum = 0.0;
      for (std::size_t k = 0; k < N; ++k)
        sum += A[i * N + k] * B[k * P + j];
      C[i * P + j] = sum;
    }
  }
}

/*
  Hand calculation for the test matrices below (4×4).

  A =
    1  2  3  4
    0  1  0  0
    0  0  1  0
    0  0  0  1

  B =
    1  0  0  0
    2  1  0  0
    3  0  1  0
    4  0  0  1

  c_00 = 1·1 + 2·2 + 3·3 + 4·4 = 1 + 4 + 9 + 16 = 30
  c_01 = 1·0 + 2·1 + 3·0 + 4·0 = 2
  c_02 = 1·0 + 2·0 + 3·1 + 4·0 = 3
  c_03 = 1·0 + 2·0 + 3·0 + 4·1 = 4

  Row 1 of A is [0 1 0 0]:
  c_10 = 2, c_11 = 1, c_12 = 0, c_13 = 0

  Row 2 of A is [0 0 1 0]:
  c_20 = 3, c_21 = 0, c_22 = 1, c_23 = 0

  Row 3 of A is [0 0 0 1]:
  c_30 = 4, c_31 = 0, c_32 = 0, c_33 = 1

  Expected C =
    30  2  3  4
     2  1  0  0
     3  0  1  0
     4  0  0  1
*/
static bool test_hand_computed_4x4() {
  constexpr std::size_t n = 4;
  const double A[n * n] = {
      1, 2, 3, 4,  //
      0, 1, 0, 0,  //
      0, 0, 1, 0,  //
      0, 0, 0, 1,  //
  };
  const double B[n * n] = {
      1, 0, 0, 0,  //
      2, 1, 0, 0,  //
      3, 0, 1, 0,  //
      4, 0, 0, 1,  //
  };
  const double C_expected[n * n] = {
      30, 2, 3, 4,  //
      2,  1, 0, 0,  //
      3,  0, 1, 0,  //
      4,  0, 0, 1,  //
  };

  double* C = matrix_alloc(n, n);
  if (!C) return false;

  matmul_naive(A, B, C, n, n, n);

  matrix_print(C, n, n, "C = A * B (computed):");
  const bool ok = matrix_compare(C, C_expected, n, n, 1e-9);
  matrix_free(C);
  return ok;
}

int main() {
  std::printf("Stage 0: 4×4 hand-verified matmul\n\n");

  if (!test_hand_computed_4x4()) {
    std::printf("FAIL: result does not match hand-computed reference.\n");
    return EXIT_FAILURE;
  }
  std::printf("OK: matches hand-computed 4×4 reference.\n\n");

  // Timing harness sanity check: enough FLOPs that CLOCK_MONOTONIC shows non-zero elapsed time.
  constexpr std::size_t n = 128;
  double* A = matrix_alloc(n, n);
  double* B = matrix_alloc(n, n);
  double* C = matrix_alloc(n, n);
  if (!A || !B || !C) {
    std::printf("allocation failed\n");
    return EXIT_FAILURE;
  }
  matrix_fill_random(A, n, n, 1);
  matrix_fill_random(B, n, n, 2);

  constexpr int repeats = 5000;
  const std::int64_t ns = measure_ns([&]() {
    double sink = 0.0;
    for (int r = 0; r < repeats; ++r) {
      matmul_naive(A, B, C, n, n, n);
      sink += C[0];  // keep writes to C observable so -O2 does not delete the matmul loop
    }
    volatile double pin = sink;
    (void)pin;
  });
  std::printf("timing demo: %d × %zux%zu matmul took %lld ns total (~%.1f ns per matmul)\n",
              repeats, n, n, static_cast<long long>(ns), static_cast<double>(ns) / repeats);

  matrix_free(A);
  matrix_free(B);
  matrix_free(C);
  return EXIT_SUCCESS;
}
