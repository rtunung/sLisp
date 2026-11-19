#include <iostream>
#include <print>

#include "lexer.hpp"
#include "value.hpp"
#include "parser.hpp"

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

        Lexer lexer{line};
        Parser parser{lexer};

        try {
            Value* val = parser.next();
            while (val != nullptr) {
                std::cout << value_to_string(*val) << std::endl;
                val = parser.next();
            }
        } catch (const std::runtime_error& e) {
            std::println("Error: {}", e.what());
        }
    }

    return 0;
}
