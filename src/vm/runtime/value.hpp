#pragma once
#include <functional>
#include <span>
#include <string>
#include <vector>

#include "chunk.hpp"
#include "environment.hpp"
#include "gc.hpp"
#include "parser/ast.hpp"

namespace slisp {

    enum class ValueType {
        Integer,
        String,
        Boolean,
        List,
        Symbol,
        Nil,

        Native_Function,
        Code,
        Closure,
    };

    struct Value;
    struct Chunk;
    struct Environment;
    class GarbageCollector;

    typedef std::function<Value*(std::span<Value*>)> NativeFunction;

    struct Closure {
        ~Closure();

        std::size_t num_args;
        Environment *captured_env;
        Chunk *code_object;
    };

    struct Value {
        explicit Value(GarbageCollector &gc);
        ~Value();

        bool marked{};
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
        } as{};

        Value* make_copy();

        [[nodiscard]] std::string to_string() const;
        [[nodiscard]] bool as_bool() const;

        static bool equal(const Value &a, const Value &b);

        static Value* make_integer(std::int64_t integer, GarbageCollector &gc);
        static Value* make_boolean(bool boolean, GarbageCollector &gc);
        static Value* make_string(const std::string &string, GarbageCollector &gc);
        static Value* make_symbol(const std::string &symbol, GarbageCollector &gc);
        static Value* make_list(std::vector<Value*> *list, GarbageCollector &gc);
        static Value* make_native_function(NativeFunction *native_function, GarbageCollector &gc);
        static Value* make_code_object(Chunk *code_object, GarbageCollector &gc);
        static Value* make_closure(Closure *closure, GarbageCollector &gc);
        static Value* make_nil(GarbageCollector &gc);
    };
}
