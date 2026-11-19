#pragma once

#include "lexer.hpp"
#include "value.hpp"

namespace slisp {

    class ParserError : public std::runtime_error {
    public:
        explicit ParserError(const std::string &message);
    };

    class Parser {

    public:
        explicit Parser(Lexer lexer);

        Value* next();

    private:
        Value* parse_list();
        Value* next(const Token &token);

        Lexer lexer;
    };
}
