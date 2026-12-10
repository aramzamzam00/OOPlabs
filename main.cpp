#include <iostream>
#include <memory_resource>
#include <new>
#include <stdexcept>
#include <gtest/gtest.h>

#include "rectangular_matrix.h"
#include "matrix_queue.h"
#include "solver.h"

// Лаба4

int main(int argc, char** argv) {
    try {
        demonstrateRectangularMatrix();
        demonstrateMatrixQueue();
        demonstrateSolver();

        Matrix matrix(2);
        matrix[0][0] = 8;

        try {
            std::cout << matrix.getElement(0, 2) << '\n';
        } catch (const std::out_of_range& error) {
            std::cout << error.what() << '\n';
        }

        try {
            const int divisor = matrix.getElement(0, 1);
            if (divisor == 0) {
                throw std::domain_error("Division by zero");
            }
            std::cout << matrix.getElement(0, 0) / divisor << '\n';
        } catch (const std::domain_error& error) {
            std::cout << error.what() << '\n';
        }

        try {
            (void)std::pmr::null_memory_resource()->allocate(sizeof(int));
        } catch (const std::bad_alloc&) {
            std::cout << "Not enough memory in the demonstration allocator\n";
        }

        std::cout << "Matrix after handling exceptions:\n" << matrix;
    } catch (const std::bad_alloc&) {
        std::cerr << "Not enough memory to continue\n";
        return 1;
    }

    std::cout << "\n--- running tests ---\n\n";
    ::testing::GTEST_FLAG(filter) = "MatrixTestsLab6.*";
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
