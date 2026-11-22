#pragma once
#include <string>
#include <vector>

#include "parser/ast.hpp"

namespace slisp {

    enum class ValueType {
        Integer,
        String,
        List,
        Function,
        Symbol,
        Nil,
    };

    struct Value {
        ValueType type;
        union {
            std::int64_t integer;
            std::string *string;
            std::string *symbol;
            std::vector<Value*> *list;
            // TODO Add Functions/Closures
        } as;

        std::string to_string();

        static Value* make_integer(std::int64_t integer);
        static Value* make_string(const std::string &string);
        static Value* make_symbol(const std::string &symbol);
        static Value* make_nil();
    };
}
