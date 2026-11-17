cmake_minimum_required(VERSION 4.0)
project(sLisp)

set(CMAKE_CXX_STANDARD 23)

add_executable(sLisp src/main.cpp
        src/lexer.cpp
        src/lexer.hpp)
