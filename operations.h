#pragma once

#include <algorithm>
#include <set>
#include <stack>
#include <utility>
#include <vector>

// Для каждого запроса вызывающая функция заранее готовит отдельную копию.
template<class T>
bool findInStack(std::stack<T>& copy, const T& key) {
    while (!copy.empty()) {
        if (copy.top() == key) {
            return true;
        }
        copy.pop();
    }
    return false;
}

template<class T>
void sortStack(std::stack<T>& items) {
    std::vector<T> values;
    values.reserve(items.size());
    while (!items.empty()) {
        values.push_back(std::move(items.top()));
        items.pop();
    }

    std::sort(values.begin(), values.end());

    // Сначала кладем наибольший элемент, чтобы наверху оказался наименьший.
    for (auto it = values.rbegin(); it != values.rend(); ++it) {
        items.push(std::move(*it));
    }
}

template<class T>
void removeStack(std::stack<T>& items) {
    while (!items.empty()) {
        items.pop();
    }
}

template<class T>
void removeMultiset(std::multiset<T>& items) {
    while (!items.empty()) {
        items.erase(items.begin());
    }
}
