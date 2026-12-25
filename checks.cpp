#include "matrix.h"
#include "operations.h"

#include <exception>
#include <iostream>
#include <set>
#include <stack>
#include <stdexcept>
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
        checkMatrices();
        std::cout << "Проверки Matrix пройдены.\n";
    } catch (const std::exception& error) {
        std::cerr << "Ошибка проверки: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
