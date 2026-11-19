#include <iostream>
#include <print>

#include "evaluation.hpp"
#include "lexer.hpp"
#include "value.hpp"
#include "parser.hpp"

using namespace slisp;

int main() {

    bool running = true;

    std::println("sLisp Interactive Mode");
    std::println("Exit with :q or ctrl+c");
    std::println("");

    auto global_env = new Environment();

    while (running) {
        std::cout << "> ";
        std::string line;
        std::getline(std::cin, line);

        if (line == ":q") {
            running = false;
            break;
        }


        try {
            auto results = evaluate_string(line, global_env);
            for (auto val : results) {
                std::cout << val->to_string() << std::endl;
            }
        } catch (const std::runtime_error& e) {
            std::println("Error: {}", e.what());
        }
    }

    return 0;
}
