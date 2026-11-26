#pragma once
#include <functional>
#include <span>
#include <string>
#include <vector>

#include "chunk.hpp"
#include "environment.hpp"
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
        Code,
        Closure,
    };

    struct Value;
    struct Chunk;
    struct Environment;

    typedef std::function<Value*(std::span<Value*>)> NativeFunction;

    struct Closure {
        ~Closure();

        std::size_t num_args;
        Environment *captured_env;
        Chunk *code_object;
    };

    struct Value {
        ValueType type;
        union {
            std::int64_t integer;
            bool boolean;
            std::string *string;
            std::string *symbol;
            std::vector<Value*> *list;
            NativeFunction *native_function;
            Chunk *code;
            Closure *closure;
        } as;

        [[nodiscard]] std::string to_string() const;
        [[nodiscard]] bool as_bool() const;

        static bool equal(const Value &a, const Value &b);

        static Value* make_integer(std::int64_t integer);
        static Value* make_boolean(bool boolean);
        static Value* make_string(const std::string &string);
        static Value* make_symbol(const std::string &symbol);
        static Value* make_native_function(NativeFunction *native_function);
        static Value* make_code_object(Chunk *code_object);
        static Value* make_closure(Closure *closure);
        static Value* make_nil();
    };
}
