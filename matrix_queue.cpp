#include "matrix_queue.h"
#include "identity_matrix.h"
#include "rectangular_matrix.h"
#include "solver.h"
#include <iostream>

void demonstrateMatrixQueue() {
    const int data[] = {1, 1, 1, -1};
    const int tall[] = {1, 0, 0, 1, 1, 1};
    Matrix square(2, data);
    IdentityMatrix identity(2);
    RectangularMatrix rectangle(3, 2, tall);

    MatrixQueue<Matrix> matrices;
    matrices.enqueue(square);
    matrices.enqueue(identity);
    matrices.enqueue(rectangle);
    std::cout << "Matrices:\n" << matrices;

    Gauss gauss(square);
    Cramer cramer(identity);
    Gauss gaussRect(rectangle);

    MatrixQueue<Solver> queue;
    queue.enqueue(gauss);
    queue.enqueue(cramer);
    queue.enqueue(gaussRect);

    const double b[] = {5, 1, 6};
    double x[2];
    std::cout << "Solvers:\n";
    while (Solver* solver = queue.dequeue()) {
        if (solver == &gauss) std::cout << "Gauss / square: ";
        if (solver == &cramer) std::cout << "Cramer / identity: ";
        if (solver == &gaussRect) std::cout << "Gauss / rectangle: ";

        int bSize = solver == &gaussRect ? 3 : 2;
        if (solver->solve(b, bSize, x, 2) == SolveStatus::Unique) {
            std::cout << x[0] << ' ' << x[1] << '\n';
        } else {
            std::cout << "No unique result\n";
        }
    }
}
