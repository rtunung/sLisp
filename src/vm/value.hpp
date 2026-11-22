#pragma once
#include <cstdint>
#include <string>
#include <vector>

#include "parser/ast.hpp"

namespace slisp {

    enum class ValueType {
        Integer,
        String,
        List,
        Function,
        Nil,
    };

    struct Value {
        ValueType type;
        union {
            std::int64_t integer;
            std::string *string;
            std::vector<Value*> *list;
            // TODO Add Functions/Closures
        } as;

        std::string to_string();

        static Value* make_integer(std::int64_t integer);
        static Value* make_string(std::string *string);
        static Value* make_nil();
    };
}
