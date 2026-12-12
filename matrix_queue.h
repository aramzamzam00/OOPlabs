#pragma once
#include "matrix.h"
#include "solver.h"
#include <iosfwd>

template<class T>
class QueueBase {
    public:
        QueueBase(const QueueBase&) = delete;
        QueueBase& operator=(const QueueBase&) = delete;

        void enqueue(T& item);
        T* dequeue();
        void insert(int position, T& item);
        T* removeAt(int position);
        int find(const T& item) const;
        int getSize() const;

    protected:
        QueueBase();
        ~QueueBase();

        struct Node {
            T& item;
            Node* prev;
            Node* next;
        };

        Node* first = nullptr;
        int size = 0;

    private:
        Node* nodeAt(int position) const;
};

template<class T = Matrix>
class MatrixQueue : public QueueBase<T> {
    public:
        MatrixQueue();
        template<class U>
        friend std::ostream& operator<<(std::ostream& out, const MatrixQueue<U>& queue);
        template<class U>
        friend std::istream& operator>>(std::istream& in, MatrixQueue<U>& queue);
};

template<>
class MatrixQueue<Solver> : public QueueBase<Solver> {
    public:
        MatrixQueue();
        SolveStatus solveNext(const double* b, int bSize, double* x, int xSize);
        friend std::ostream& operator<<(std::ostream& out, const MatrixQueue<Solver>& queue);
};

template<class T>
std::ostream& operator<<(std::ostream& out, const MatrixQueue<T>& queue);

template<class T>
std::istream& operator>>(std::istream& in, MatrixQueue<T>& queue);

std::ostream& operator<<(std::ostream& out, const MatrixQueue<Solver>& queue);

template<class T, int N>
void enqueueAll(MatrixQueue<T>& queue, T (&items)[N]);

void demonstrateMatrixQueue();