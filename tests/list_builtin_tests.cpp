#include <catch2/catch_test_macros.hpp>

#include "vm/vm.hpp"
#include "util/util.hpp"

using namespace slisp;

TEST_CASE("car", "[slisp][lists]") {
    VM vm;

    CHECK(eval_str(vm, "(car (list 1 2 3))") == "1");
    CHECK(eval_str(vm, "(car (list \"a\" \"b\"))") == "\"a\"");
    CHECK(eval_str(vm, "(car (list (list 1 2) 3))") == "'(1 2)");
    CHECK(eval_str(vm, "(car (car (list (list 42))))") == "42");

    REQUIRE_THROWS(vm.run_string("(car (list))")); // empty list
    REQUIRE_THROWS(vm.run_string("(car 42)")); // not a list
    REQUIRE_THROWS(vm.run_string("(car)")); // no arguments
    REQUIRE_THROWS(vm.run_string("(car (list 1) (list 2))")); // too many arguments
}

TEST_CASE("cdr", "[slisp][lists]") {
    VM vm;

    CHECK(eval_str(vm, "(cdr (list 1 2 3))") == "'(2 3)");
    CHECK(eval_str(vm, "(cdr (list 1))") == "'()");
    CHECK(eval_str(vm, "(cdr (cdr (list 1 2 3)))") == "'(3)");
    CHECK(eval_str(vm, "(cdr (list \"a\" \"b\"))") == "'(\"b\")"); // list of strings

    REQUIRE_THROWS(vm.run_string("(cdr (list))")); // empty list
    REQUIRE_THROWS(vm.run_string("(cdr 42)")); // not a list
    REQUIRE_THROWS(vm.run_string("(cdr)")); // no arguments
}

TEST_CASE("cons", "[slisp][lists]") {
    VM vm;

    // cons prepends the element to the front of the list
    CHECK(eval_str(vm, "(cons 3 (list 1 2))") == "'(3 1 2)");
    CHECK(eval_str(vm, "(cons 1 (list))") == "'(1)");
    CHECK(eval_str(vm, "(cons (list 1 2) (list 3))") == "'('(1 2) 3)"); // nested list
    CHECK(eval_str(vm, "(cons \"a\" (list \"b\"))") == "'(\"a\" \"b\")");

    // cons does not modify the original list
    CHECK(eval_str(vm, "(define l (list 1 2)) (cons 0 l) l") == "'(1 2)");

    REQUIRE_THROWS(vm.run_string("(cons 1 2)")); // second argument is not a list
    REQUIRE_THROWS(vm.run_string("(cons 1)")); // too few arguments
    REQUIRE_THROWS(vm.run_string("(cons)")); // no arguments
}

TEST_CASE("list", "[slisp][lists]") {
    VM vm;

    CHECK(eval_str(vm, "(list)") == "'()");
    CHECK(eval_str(vm, "(list 1)") == "'(1)");
    CHECK(eval_str(vm, "(list 1 2 3)") == "'(1 2 3)");
    CHECK(eval_str(vm, "(list 1 \"two\" #t (list 3))") == "'(1 \"two\" #t '(3))");
    CHECK(eval_str(vm, "(list (+ 1 1) (* 2 3))") == "'(2 6)");
}

TEST_CASE("nth", "[slisp][lists]") {
    VM vm;

    CHECK(eval_int(vm, "(nth 0 (list 1 2 3))") == 1);
    CHECK(eval_int(vm, "(nth 1 (list 1 2 3))") == 2);
    CHECK(eval_int(vm, "(nth 2 (list 1 2 3))") == 3);
    CHECK(eval_str(vm, "(nth 1 (list (list 1) (list 2)))") == "'(2)");

    REQUIRE_THROWS(vm.run_string("(nth 3 (list 1 2 3))")); // index out of bounds
    REQUIRE_THROWS(vm.run_string("(nth -1 (list 1 2 3))")); // negative index
    REQUIRE_THROWS(vm.run_string("(nth 0 42)")); // second argument is not a list
    REQUIRE_THROWS(vm.run_string("(nth \"a\" (list 1))")); // first argument is not an integer
    REQUIRE_THROWS(vm.run_string("(nth 0)")); // too few arguments
}

TEST_CASE("append", "[slisp][lists]") {
    VM vm;

    CHECK(eval_str(vm, "(append (list 1 2) (list 3 4))") == "'(1 2 3 4)");
    CHECK(eval_str(vm, "(append (list 1) (list) (list 2 3))") == "'(1 2 3)");
    CHECK(eval_str(vm, "(append (list 1))") == "'(1)");
    CHECK(eval_str(vm, "(append)") == "'()");
    CHECK(eval_str(vm, "(append (list \"a\") (list \"b\"))") == "'(\"a\" \"b\")");

    REQUIRE_THROWS(vm.run_string("(append (list 1) 2)")); // non-list argument
    REQUIRE_THROWS(vm.run_string("(append 1 (list 2))")); // non-list argument
}
