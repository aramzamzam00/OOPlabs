#pragma once
#include "matrix.h"
#include <iostream>
#include <stdexcept>

template<class T = Matrix>
class MatrixQueue {
    public:
        MatrixQueue() = default;
        ~MatrixQueue();
        MatrixQueue(const MatrixQueue&) = delete;
        MatrixQueue& operator=(const MatrixQueue&) = delete;

        void enqueue(T& item);
        T* dequeue();
        void insert(int position, T& item);
        T* removeAt(int position);
        int find(const T& item) const;
        int getSize() const;
        template<class U>
        friend std::ostream& operator<<(std::ostream& out, const MatrixQueue<U>& queue);
        template<class U>
        friend std::istream& operator>>(std::istream& in, MatrixQueue<U>& queue);

    private:
        struct Node {
            T& item;
            Node* prev;
            Node* next;
        };

        Node* first = nullptr;
        int size = 0;
        Node* nodeAt(int position) const;
};

template<class T>
MatrixQueue<T>::~MatrixQueue() {
    while (first) {
        dequeue();
    }
}

template<class T>
int MatrixQueue<T>::getSize() const {
    return size;
}

template<class T>
typename MatrixQueue<T>::Node* MatrixQueue<T>::nodeAt(int position) const {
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
void MatrixQueue<T>::enqueue(T& item) {
    insert(size + 1, item);
}

template<class T>
void MatrixQueue<T>::insert(int position, T& item) {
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
T* MatrixQueue<T>::dequeue() {
    return first ? removeAt(1) : nullptr;
}

template<class T>
T* MatrixQueue<T>::removeAt(int position) {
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
int MatrixQueue<T>::find(const T& item) const {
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

void demonstrateMatrixQueue();