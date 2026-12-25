#include "benchmark.h"

#include <exception>
#include <iostream>

int main() {
    try {
        runBenchmark();
    } catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
