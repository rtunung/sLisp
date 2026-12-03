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
        BOOLEAN,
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
        DO,
        WHILE,
        AND,
        OR,

        ADD,
        SUB,
        MUL,
        DIV
    };

    std::string spf_to_string(SpecialForm special_form);

    struct AST;
    typedef std::unique_ptr<AST> ASTPtr;

    struct AST {
        explicit AST(Position position);
        ~AST();

        ExpressionType type;
        union {
            std::int64_t integer;
            bool boolean;
            std::string *string;
            std::string *symbol;
            SpecialForm special_form;
            std::vector<ASTPtr> *list;
        } as;

        Position position;

        [[nodiscard]] std::string to_string(int depth = 0) const;

        static ASTPtr make_integer(std::int64_t integer, Position position);
        static ASTPtr make_symbol(std::string_view string, Position position);
        static ASTPtr make_string(std::string *string, Position position);
        static ASTPtr make_special_form(SpecialForm special_form, Position position);
        static ASTPtr make_list(std::vector<ASTPtr> *list, Position position);
        static ASTPtr make_boolean(bool val, Position position);
    };
}
