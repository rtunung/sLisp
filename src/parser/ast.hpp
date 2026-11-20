#pragma once
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "lexer.hpp"

namespace slisp {

    enum class ExpressionType {
        SYMBOL,
        INTEGER,
        STRING,
        SPECIAL_FORM,
        LIST,
    };

    enum class SpecialForm {
        DEFINE,
        SET,
        LAMBDA,
        QUOTE,
        IF,
        IF_ELSE,
        DO,
        WHILE,
    };

    struct AST;
    typedef std::unique_ptr<AST> ASTPtr;

    struct AST {
        explicit AST(Position position);
        ~AST();

        ExpressionType type;
        union {
            std::int64_t integer;
            std::string *string;
            std::string *symbol;
            SpecialForm special_form;
            std::vector<ASTPtr> *list;
        } as;

        Position position;

        [[nodiscard]] std::string to_string(int depth = 0) const;

        static ASTPtr make_integer(std::uint32_t integer, Position position);
        static ASTPtr make_symbol(std::string_view string, Position position);
        static ASTPtr make_string(std::string *string, Position position);
        static ASTPtr make_special_form(SpecialForm special_form, Position position);
        static ASTPtr make_list(std::vector<ASTPtr> *list, Position position);
    };
}
