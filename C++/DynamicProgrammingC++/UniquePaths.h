#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

// Counts paths moving right or down; non-positive dimensions have no paths.
// Throws std::overflow_error if the result exceeds uint64_t.
inline std::uint64_t UniquePaths(int rows, int columns) {
    if (rows <= 0 || columns <= 0) return 0;
    const int width = std::min(rows, columns);
    const int height = std::max(rows, columns);
    if (width == 1) return 1;

    std::vector<std::uint64_t> paths(static_cast<std::size_t>(width), 1);
    for (int row = 1; row < height; ++row) {
        for (int column = 1; column < width; ++column) {
            const auto index = static_cast<std::size_t>(column);
            if (paths[index] > std::numeric_limits<std::uint64_t>::max() - paths[index - 1]) {
                throw std::overflow_error("Unique path count exceeds uint64_t");
            }
            paths[index] += paths[index - 1];
        }
    }
    return paths.back();
}
