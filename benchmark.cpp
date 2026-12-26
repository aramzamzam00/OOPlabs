#include "benchmark.h"
#include "matrix.h"
#include "operations.h"

#include <algorithm>
#include <chrono>
#include <fstream>
#include <functional>
#include <iostream>
#include <random>
#include <set>
#include <stack>
#include <stdexcept>
#include <unordered_set>
#include <vector>

using Clock = std::chrono::steady_clock;

static constexpr int repeats = 7;
static constexpr int queryCount = 32;

std::size_t MatrixHash::operator()(const Matrix& matrix) const {
    const int rows = matrix.getRows();
    const int columns = matrix.getColumns();
    // Учитываем размеры и порядок элементов. В опыте элементы лежат в диапазоне 0..99.
    std::size_t hash = rows;
    hash = hash * 101 + columns;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            hash = hash * 101 + matrix.getElement(i, j);
        }
    }
    return hash;
}

static long long elapsed(Clock::time_point start) {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(
        Clock::now() - start
    ).count();
}

std::vector<Matrix> makeMatrices(const std::vector<int>& numbers) {
    std::vector<Matrix> matrices;
    matrices.reserve(numbers.size());
    for (int value : numbers) {
        // Четыре пары цифр в порядке от старшей к младшей.
        const int parts[] = {
            value / 1000000, value / 10000 % 100,
            value / 100 % 100, value % 100
        };
        matrices.emplace_back(2, parts);
    }
    return matrices;
}

static void saveSeries(std::ostream& out, int n, const char* type,
                       const char* container, const char* operation,
                       int count, std::vector<long long>& times, int found = -1) {
    // Сохраняем исходную последовательность до сортировки времен.
    for (int i = 0; i <= repeats; ++i) {
        out << n << ';' << type << ';' << container << ';' << operation << ';';
        if (found >= 0) {
            out << ';' << count << ';' << found << ';';
        } else {
            out << count << ";;;";
        }

        if (i < repeats) {
            out << i + 1 << ';' << times[i] << '\n';
        } else {
            std::sort(times.begin(), times.end());
            out << "median;" << times[repeats / 2] << '\n';
        }
    }
}

template<class T>
static long long searchStack(const std::stack<T>& items,
                             const std::vector<T>& queries, int& found) {
    long long total = 0;
    found = 0;
    for (const T& key : queries) {
        std::stack<T> copy = items;
        const auto start = Clock::now();
        const bool present = findInStack(copy, key);
        total += elapsed(start);
        if (present) {
            ++found;
        }
    }
    if (found != queryCount / 2) {
        throw std::logic_error("Неверный результат поиска в стеке");
    }
    return total;
}

template<class Set, class T>
static long long searchMultiset(const Set& items,
                                const std::vector<T>& queries, int& found) {
    found = 0;
    const auto start = Clock::now();
    for (const T& key : queries) {
        if (items.find(key) != items.end()) {
            ++found;
        }
    }
    const long long total = elapsed(start);
    if (found != queryCount / 2) {
        throw std::logic_error("Неверный результат поиска во множестве");
    }
    return total;
}

template<class T>
static void checkOrder(std::stack<T>& sorted, const std::multiset<T>& items) {
    for (auto it = items.begin(); it != items.end(); ++it) {
        if (sorted.empty() || sorted.top() != *it) {
            throw std::logic_error("Нарушен порядок элементов стека");
        }
        sorted.pop();
    }
    if (!sorted.empty()) {
        throw std::logic_error("В стеке остались лишние элементы");
    }
}

// Для обоих множеств выполняем одинаковые операции в одном порядке.
template<class Set, class T>
static void measureMultiset(std::ostream& out, const char* type, const char* container,
                            const std::vector<T>& data, const std::vector<T>& queries) {
    std::vector<long long> setAdd, setDelete, setFind;
    int setHits = 0;

    for (int trial = 0; trial < repeats; ++trial) {
        // Новый контейнер для каждого повтора. Хеш-таблица растет при вставке.
        Set items;
        auto start = Clock::now();
        for (const T& value : data) {
            items.insert(value);
        }
        setAdd.push_back(elapsed(start));
        if (items.size() != data.size()) {
            throw std::logic_error("Неверное количество элементов множества");
        }

        setFind.push_back(searchMultiset(items, queries, setHits));

        start = Clock::now();
        removeMultiset(items);
        setDelete.push_back(elapsed(start));
        if (!items.empty()) {
            throw std::logic_error("Удалены не все элементы множества");
        }
    }

    const int n = static_cast<int>(data.size());
    saveSeries(out, n, type, container, "insert", n, setAdd);
    saveSeries(out, n, type, container, "erase", n, setDelete);
    saveSeries(out, n, type, container, "find", queryCount, setFind, setHits);
}

template<class T>
static void measureStack(std::ostream& out, const char* type,
                         const std::vector<T>& data, const std::vector<T>& queries) {
    std::vector<long long> stackAdd, stackDelete, stackFind, stackSort;
    int stackHits = 0;

    // Один эталон на все повторы. Создание эталона не измеряется.
    const std::multiset<T> reference(data.begin(), data.end());
    for (int trial = 0; trial < repeats; ++trial) {
        std::stack<T> stack;
        auto start = Clock::now();
        for (const T& value : data) {
            stack.push(value);
        }
        stackAdd.push_back(elapsed(start));
        if (stack.size() != data.size()) {
            throw std::logic_error("Неверное количество элементов стека");
        }

        stackFind.push_back(searchStack(stack, queries, stackHits));

        std::stack<T> sorted = stack;
        start = Clock::now();
        sortStack(sorted);
        stackSort.push_back(elapsed(start));
        checkOrder(sorted, reference);

        start = Clock::now();
        removeStack(stack);
        stackDelete.push_back(elapsed(start));
        if (!stack.empty()) {
            throw std::logic_error("Удалены не все элементы стека");
        }
    }

    const int n = static_cast<int>(data.size());
    saveSeries(out, n, type, "stack", "push", n, stackAdd);
    saveSeries(out, n, type, "stack", "pop", n, stackDelete);
    saveSeries(out, n, type, "stack", "find", queryCount, stackFind, stackHits);
    saveSeries(out, n, type, "stack", "sort", 1, stackSort);
}

template<class T, class Hash = std::hash<T>>
static void measure(std::ostream& out, const char* type,
                    const std::vector<T>& data, const std::vector<T>& queries) {
    measureStack(out, type, data, queries);
    measureMultiset<std::multiset<T>>(out, type, "multiset", data, queries);
    measureMultiset<std::unordered_multiset<T, Hash>>(
        out, type, "unordered_multiset", data, queries
    );
}

void runBenchmark() {
    std::ofstream out("results.csv");
    if (!out) {
        throw std::runtime_error("Не удалось открыть results.csv для записи");
    }
    out << "n;type;container;operation;operations;queries;found;trial;total_ns\n";

    const int sizes[] = {
        100000, 200000, 300000, 400000, 500000,
        600000, 700000, 800000, 900000, 1000000
    };
    std::mt19937 generator(804);
    std::uniform_int_distribution<int> value(0, 999999);
    std::cout << "Стек и два множества с дубликатами. Повторов: " << repeats
              << ", запросов за повтор: " << queryCount << '\n';

    for (int n : sizes) {
        std::vector<int> numbers(n);
        for (int& number : numbers) {
            number = 2 * value(generator);
        }

        numbers[1] = numbers[0]; // Гарантируем хотя бы один повтор.

        // Четные ключи берем из данных. Нечетных в контейнерах нет.
        std::vector<int> queries;
        for (int i = 0; i < queryCount / 2; ++i) {
            const int key = numbers[i * n / (queryCount / 2)];
            queries.push_back(key);
            queries.push_back(key + 1);
        }

        std::cout << "Размер " << n << ". Целые числа..." << std::endl;
        measure(out, "int", numbers, queries);
        std::cout << "Размер " << n << ". Матрицы 2 x 2..." << std::endl;
        measure<Matrix, MatrixHash>(out, "Matrix", makeMatrices(numbers), makeMatrices(queries));
        out.flush();
        if (!out) {
            throw std::runtime_error("Ошибка записи results.csv");
        }
    }
    out.close();
    if (!out) {
        throw std::runtime_error("Ошибка закрытия results.csv");
    }
    std::cout << "Результаты и медианы сохранены в results.csv\n";
}
