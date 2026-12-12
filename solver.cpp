#include "solver.h"
#include "matrix.h"
#include "identity_matrix.h"
#include "rectangular_matrix.h"
#include <cmath>
#include <cstddef>
#include <iostream>
#include <limits>
#include <new>
#include <stdexcept>
#include <utility>

namespace {
    class Table {
        public:
            Table(int rows, int columns) : width(columns) {
                if (SolverTest::failOnTable > 0 && --SolverTest::failOnTable == 0) {
                    throw std::bad_alloc();
                }
                data = new long double[static_cast<std::size_t>(rows) * columns];
            }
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
                for (int j = col + 1; j < n; ++j) {
                    t[i][j] -= factor * t[col][j];
                    if (!std::isfinite(t[i][j])) return std::numeric_limits<long double>::quiet_NaN();
                }
            }
        }
        return det;
    }

    void checkInput(const Matrix& a, const double* b, int bSize, const double* x, int xSize) {
        if (!b || !x || a.getRows() <= 0 || a.getColumns() <= 0 ||
            a.getRows() > a.getDimension() || a.getColumns() > a.getDimension() ||
            bSize != a.getRows() || xSize != a.getColumns()) {
            throw std::invalid_argument("Invalid system parameters");
        }
        for (int i = 0; i < bSize; ++i) {
            if (!std::isfinite(b[i])) {
                throw std::invalid_argument("Right-hand side must be finite");
            }
        }
    }

    SolveStatus storeSolution(const long double* answer, double* x, int size) {
        for (int i = 0; i < size; ++i) {
            if (!std::isfinite(answer[i]) || std::fabs(answer[i]) > std::numeric_limits<double>::max())
                return SolveStatus::NumericalFailure;
        }
        for (int i = 0; i < size; ++i) x[i] = static_cast<double>(answer[i]);
        return SolveStatus::Unique;
    }
}

Solver::Solver(const Matrix& matrix) : matrix(matrix) {
}

const char* Solver::getName() const {
    return "Solver";
}

const char* Gauss::getName() const {
    return "Gauss";
}

const char* Cramer::getName() const {
    return "Cramer";
}

void demonstrateSolver() {
    const int data[] = {0, 2, 2, 1};
    const int tall[] = {1, 0, 0, 1, 1, 1};
    Matrix square(2, data);
    IdentityMatrix identity(2);
    RectangularMatrix rectangle(3, 2, tall);
    const double b[] = {1, 1.5, 2.5};
    double x[2];

    const Matrix* matrices[] = {&square, &identity, &rectangle};
    const char* names[] = {"Square", "Identity", "Rectangular"};
    for (int i = 0; i < 3; ++i) {
        Gauss gauss(*matrices[i]);
        Cramer cramer(*matrices[i]);
        const Solver* solvers[] = {&gauss, &cramer};
        for (int j = 0; j < 2; ++j) {
            const Solver& solver = *solvers[j];
            std::cout << names[i] << " / " << solver.getName() << ": ";
            try {
                SolveStatus status = solver.solve(b, matrices[i]->getRows(), x, 2);
                if (status == SolveStatus::Unique) std::cout << x[0] << ' ' << x[1] << '\n';
                else if (status == SolveStatus::NumericalFailure) std::cerr << "Numerical error\n";
                else std::cout << "no unique result\n";
            } catch (const std::bad_alloc&) {
                std::cerr << "Not enough memory to solve the system\n";
            } catch (const std::exception& error) {
                std::cerr << error.what() << '\n';
            }
        }
    }
}

// Лаба4

SolveStatus Gauss::solve(const double* b, int bSize, double* x, int xSize) const {
    const Matrix& a = matrix;
    checkInput(a, b, bSize, x, xSize);
    const int rows = a.getRows(), cols = a.getColumns();
    try {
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
                for (int j = col + 1; j <= cols; ++j) {
                    t[i][j] -= factor * t[rank][j];
                    if (!std::isfinite(t[i][j])) return SolveStatus::NumericalFailure;
                }
                t[i][scale] += std::fabs(factor) * t[rank][scale];
                if (!std::isfinite(t[i][scale])) return SolveStatus::NumericalFailure;
            }
            ++rank;
        }

        for (int i = rank; i < rows; ++i) {
            if (std::fabs(t[i][cols]) > tolerance(rows) * t[i][scale])
                return SolveStatus::NoSolution;
        }
        if (rank < cols) return SolveStatus::InfiniteSolutions;

        Table answer(1, cols);
        for (int i = cols - 1; i >= 0; --i) {
            long double value = t[i][cols];
            for (int j = i + 1; j < cols; ++j) value -= t[i][j] * answer[0][j];
            if (t[i][i] == 0 || !std::isfinite(value)) return SolveStatus::NumericalFailure;
            answer[0][i] = value / t[i][i];
            if (!std::isfinite(answer[0][i])) return SolveStatus::NumericalFailure;
        }
        return storeSolution(answer[0], x, cols);
    } catch (const std::bad_alloc&) {
        throw;
    }
}

SolveStatus Cramer::solve(const double* b, int bSize, double* x, int xSize) const {
    const Matrix& a = matrix;
    checkInput(a, b, bSize, x, xSize);
    if (a.getRows() != a.getColumns()) {
        throw std::domain_error("Cramer: square matrix required");
    }
    try {
        long double det = determinant(a, b, -1);
        if (!std::isfinite(det)) return SolveStatus::NumericalFailure;
        if (det == 0) {
            throw std::domain_error("Cramer: determinant is zero, division skipped");
        }
        Table answer(1, xSize);
        for (int j = 0; j < xSize; ++j) {
            const long double numerator = determinant(a, b, j);
            if (!std::isfinite(numerator)) return SolveStatus::NumericalFailure;
            answer[0][j] = numerator / det;
            if (!std::isfinite(answer[0][j])) return SolveStatus::NumericalFailure;
        }
        return storeSolution(answer[0], x, xSize);
    } catch (const std::bad_alloc&) {
        throw;
    }
}