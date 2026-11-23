#pragma once
#include <functional>
#include <span>
#include <string>
#include <vector>

#include "parser/ast.hpp"

namespace slisp {

    enum class ValueType {
        Integer,
        String,
        Boolean,
        List,
        Function,
        Symbol,
        Nil,

        Native_Function,
    };

    struct Value;

    typedef std::function<Value*(std::span<Value*>)> NativeFunction;

    struct Value {
        ValueType type;
        union {
            std::int64_t integer;
            bool boolean;
            std::string *string;
            std::string *symbol;
            std::vector<Value*> *list;
            NativeFunction *native_function;
            // TODO Add Functions/Closures
        } as;

        [[nodiscard]] std::string to_string() const;
        bool as_bool() const;

        static Value* make_integer(std::int64_t integer);
        static Value* make_boolean(bool boolean);
        static Value* make_string(const std::string &string);
        static Value* make_symbol(const std::string &symbol);
        static Value* make_native_function(NativeFunction *native_function);
        static Value* make_nil();
    };
}
