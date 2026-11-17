#include <iostream>

#include "lexer.hpp"

int main() {

    const std::string test = "( '' \n\t )) -123\n\"Hello, World!\\n\" lol x +";

    slisp::Lexer lexer{test};

    slisp::Token token;
    while ((token = lexer.next()).type != slisp::TokenType::END_OF_FILE) {
        std::cout << slisp::token_to_string(token) << std::endl;
    }

    return 0;
}
