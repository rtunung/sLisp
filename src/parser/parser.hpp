#pragma once

#include "ast.hpp"
#include "lexer.hpp"

namespace slisp {

    class ParserError : public std::runtime_error {
        public:
        explicit ParserError(std::string const &message);
    };

    class Parser {
    public:
        explicit Parser(const std::string &str);

        ASTPtr next();

    private:
        Lexer lexer;

        ASTPtr next(const Token &token);
    };

}
