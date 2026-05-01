#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include <random>

/// Row-major matrix: index (i, j) is m[i * cols + j].

inline double* matrix_alloc(std::size_t rows, std::size_t cols) {
  if (rows == 0 || cols == 0) return nullptr;
  void* p = std::malloc(rows * cols * sizeof(double));
  return static_cast<double*>(p);
}

inline void matrix_free(double* m) { std::free(m); }

inline void matrix_fill_random(double* m, std::size_t rows, std::size_t cols,
                               std::uint64_t seed) {
  std::mt19937_64 gen(seed);
  std::uniform_real_distribution<double> dist(-1.0, 1.0);
  for (std::size_t i = 0; i < rows * cols; ++i) m[i] = dist(gen);
}

/// Element-wise |a - b| <= tol.
inline bool matrix_compare(const double* a, const double* b, std::size_t rows,
                           std::size_t cols, double tol) {
  for (std::size_t i = 0; i < rows * cols; ++i) {
    if (std::fabs(a[i] - b[i]) > tol) return false;
  }
  return true;
}

inline void matrix_print(const double* m, std::size_t rows, std::size_t cols,
                         const char* name = nullptr) {
  if (name != nullptr) std::printf("%s\n", name);
  for (std::size_t i = 0; i < rows; ++i) {
    for (std::size_t j = 0; j < cols; ++j)
      std::printf(" %12.6f", m[i * cols + j]);
    std::printf("\n");
  }
}
