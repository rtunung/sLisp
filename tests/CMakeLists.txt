include(FetchContent)

FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG        v3.16.1
)

FetchContent_MakeAvailable(Catch2)

add_executable(sLispTests
        lexer_tests.cpp
        special_form_tests.cpp
        math_tests.cpp
        list_builtin_tests.cpp
        util/util.cpp
        util/util.hpp
        gc_tests.cpp
)

target_link_libraries(sLispTests PRIVATE
    sLispLib
    Catch2::Catch2WithMain
)

include(Catch)
catch_discover_tests(sLispTests)