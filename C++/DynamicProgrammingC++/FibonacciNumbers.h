#pragma once

#include <array>
#include <cstdint>
#include <stdexcept>

// One-based sequence: Fib(1) = 0, Fib(2) = 1. Results fit in int32_t for 1 <= n <= 47.
namespace fibonacci_detail {
inline void Validate(int n) {
    if (n < 1) {
        throw std::invalid_argument("Fibonacci index must be positive");
    }
    if (n > 47) {
        throw std::overflow_error("Fibonacci result does not fit in int32_t");
    }
}

inline std::int32_t Naive(int n) {
    if (n <= 2) return n - 1;
    return Naive(n - 1) + Naive(n - 2);
}

inline std::int32_t Memoized(int n, std::array<std::int32_t, 48>& cache) {
    if (n <= 2) return n - 1;
    auto& value = cache[static_cast<std::size_t>(n)];
    if (value == 0) value = Memoized(n - 1, cache) + Memoized(n - 2, cache);
    return value;
}
}

// Exponential time; intended for demonstrating naive recursion on small inputs.
inline std::int32_t FibNaive(int n) {
    fibonacci_detail::Validate(n);
    return fibonacci_detail::Naive(n);
}

inline std::int32_t FibMemoizedRecursive(int n) {
    fibonacci_detail::Validate(n);
    std::array<std::int32_t, 48> cache{};
    return fibonacci_detail::Memoized(n, cache);
}

inline std::int32_t FibMemoizedIterative(int n) {
    fibonacci_detail::Validate(n);
    if (n <= 2) return n - 1;
    std::int32_t previous = 0;
    std::int32_t current = 1;
    for (int i = 3; i <= n; ++i) {
        const auto next = previous + current;
        previous = current;
        current = next;
    }
    return current;
}
