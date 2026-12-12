#pragma once

class Matrix;

enum class SolveStatus {
    Unique, NoSolution, InfiniteSolutions, NumericalFailure
};

class Solver {
    protected:
        const Matrix& matrix;

    public:
        explicit Solver(const Matrix& matrix);
        Solver(const Matrix&&) = delete;
        virtual ~Solver() = default;
        virtual const char* getName() const;
        virtual SolveStatus solve(const double* b, int bSize,
                                  double* x, int xSize) const = 0;
};

class Gauss : public Solver {
    public:
        using Solver::Solver;
        const char* getName() const override;
        SolveStatus solve(const double* b, int bSize,
                          double* x, int xSize) const override;
};

class Cramer : public Solver {
    public:
        using Solver::Solver;
        const char* getName() const override;
        SolveStatus solve(const double* b, int bSize,
                          double* x, int xSize) const override;
};

void demonstrateSolver();

namespace SolverTest {
    inline int failOnTable = 0;
}