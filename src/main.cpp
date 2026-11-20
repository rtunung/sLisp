#include <iostream>
#include <print>

#include "compiler/compiler.hpp"
#include "parser/lexer.hpp"
#include "parser/parser.hpp"
#include "vm/vm.hpp"

using namespace slisp;

int main() {

    bool running = true;

    std::println("sLisp Interactive Mode");
    std::println("Exit with :q or ctrl+c");
    std::println("");

    VM vm;

    bool ast_mode = false;

    while (running) {
        std::cout << "> ";
        std::string line;
        std::getline(std::cin, line);

        if (line == ":q") {
            running = false;
            break;
        }

        if (line == ":ast") {
            ast_mode = true;
            continue;
        }

        if (line == ":eval") {
            ast_mode = false;
            continue;
        }


        try {
            Parser parser{Lexer{line}};

            if (ast_mode) {
                auto result = parser.next();
                while (result != nullptr) {
                    std::println("{}", result->to_string());
                    result = parser.next();
                }
            } else {
                auto ast = parser.next();
                while (ast != nullptr) {
                    auto chunk = compile(*ast);
                    const auto result = vm.run(chunk);
                    std::println("{}", result->to_string());
                    ast = parser.next();
                }
            }

        } catch (const std::runtime_error& e) {
            std::println("Error: {}", e.what());
        }
    }

    return 0;
}
