cmake_minimum_required(VERSION 3.14)
project(lab8 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(matrix_app main.cpp benchmark.cpp matrix.cpp)

include(CTest)
if(BUILD_TESTING)
    add_executable(lab8_checks checks.cpp benchmark.cpp matrix.cpp)
    target_compile_definitions(lab8_checks PRIVATE MATRIX_PROJECT_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
    add_test(NAME lab8_checks COMMAND lab8_checks)
endif()

target_compile_definitions(
    matrix_app PRIVATE MATRIX_PROJECT_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
)