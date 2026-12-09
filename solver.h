#pragma once
#include "matrix.h"

class Solver : public Matrix {
    public:
        SolveStatus solve(const Matrix& a, const double* b, int bSize,
                          double* x, int xSize, SolveMethod method) const override;

    private:
        SolveStatus solveGauss(const Matrix& a, const double* b, long double* x) const;
        SolveStatus solveCramer(const Matrix& a, const double* b, long double* x) const;
};

void demonstrateSolver();