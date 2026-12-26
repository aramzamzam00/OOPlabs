#include "benchmark.h"
#include "matrix.h"
#include "operations.h"

#include <exception>
#include <iostream>
#include <set>
#include <stack>
#include <stdexcept>
#include <unordered_set>
#include <utility>
#include <vector>

static void check(bool condition, const char* message) {
    if (!condition) {
        throw std::logic_error(message);
    }
}

template<class T>
static void checkContainers(const T& low, const T& high, const T& missing) {
    std::stack<T> stack;
    std::multiset<T> items;
    sortStack(stack);
    removeStack(stack);
    removeMultiset(items);
    check(stack.empty() && !findInStack(stack, low), "Поиск в пустом стеке");
    check(items.empty() && items.find(low) == items.end(), "Пустое множество");

    const std::vector<T> data = {high, low, low, high, low};
    for (const T& value : data) {
        stack.push(value);
        items.insert(value);
    }
    check(stack.size() == data.size() && items.size() == data.size(), "Добавление");
    check(items.count(low) == 3 && items.count(high) == 2, "Дубликаты");

    std::stack<T> copy = stack;
    for (auto it = data.rbegin(); it != data.rend(); ++it) {
        check(!copy.empty() && copy.top() == *it, "Нарушен порядок LIFO");
        copy.pop();
    }

    copy = stack;
    check(findInStack(copy, low) && copy.size() == 5, "Поиск на вершине");
    copy = stack;
    check(findInStack(copy, high) && copy.size() == 4, "Поиск в глубине");
    copy = stack;
    check(!findInStack(copy, missing) && copy.empty(), "Отсутствующий ключ");
    check(stack.size() == 5 && stack.top() == low, "Исходный стек изменился");
    check(items.find(high) != items.end() && items.find(missing) == items.end(),
          "Поиск во множестве");

    sortStack(stack);
    const std::vector<T> expected = {low, low, low, high, high};
    auto it = items.begin();
    for (const T& value : expected) {
        check(!stack.empty() && stack.top() == value, "Сортировка стека");
        check(it != items.end() && *it == value, "Порядок множества");
        stack.pop();
        ++it;
    }
    check(stack.empty() && it == items.end(), "Лишние элементы");
    items.erase(items.begin());
    check(items.count(low) == 2 && items.size() == 4, "Удаление одного повтора");

    stack.push(high);
    sortStack(stack);
    check(stack.size() == 1 && stack.top() == high, "Один элемент");
    stack.push(low);
    removeStack(stack);
    removeMultiset(items);
    check(stack.empty() && items.empty(), "Массовое удаление");
}

static void checkUnorderedMultiset() {
    std::unordered_multiset<int> hashed;
    std::multiset<int> ordered;
    std::stack<int> stack;
    removeMultiset(hashed);
    check(hashed.empty() && hashed.find(0) == hashed.end(), "Пустая хеш-таблица");

    const std::vector<int> data = {0, 4, 4, 1999998, 0, 4, 52};
    for (int value : data) {
        stack.push(value);
        ordered.insert(value);
        hashed.insert(value);
        check(hashed.size() == ordered.size() && hashed.size() == stack.size(),
              "Количество элементов после вставки");
    }
    for (int key : data) {
        check(hashed.count(key) == ordered.count(key), "Число повторов в хеш-таблице");
        check(hashed.find(key) != hashed.end(), "Поиск четного ключа");
        check(hashed.find(key + 1) == hashed.end(), "Поиск отсутствующего ключа");
    }
    auto it = hashed.find(4);
    check(it != hashed.end() && hashed.count(4) == 3, "Три одинаковых ключа");
    hashed.erase(it);
    check(hashed.count(4) == 2 && hashed.size() == data.size() - 1,
          "Удаление одного повтора по итератору");
    removeMultiset(hashed);
    check(hashed.empty(), "Удаление всех элементов хеш-таблицы");
}

static void checkUnorderedMatrices() {
    std::unordered_multiset<Matrix, MatrixHash> items;
    const auto data = makeMatrices({0, 4, 4, 1999998, 0, 4, 52});
    const auto keys = makeMatrices({4, 5, 1999998, 1999999});
    check(items.find(keys[0]) == items.end(), "Поиск в пустой таблице матриц");
    const MatrixHash hash;
    check(hash(data[1]) == hash(keys[0]), "Хеши одинаковых матриц");
    for (const Matrix& value : data) {
        items.insert(value);
    }
    const std::multiset<Matrix> ordered(data.begin(), data.end());
    check(items.size() == data.size(), "Число матриц в хеш-таблице");
    for (const Matrix& value : data) {
        check(items.count(value) == ordered.count(value), "Дубликаты матриц");
    }
    check(items.find(keys[2]) != items.end() && items.find(keys[3]) == items.end(),
          "Поиск на границе диапазона");
    check(items.find(keys[1]) == items.end(), "Отсутствующая матрица");
    auto it = items.find(keys[0]);
    check(it != items.end() && items.count(keys[0]) == 3, "Поиск по копии матрицы");
    items.erase(it);
    check(items.count(keys[0]) == 2 && items.size() == data.size() - 1,
          "Удаление одной одинаковой матрицы");
    removeMultiset(items);
    check(items.empty(), "Удаление всех матриц из хеш-таблицы");
}

static void checkConversion() {
    const std::vector<int> keys = {0, 2, 98, 100, 9998, 10000, 999998,
                                   1000000, 1999998, 1999999, 1999998};
    const std::vector<Matrix> matrices = makeMatrices(keys);
    check(matrices.size() == keys.size(), "Число матриц");
    for (std::size_t i = 0; i < keys.size(); ++i) {
        const Matrix& m = matrices[i];
        check(m.getDimension() == 2, "Размер матрицы");
        const int restored = m[0][0] * 1000000 + m[0][1] * 10000
                           + m[1][0] * 100 + m[1][1];
        check(restored == keys[i], "Обратное преобразование ключа");
        for (std::size_t j = 0; j < keys.size(); ++j) {
            check((m == matrices[j]) == (keys[i] == keys[j]), "Равенство ключей");
            check((m < matrices[j]) == (keys[i] < keys[j]), "Порядок ключей");
        }
    }
}

static void checkMatrices() {
    const int data[] = {1, 2, 3, 4};
    Matrix a(2, data);
    Matrix b = a;
    check(a == b && !(a < b) && !(b < a), "Равные матрицы");
    b[1][1] = 5;
    check(a[1][1] == 4 && a != b && a < b && !(b < a), "Копия и последний элемент");
    Matrix c = a;
    c[0][1] = 3;
    c[1][0] = -1;
    check(b < c && a < c, "Лексикографическое сравнение");
    Matrix small(1);
    small[0][0] = 100;
    check(Matrix() < small && small < a && !(a < small), "Порядок матриц");
    Matrix moved(std::move(b));
    check(moved[1][1] == 5 && b.getDimension() == 0, "Перемещение");
    checkContainers(a, moved, c);
}

int main() {
    try {
        checkContainers(-1, 3, 0);
        std::cout << "Проверки int пройдены.\n";
        checkUnorderedMultiset();
        std::cout << "Проверки unordered_multiset пройдены.\n";
        checkConversion();
        checkMatrices();
        std::cout << "Проверки Matrix пройдены.\n";
        checkUnorderedMatrices();
        std::cout << "Проверки unordered_multiset<Matrix> пройдены.\n";
    } catch (const std::exception& error) {
        std::cerr << "Ошибка проверки: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
