cmake_minimum_required(VERSION 3.14)
project(Lab8 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(lab8 main.cpp benchmark.cpp matrix.cpp)

include(CTest)
if(BUILD_TESTING)
    add_executable(lab8_checks checks.cpp matrix.cpp)
    add_test(NAME lab8_checks COMMAND lab8_checks)
endif()
