#include "solver.h"
#include "identity_matrix.h"
#include "rectangular_matrix.h"
#include <cmath>
#include <cstddef>
#include <iostream>
#include <limits>
#include <utility>

namespace {
    class Table {
        public:
            Table(int rows, int columns)
                : width(columns), data(new long double[static_cast<std::size_t>(rows) * columns]) {}
            ~Table() { delete[] data; }
            Table(const Table&) = delete;
            Table& operator=(const Table&) = delete;

            long double* operator[](int row) {
                return data + static_cast<std::size_t>(row) * width;
            }

        private:
            int width;
            long double* data;
    };

    long double tolerance(int rows) {
        return 16 * rows * std::numeric_limits<long double>::epsilon();
    }

    int findPivot(Table& t, int rows, int first, int col) {
        int best = first;
        long double scale = 0;
        for (int i = 0; i < rows; ++i) {
            long double value = std::fabs(t[i][col]);
            if (value > scale) scale = value;
            if (i >= first && value > std::fabs(t[best][col])) best = i;
        }
        return std::fabs(t[best][col]) > tolerance(rows) * scale ? best : -1;
    }

    void swapRows(Table& t, int first, int second, int width) {
        if (first != second) {
            for (int j = 0; j < width; ++j) std::swap(t[first][j], t[second][j]);
        }
    }

    long double determinant(const Matrix& a, const double* b, int replaceColumn) {
        const int n = a.getRows();
        Table t(n, n);
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                t[i][j] = j == replaceColumn ? b[i] : a.getElement(i, j);
            }
        }

        long double det = 1;
        for (int col = 0; col < n; ++col) {
            int pivot = findPivot(t, n, col, col);
            if (pivot < 0) return 0;
            if (pivot != col) det = -det;
            swapRows(t, col, pivot, n);
            det *= t[col][col];
            if (!std::isfinite(det) || det == 0)
                return std::numeric_limits<long double>::quiet_NaN();
            for (int i = col + 1; i < n; ++i) {
                long double factor = t[i][col] / t[col][col];
                for (int j = col + 1; j < n; ++j) t[i][j] -= factor * t[col][j];
            }
        }
        return det;
    }
}

SolveStatus Solver::solve(const Matrix& a, const double* b, int bSize,
                          double* x, int xSize, SolveMethod method) const {
    int rows = a.getRows(), cols = a.getColumns();
    if (!b || !x || rows <= 0 || cols <= 0 || bSize != rows || xSize != cols)
        return SolveStatus::InvalidInput;
    for (int i = 0; i < rows; ++i) {
        if (!std::isfinite(b[i])) return SolveStatus::InvalidInput;
    }

    Table answer(1, cols);
    SolveStatus status;
    switch (method) {
        case SolveMethod::Gauss: status = solveGauss(a, b, answer[0]); break;
        case SolveMethod::Cramer: status = solveCramer(a, b, answer[0]); break;
        default: return SolveStatus::Unsupported;
    }
    if (status != SolveStatus::Unique) return status;
    for (int j = 0; j < cols; ++j) {
        if (!std::isfinite(answer[0][j]) ||
            std::fabs(answer[0][j]) > std::numeric_limits<double>::max())
            return SolveStatus::NumericalFailure;
    }
    for (int j = 0; j < cols; ++j) x[j] = static_cast<double>(answer[0][j]);
    return SolveStatus::Unique;
}

SolveStatus Solver::solveGauss(const Matrix& a, const double* b, long double* x) const {
    const int rows = a.getRows(), cols = a.getColumns();
    const int scale = cols + 1;
    Table t(rows, cols + 2);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) t[i][j] = a.getElement(i, j);
        t[i][cols] = b[i];
        t[i][scale] = std::fabs(b[i]);
    }

    int rank = 0;
    for (int col = 0; col < cols && rank < rows; ++col) {
        int pivot = findPivot(t, rows, rank, col);
        if (pivot < 0) continue;
        swapRows(t, rank, pivot, cols + 2);
        for (int i = rank + 1; i < rows; ++i) {
            long double factor = t[i][col] / t[rank][col];
            t[i][col] = 0;
            for (int j = col + 1; j <= cols; ++j) t[i][j] -= factor * t[rank][j];
            t[i][scale] += std::fabs(factor) * t[rank][scale];
        }
        ++rank;
    }

    for (int i = rank; i < rows; ++i) {
        if (std::fabs(t[i][cols]) > tolerance(rows) * t[i][scale])
            return SolveStatus::NoSolution;
    }
    if (rank < cols) return SolveStatus::InfiniteSolutions;

    for (int i = cols - 1; i >= 0; --i) {
        long double value = t[i][cols];
        for (int j = i + 1; j < cols; ++j) value -= t[i][j] * x[j];
        x[i] = value / t[i][i];
    }
    return SolveStatus::Unique;
}

SolveStatus Solver::solveCramer(const Matrix& a, const double* b, long double* x) const {
    if (a.getRows() != a.getColumns()) return SolveStatus::NotApplicable;
    long double det = determinant(a, b, -1);
    if (!std::isfinite(det)) return SolveStatus::NumericalFailure;
    if (det == 0) return SolveStatus::NotApplicable;
    for (int j = 0; j < a.getColumns(); ++j) x[j] = determinant(a, b, j) / det;
    return SolveStatus::Unique;
}

void demonstrateSolver() {
    const int data[] = {0, 2, 2, 1};
    const int tall[] = {1, 0, 0, 1, 1, 1};
    Matrix square(2, data);
    IdentityMatrix identity(2);
    RectangularMatrix rectangle(3, 2, tall);
    Solver solver;
    const Matrix& base = solver;
    const double b[] = {1, 1.5, 2.5};
    double x[2];

    const Matrix* matrices[] = {&square, &identity, &rectangle};
    const char* names[] = {"Square", "Identity", "Rectangular"};
    for (int i = 0; i < 3; ++i) {
        for (SolveMethod method : {SolveMethod::Gauss, SolveMethod::Cramer}) {
            std::cout << names[i] << (method == SolveMethod::Gauss ? " / Gauss: " : " / Cramer: ");
            SolveStatus status = base.solve(*matrices[i], b, matrices[i]->getRows(), x, 2, method);
            if (status == SolveStatus::Unique) std::cout << x[0] << ' ' << x[1] << '\n';
            else if (status == SolveStatus::NotApplicable) std::cout << "method not applicable\n";
            else std::cout << "no unique result\n";
        }
    }
}
