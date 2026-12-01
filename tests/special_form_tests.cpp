#include <catch2/catch_test_macros.hpp>

#include "catch2/internal/catch_clara.hpp"
#include "vm/vm.hpp"

#include "util/util.hpp"

using namespace slisp;

TEST_CASE("Define and Symbol Retrival", "[slisp][define]") {
    VM vm;

    SECTION("Basic 'define' usage") {
        CHECK(eval_int(vm, "(define x 42) x") == 42);
    }

    SECTION("Redefinition") {
        CHECK(eval_int(vm, "(define x 10) (define x 20) x") == 20);
    }

    SECTION("Multiple variable binding") {
        CHECK(eval_int(vm, "(define a 1) (define b 2) (define c 3) (+ a b c)") == 6);
    }

    SECTION("Evaluating expressions during definition") {
        CHECK(eval_int(vm, "(define x (+ 10 20)) x") == 30);
        CHECK(eval_int(vm, "(define y (* 2 5)) (+ x y)") == 40);
    }
}

TEST_CASE("Define edge cases", "[slisp][define]") {
    VM vm;

    SECTION("'define' returns NIL") {
        const auto result = vm.run_string("(define z 99)");
        REQUIRE(result->type == ValueType::Nil);
    }

    SECTION("Defining a variable as the result of another define") {
        // (define y 5) returns NIL, so x becomes NIL
        const auto result = vm.run_string("(define x (define y 5)) x");
        CHECK(result->type == ValueType::Nil);

        // Verify y is still defined
        CHECK(eval_int(vm, "y") == 5);
    }
}

TEST_CASE("'if' Special Form", "[slisp][if]") {
    VM vm;

    SECTION("Basic 'if' usage with booleans") {
        CHECK(eval_int(vm, "(if #t 1 42)") == 1);
        CHECK(eval_int(vm, "(if #f 1 42)") == 42);
    }

    SECTION("'nil' is treated as false") {
        CHECK(eval_int(vm, "(if () 1 42)") == 42);
    }

    SECTION("Other values are treated as true") {
        CHECK(eval_int(vm, "(if 1 1 42)") == 1); // Integers
        CHECK(eval_int(vm, "(if \"my string\" 1 42)") == 1); // Strings
    }

    SECTION("Basic 'if' usage with defined symbols") {
        CHECK(eval_int(vm, "(define x #t) (if x 1 42)") == 1);
        CHECK(eval_int(vm, "(define x #f) (if x 1 42)") == 42 );
    }

    SECTION("Basic 'if' usage with function") {
        const std::string program =
            "(define double (lambda (x) (* x 2)))"
            "(if (double 2) 1 42)";
        CHECK(eval_int(vm, program) == 1);
    }

    SECTION("'if' without else branch") {
        CHECK(eval_int(vm, "(if #t 1)") == 1);
        CHECK(vm.run_string("(if #f 1)")->type == ValueType::Nil);
    }
}

TEST_CASE("'lambda' Special Form", "[slisp][lambda][closure]") {
    VM vm;

    SECTION("Creating a Lambda") {
        auto result = vm.run_string("(lambda (x) (* x x))");
        REQUIRE(result->type == ValueType::Closure);
    }

    SECTION("Immediate invocation as anonymous Functions)") {
        CHECK(eval_int(vm, "((lambda (x) (* x x)) 3)") == 9);
        CHECK(eval_int(vm, "((lambda (x) (* x x)) 5)") == 25);
        CHECK(eval_int(vm, "((lambda (x) (- x 10)) 5)") == -5);
    }

    SECTION("Creating named functions with 'define' and 'lambda'") {
        std::string program =
            "(define square (lambda (x) (* x x))) "
            "(define cube (lambda (x) (* x (* x x)))) "
            "(+ (square 3) (cube 3))"; // 9 + 27 = 36

        CHECK(eval_int(vm, program) == 36);
    }

    SECTION("Multiple parameters") {
        const std::string program =
            "(define add (lambda (a b) (+ a b))) "
            "(define mult (lambda (a b) (* a b))) "
            "(+ (add 10 20) (mult 3 4))"; // 30 + 12 = 42

        CHECK(eval_int(vm, program) == 42);
    }

    SECTION("Multi-argument anonymous call") {
        CHECK(eval_int(vm, "((lambda (a b c) (+ a b c)) 1 2 3)") == 6);
    }
}

TEST_CASE("Advanced Lambda & Closures", "[slisp][lambda][closure]") {
    VM vm;

    SECTION("Lexical scoping and returning functions") {
        // Tests if the lambda captures its environment and
        // a function can return a function
        std::string program =
            "(define make-adder (lambda (x) (lambda (y) (+ x y)))) "
            "(define add5 (make-adder 5)) "
            "(define add10 (make-adder 10)) "
            "(+ (add5 2) (add10 2))"; // 7 + 12 = 19

        CHECK(eval_int(vm, program) == 19);
    }

    SECTION("Functions as arguments") {
        std::string program =
            "(define square (lambda (x) (* x x))) "
            "(define apply-twice (lambda (f x) (f (f x)))) "
            "(apply-twice square 3)";

        CHECK(eval_int(vm, program) == 81);
    }

    SECTION("Function composition") {
        // Test a compose function
        std::string program =
            "(define square (lambda (x) (* x x))) "
            "(define increment (lambda (x) (+ x 1))) "
            "(define compose (lambda (f g) (lambda (x) (f (g x))))) "
            "(define square-of-increment (compose square increment)) "
            "(square-of-increment 4)";

        CHECK(eval_int(vm, program) == 25);
    }

    SECTION("Deeply nested closures") {
        // Testing 3 levels of environment capturing
        std::string program =
            "(define layer1 (lambda (a) "
               "(lambda (b) "
                  "(lambda (c) (+ a b c))))) "
            "(define l2 (layer1 1)) "      // Captures a=1
            "(define l3 (l2 10)) "         // Captures a=1, b=10
            "(l3 100)";                    // Captures a=1, b=10, c=100

        CHECK(eval_int(vm, program) == 111);
    }

    SECTION("Recursion via 'define'") {
        std::string program =
            "(define fib (lambda (x)"
            "  (if (or (= x 1) (= x 2))"
            "    1"
            "    (+ (fib (- x 1)) (fib (- x 2)) ))))"
            "(fib 6)";
        CHECK(eval_int(vm, program) == 8);
    }

}

TEST_CASE("Lambda edge cases", "[slisp][lambda]") {
    VM vm;

    SECTION("Zero-argument Lambda") {
        CHECK(eval_int(vm, "((lambda () 42))") == 42);
    }

    SECTION("Lambda returning another Lambda") {
        auto result = vm.run_string("((lambda () (lambda (x) x)))");
        REQUIRE(result->type == ValueType::Closure);
    }

    SECTION("Calling lambda with the wrong number of arguments") {
        std::string program = "((lambda (x) x) 1 2)";
        REQUIRE_THROWS(vm.run_string(program));
    }
}

TEST_CASE("Boolean operations", "[slisp][and][or]") {
    VM vm;

    SECTION("'and'") {
        CHECK(eval_int(vm, "(and 1)") == 1);
        CHECK(eval_int(vm, "(and 1 2)") == 2);
        CHECK(eval_int(vm, "(and 1 2 3)") == 3);

        CHECK(vm.run_string("(and #f 1 2 3)")->as_bool() == false);
        CHECK(vm.run_string("(and 1 2 3 #f)")->as_bool() == false);
        CHECK(vm.run_string("(and #f 1 2 3)")->type == ValueType::Boolean);

        CHECK(vm.stack_empty());
    }

    SECTION("'or'") {
        CHECK(eval_int(vm, "(or 1)") == 1);
        CHECK(eval_int(vm, "(or 1 2)") == 1);
        CHECK(eval_int(vm, "(or 1 2 3)") == 1);

        CHECK(vm.run_string("(or #f #f #f)")->type == ValueType::Boolean);
        CHECK(vm.run_string("(or #f #f #f)")->as_bool() == false);

        CHECK(vm.stack_empty());
    }

    SECTION("'and' and 'or' edge-cases") {

        auto e1 = vm.run_string("(and)");
        CHECK(e1->type == ValueType::Boolean);
        CHECK(e1->as_bool() == true);

        auto e2 = vm.run_string("(or)");
        CHECK(e2->type == ValueType::Boolean);
        CHECK(e2->as_bool() == false);

        CHECK(vm.stack_empty());
    }
}