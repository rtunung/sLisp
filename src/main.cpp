#include <iostream>
#include <print>

#include "parser/lexer.hpp"
#include "parser/parser.hpp"

using namespace slisp;

int main() {

    bool running = true;

    std::println("sLisp Interactive Mode");
    std::println("Exit with :q or ctrl+c");
    std::println("");

    while (running) {
        std::cout << "> ";
        std::string line;
        std::getline(std::cin, line);

        if (line == ":q") {
            running = false;
            break;
        }


        try {
            const Lexer lexer{line};
            Parser parser{lexer};

            auto result = parser.next();
            while (result != nullptr) {
                std::println("{}", result->to_string());
                result = parser.next();
            }

        } catch (const std::runtime_error& e) {
            std::println("Error: {}", e.what());
        }
    }

    return 0;
}
