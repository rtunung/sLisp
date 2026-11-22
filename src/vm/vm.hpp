#pragma once
#include <stack>

#include "chunk.hpp"
#include "environment.hpp"
#include "value.hpp"

namespace slisp {

    class VM {
    public:
        VM();

        Value* run(const Chunk &chunk);

    private:
        std::stack<Value*> stack;
        Environment global_env;
        Value* global_nil;

        Value* run_with_env(const Chunk &chunk, Environment &env);
        Value* pop();
    };

}
