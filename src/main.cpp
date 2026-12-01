#include <iostream>
#include <print>

#include "compiler/compiler.hpp"
#include "parser/lexer.hpp"
#include "parser/parser.hpp"
#include "vm/vm.hpp"
#include "vm/tools/diss.hpp"

using namespace slisp;

enum class repl_mode {
    EVAL,
    AST,
    DISS
};

int main() {

    bool running = true;

    std::println("sLisp Interactive Mode");
    std::println("Exit with :q or ctrl+c");
    std::println("");

    VM vm;

    auto repl_mode = repl_mode::EVAL;

    while (running) {
        std::cout << "> ";
        std::string line;
        std::getline(std::cin, line);

        if (line == ":q") {
            running = false;
            break;
        }

        if (line == ":ast") {
            repl_mode = repl_mode::AST;
            continue;
        }

        if (line == ":eval") {
            repl_mode = repl_mode::EVAL;
            continue;
        }

        if (line == ":diss") {
            repl_mode = repl_mode::DISS;
            continue;
        }


        try {
            switch (repl_mode) {
                case repl_mode::EVAL: {
                    const auto result = vm.run_string(line);
                    std::println("{}", result->to_string());
                    break;
                }

                case repl_mode::AST: {
                    Parser parser{line};
                    auto result = parser.next();
                    while (result != nullptr) {
                        std::println("{}", result->to_string());
                        result = parser.next();
                    }
                    break;
                }

                case repl_mode::DISS: {
                    Parser parser{line};
                    GarbageCollector gc;
                    auto ast = parser.next();
                    while (ast != nullptr) {
                        auto chunk = compile(*ast, gc);
                        std::println("{}", disassemble(*chunk));
                        ast = parser.next();
                    }
                }
            }


        } catch (const std::runtime_error& e) {
            std::println("Error: {}", e.what());
        }
    }

    return 0;
}
