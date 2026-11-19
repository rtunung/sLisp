cmake_minimum_required(VERSION 4.0<)
project(sLisp)

set(CMAKE_CXX_STANDARD 23)

find_package(PkgConfig REQUIRED)

pkg_check_modules(GMPXX REQUIRED IMPORTED_TARGET gmpxx)

add_executable(sLisp src/main.cpp
        src/lexer.cpp
        src/lexer.hpp
        src/value.cpp
        src/value.hpp
        src/parser.cpp
        src/parser.hpp
        src/environment.cpp
        src/environment.hpp
        src/evaluation.cpp
        src/evaluation.hpp
        src/builtin.cpp
        src/builtin.hpp)

target_link_libraries(sLisp PRIVATE PkgConfig::GMPXX)