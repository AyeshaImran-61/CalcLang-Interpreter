
cmake_minimum_required(VERSION 3.16)

project(
    CalcLangInterpreter
    VERSION 1.0.0
    DESCRIPTION "DFA Scanner and Recursive-Descent Calculator Interpreter"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(
    calclang
    src/main.cpp
    src/scanner.cpp
    src/parser.cpp
    src/symbol_table.cpp
)

target_compile_options(
    calclang
    PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)
