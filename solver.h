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

enum class SolveMethod { Gauss, Cramer };

template<SolveMethod method>
class MatrixSolver;

template<>
class MatrixSolver<SolveMethod::Gauss> : public Solver {
    public:
        SolveStatus solve(const Matrix& a, const double* b, int bSize,
                          double* x, int xSize) const override;
};

template<>
class MatrixSolver<SolveMethod::Cramer> : public Solver {
    public:
        SolveStatus solve(const Matrix& a, const double* b, int bSize,
                          double* x, int xSize) const override;
};

using Gauss = MatrixSolver<SolveMethod::Gauss>;
using Cramer = MatrixSolver<SolveMethod::Cramer>;

void demonstrateSolver();