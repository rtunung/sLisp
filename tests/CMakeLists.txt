include(FetchContent)

FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG        v3.16.1
)

FetchContent_MakeAvailable(Catch2)

add_executable(sLispTests
        lexer_tests.cpp
        vm_tests.cpp
)

target_link_libraries(sLispTests PRIVATE
    sLispLib
    Catch2::Catch2WithMain
)

include(Catch)
catch_discover_tests(sLispTests)