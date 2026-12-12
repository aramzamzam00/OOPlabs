#include <iostream>
#include <limits>
#include <new>
#include <stdexcept>
#include <gtest/gtest.h>

#include "rectangular_matrix.h"
#include "matrix_queue.h"
#include "solver.h"

static void demonstrateExceptions() {
    const int data[] = {1, 2, 2, 4};
    Matrix matrix(2, data);
    MatrixQueue queue;
    queue.enqueue(matrix);

    try {
        Matrix invalid(-1);
    } catch (const std::invalid_argument& error) {
        std::cerr << error.what() << '\n';
    }

    try {
        std::cout << matrix.getElement(0, 2) << '\n';
    } catch (const std::out_of_range& error) {
        std::cerr << error.what() << '\n';
    }

    try {
        std::cout << matrix + Matrix(3);
    } catch (const std::invalid_argument& error) {
        std::cerr << error.what() << '\n';
    }

    try {
        queue.removeAt(2);
    } catch (const std::out_of_range& error) {
        std::cerr << error.what() << '\n';
    }

    try {
        throw std::bad_alloc();
    } catch (const std::bad_alloc& error) {
        std::cerr << "Simulated allocation failure: " << error.what() << '\n';
    }

    const double b[] = {3, 6};
    double x[2];
    Cramer cramer;
    const Solver& solver = cramer;
    const SolveStatus status = solver.solve(matrix, b, 2, x, 2);
    if (status == SolveStatus::NotApplicable) {
        std::cout << "Cramer: determinant is zero, division skipped.\n";
    } else if (status == SolveStatus::MemoryFailure) {
        std::cerr << "Cramer: not enough memory\n";
    } else {
        std::cerr << "Cramer: unexpected result for a singular matrix\n";
    }

    try {
        std::cout << matrix.multiplyByNumber(std::numeric_limits<int>::max());
    } catch (const std::overflow_error& error) {
        std::cerr << error.what() << '\n';
    }

    std::cout << "After handling errors, the queued matrix multiplied by 2:\n";
    std::cout << queue.dequeue()->multiplyByNumber(2);
}

int main(int argc, char** argv) {
    try {
        //demonstrateRectangularMatrix();
        //demonstrateMatrixQueue();
        //demonstrateSolver();
        demonstrateExceptions();
    } catch (const std::bad_alloc&) {
        std::cerr << "Not enough memory to continue\n";
        return 1;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }

    std::cout << "\n--- running tests ---\n\n";
    ::testing::GTEST_FLAG(filter) = "MatrixTestsLab6.*";
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
