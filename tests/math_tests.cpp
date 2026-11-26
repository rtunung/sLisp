#include <catch2/catch_test_macros.hpp>

#include "vm/vm.hpp"
#include "util/util.hpp"

using namespace slisp;

TEST_CASE("Math Operations", "[slisp][math]") {
    VM vm;

    SECTION("Addition") {
        CHECK(eval_int(vm, "(+ 1 2)") == 3);
        CHECK(eval_int(vm, "(+ 1 2 3 4)") == 10);
        CHECK(eval_int(vm, "(+ -5 -10)") == -15);
    }

    SECTION("Subtraction") {
        CHECK(eval_int(vm, "(- 10 5)") == 5);
        CHECK(eval_int(vm, "(- 10 2 3)") == 5); // 10 - 2 - 3
        CHECK(eval_int(vm, "(- 5 10)") == -5);
    }

    SECTION("Multiplication") {
        CHECK(eval_int(vm, "(* 3 4)") == 12);
        CHECK(eval_int(vm, "(* 2 3 4)") == 24);
        CHECK(eval_int(vm, "(* -2 3)") == -6);
        CHECK(eval_int(vm, "(* -2 -3)") == 6);
    }

    SECTION("Division") {
        CHECK(eval_int(vm, "(/ 10 2)") == 5);
        CHECK(eval_int(vm, "(/ 10 3)") == 3);
        CHECK(eval_int(vm, "(/ -10 2)") == -5);
    }

    SECTION("Complex math expressions") {
        CHECK(eval_int(vm, "(+ (* 2 3) (- 7 10))") == 3);
        CHECK(eval_int(vm, "(* (+ 5 (- 10 5)) (/ 10 5))") == 20);
    }
}

TEST_CASE("Math edge-cases", "[slisp][math]") {
    VM vm;

    SECTION("Addition edge-cases") {
        CHECK(eval_int(vm, "(+)") == 0); // Zero arguments
        CHECK(eval_int(vm, "(+ 1)") == 1); // One argument
    }

    SECTION("Subtraction edge-cases") {
        REQUIRE_THROWS(vm.run_string("(-)")); // Zero arguments
        CHECK(eval_int(vm, "(- 1)") == -1); // One argument
    }

    SECTION("Multiplication edge-cases") {
        CHECK(eval_int(vm, "(*)") == 1); // Zero arguments
        CHECK(eval_int(vm, "(* 2)") == 2); // One argument
    }

    SECTION("Division edge-cases") {
        REQUIRE_THROWS(vm.run_string("(/)")); // Zero arguments
        REQUIRE_THROWS(vm.run_string("(/ 2)")); // One argument
    }
}