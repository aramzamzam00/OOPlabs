#include "matrix_queue.h"
#include "identity_matrix.h"
#include "rectangular_matrix.h"
#include "solver.h"
#include <iostream>
#include <stdexcept>

template<class T>
QueueBase<T>::QueueBase() = default;

template<class T>
QueueBase<T>::~QueueBase() {
    while (first) {
        dequeue();
    }
}

template<class T>
int QueueBase<T>::getSize() const {
    return size;
}

template<class T>
typename QueueBase<T>::Node* QueueBase<T>::nodeAt(int position) const {
    if (position < 1 || position > size) {
        throw std::out_of_range("Invalid queue position");
    }
    Node* current = first;
    for (int i = 1; i < position; ++i) {
        current = current->next;
    }
    return current;
}

template<class T>
void QueueBase<T>::enqueue(T& item) {
    insert(size + 1, item);
}

template<class T>
void QueueBase<T>::insert(int position, T& item) {
    if (position < 1 || position > size + 1) {
        throw std::out_of_range("Invalid queue position");
    }

    Node* next = position == size + 1 ? first : nodeAt(position);
    Node* node = new Node{item, nullptr, nullptr};
    if (next) {
        node->prev = next->prev;
        node->next = next;
        next->prev->next = node;
        next->prev = node;
    } else {
        node->prev = node;
        node->next = node;
    }
    if (position == 1) {
        first = node;
    }
    ++size;
}

template<class T>
T* QueueBase<T>::dequeue() {
    return first ? removeAt(1) : nullptr;
}

template<class T>
T* QueueBase<T>::removeAt(int position) {
    Node* node = nodeAt(position);
    T* item = &node->item;
    if (size == 1) {
        first = nullptr;
    } else {
        node->prev->next = node->next;
        node->next->prev = node->prev;
        if (node == first) {
            first = node->next;
        }
    }
    delete node;
    --size;
    return item;
}

template<class T>
int QueueBase<T>::find(const T& item) const {
    Node* current = first;
    for (int i = 1; i <= size; ++i) {
        if (&current->item == &item) {
            return i;
        }
        current = current->next;
    }
    return 0;
}

template<class T>
MatrixQueue<T>::MatrixQueue() = default;

template<class T>
std::ostream& operator<<(std::ostream& out, const MatrixQueue<T>& queue) {
    const typename MatrixQueue<T>::Node* current = queue.first;
    for (int i = 1; i <= queue.size && out; ++i) {
        out << i << ". " << current->item;
        current = current->next;
    }
    return out;
}

template<class T>
std::istream& operator>>(std::istream& in, MatrixQueue<T>& queue) {
    typename MatrixQueue<T>::Node* current = queue.first;
    for (int i = 1; i <= queue.size; ++i) {
        int number;
        char dot;
        if (!(in >> number >> dot) || number != i || dot != '.') {
            in.setstate(std::ios::failbit);
            break;
        }
        if (!(in >> current->item)) {
            break;
        }
        current = current->next;
    }
    return in;
}

template<class T, int N>
void enqueueAll(MatrixQueue<T>& queue, T (&items)[N]) {
    for (int i = 0; i < N; ++i) {
        queue.enqueue(items[i]);
    }
}

MatrixQueue<Solver>::MatrixQueue() = default;

SolveStatus MatrixQueue<Solver>::solveNext(const double* b, int bSize, double* x, int xSize) {
    if (!first) {
        throw std::out_of_range("Solver queue is empty");
    }

    SolveStatus status = first->item.solve(b, bSize, x, xSize);
    dequeue();
    return status;
}

std::ostream& operator<<(std::ostream& out, const MatrixQueue<Solver>& queue) {
    const MatrixQueue<Solver>::Node* current = queue.first;
    for (int i = 1; i <= queue.size && out; ++i) {
        out << i << ". " << current->item.getName() << '\n';
        current = current->next;
    }
    return out;
}

template class QueueBase<Matrix>;
template class QueueBase<Solver>;
template class QueueBase<int>;

template class MatrixQueue<Matrix>;
template class MatrixQueue<int>;

template std::ostream& operator<<(std::ostream&, const MatrixQueue<Matrix>&);
template std::istream& operator>>(std::istream&, MatrixQueue<Matrix>&);
template std::ostream& operator<<(std::ostream&, const MatrixQueue<int>&);
template std::istream& operator>>(std::istream&, MatrixQueue<int>&);

template void enqueueAll<int, 3>(MatrixQueue<int>&, int (&)[3]);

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

    std::cout << "Solvers:\n" << queue;

    const double b[] = {5, 1, 6};
    const int sizes[] = {2, 2, 3};
    double x[2];
    for (int i = 0; i < 3; ++i) {
        std::cout << "Solution " << i + 1 << ": ";
        if (queue.solveNext(b, sizes[i], x, 2) == SolveStatus::Unique) {
            std::cout << x[0] << ' ' << x[1] << '\n';
        } else {
            std::cout << "No unique result\n";
        }
    }
}
