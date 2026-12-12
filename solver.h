#pragma once
class Matrix;
enum class SolveStatus {
    Unique, NoSolution, InfiniteSolutions, NotApplicable,
    InvalidInput, NumericalFailure, MemoryFailure
};

class Solver {
    public:
        virtual ~Solver() = default;
        virtual SolveStatus solve(const Matrix& a, const double* b, int bSize,
                                  double* x, int xSize) const = 0;
};

class Gauss : public Solver {
    public:
        SolveStatus solve(const Matrix& a, const double* b, int bSize,
                          double* x, int xSize) const override;
};

class Cramer : public Solver {
    public:
        SolveStatus solve(const Matrix& a, const double* b, int bSize,
                          double* x, int xSize) const override;
};

void demonstrateSolver();