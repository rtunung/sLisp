cmake_minimum_required(VERSION 4.0)
project(sLisp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Dependencies
find_package(PkgConfig REQUIRED)
pkg_check_modules(GMPXX REQUIRED IMPORTED_TARGET gmpxx)

# sLisp Library
add_library(sLispLib
        src/lexer.cpp
        src/value.cpp
        src/parser.cpp
        src/environment.cpp
        src/evaluation.cpp
        src/builtin.cpp
)

target_include_directories(sLispLib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(sLispLib PUBLIC PkgConfig::GMPXX)

# sLisp Executable
add_executable(sLisp
    src/main.cpp
)

target_link_libraries(sLisp PRIVATE sLispLib)

# Testing
add_subdirectory(tests)