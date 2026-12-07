cmake_minimum_required(VERSION 4.0)
project(sLisp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# sLisp Library
add_library(sLispLib
        src/parser/lexer.cpp
        src/parser/parser.cpp
        src/parser/ast.cpp
        src/vm/runtime/value.cpp
        src/vm/runtime/opcode.cpp
        src/vm/runtime/chunk.cpp
        src/vm/vm.cpp
        src/compiler/compiler.cpp
        src/vm/runtime/environment.cpp
        src/vm/tools/diss.cpp
        src/vm/builtin/io.cpp
        src/vm/builtin/debug.cpp
        src/vm/builtin/base.cpp
        src/vm/runtime/gc.cpp
)

target_include_directories(sLispLib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# sLisp Executable
add_executable(sLisp
    src/main.cpp
)

target_link_libraries(sLisp PRIVATE sLispLib)

option(USE_ASAN "Enable AddressSanitizer" OFF)
if(USE_ASAN)
    message(STATUS "AddressSanitizer enabled")
    add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address)
endif()

# Testing
add_subdirectory(tests)