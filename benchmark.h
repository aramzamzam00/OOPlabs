#pragma once

#include "matrix.h"
#include <cstddef>
#include <vector>

struct MatrixHash {
    std::size_t operator()(const Matrix& matrix) const;
};

std::vector<Matrix> makeMatrices(const std::vector<int>& numbers);
void runBenchmark();
