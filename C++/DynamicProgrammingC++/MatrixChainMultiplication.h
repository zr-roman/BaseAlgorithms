#pragma once

#include <cstddef>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <vector>

using namespace std;

struct ChainOrder {
    vector<vector<size_t>> arr_m;
    vector<vector<size_t>> arr_s;
};

// p contains the dimensions of a nonempty chain: matrix i is p[i] x p[i + 1].
// Throws overflow_error only if the optimal cost cannot be represented by size_t.
inline shared_ptr<ChainOrder> MatrixChainOrder(const vector<size_t>& p) {
    if (p.size() < 2) throw invalid_argument("At least two dimensions are required");
    for (size_t dimension : p) {
        if (dimension == 0) throw invalid_argument("Matrix dimensions must be positive");
    }

    const size_t count = p.size() - 1;
    auto result = make_shared<ChainOrder>();
    result->arr_m.assign(count, vector<size_t>(count, 0));
    result->arr_s.assign(count, vector<size_t>(count, 0));
    vector<vector<bool>> representable(count, vector<bool>(count, false));
    for (size_t i = 0; i < count; ++i) representable[i][i] = true;
    const size_t max = numeric_limits<size_t>::max();

    for (size_t length = 2; length <= count; ++length) {
        for (size_t i = 0; i <= count - length; ++i) {
            const size_t j = i + length - 1;
            for (size_t k = i; k < j; ++k) {
                if (!representable[i][k] || !representable[k + 1][j]) continue;
                if (p[i] > max / p[k + 1]) continue;
                const size_t product = p[i] * p[k + 1];
                if (product > max / p[j + 1]) continue;
                const size_t multiply = product * p[j + 1];
                const size_t left = result->arr_m[i][k];
                const size_t right = result->arr_m[k + 1][j];
                if (left > max - right || left + right > max - multiply) continue;
                const size_t cost = left + right + multiply;
                if (!representable[i][j] || cost < result->arr_m[i][j]) {
                    result->arr_m[i][j] = cost;
                    result->arr_s[i][j] = k;
                    representable[i][j] = true;
                }
            }
        }
    }
    if (!representable[0][count - 1]) throw overflow_error("Matrix chain cost exceeds size_t");
    return result;
}

inline void PrintMatrixParenthesis(const vector<vector<size_t>>& s, size_t i, size_t j) {
    if (i == j) {
        cout << "A" << i;
    } else {
        cout << "(";
        PrintMatrixParenthesis(s, i, s[i][j]);
        PrintMatrixParenthesis(s, s[i][j] + 1, j);
        cout << ")";
    }
}
