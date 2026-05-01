#pragma once

#include <ctime>
#include <cstdint>
#include <utility>

/// High-resolution elapsed time using POSIX `clock_gettime(CLOCK_MONOTONIC, ...)`.
/// Returns nanoseconds for one call to `f` (or `f(args...)`).
///
/// Note: This measures wall-clock time for that invocation, not CPU cycles.
/// For micro-benchmarks, use a loop inside `f` and divide, or use `perf` / Instruments.

template <typename F, typename... Args>
std::int64_t measure_ns(F&& f, Args&&... args) {
  struct timespec t0 {};
  struct timespec t1 {};
  clock_gettime(CLOCK_MONOTONIC, &t0);
  if constexpr (sizeof...(Args) == 0) {
    std::forward<F>(f)();
  } else {
    std::forward<F>(f)(std::forward<Args>(args)...);
  }
  clock_gettime(CLOCK_MONOTONIC, &t1);
  const auto sec = static_cast<std::int64_t>(t1.tv_sec - t0.tv_sec);
  const auto nsec = static_cast<std::int64_t>(t1.tv_nsec - t0.tv_nsec);
  return sec * INT64_C(1000000000) + nsec;
}
