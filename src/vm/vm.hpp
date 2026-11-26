#pragma once
#include <stack>

#include "runtime/chunk.hpp"
#include "runtime/environment.hpp"
#include "runtime/value.hpp"

namespace slisp {

    class VM {
    public:
        VM();

        Value* run(const Chunk &chunk);

        Value* run_string(const std::string &str);

        bool stack_empty() const;

    private:
        std::stack<Value*> stack;
        Environment global_env;
        Value* global_nil;

        Value* run_with_env(const Chunk &chunk, Environment *env);
        Value* pop();
    };

}
