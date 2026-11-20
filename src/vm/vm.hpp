#pragma once
#include <stack>

#include "chunk.hpp"
#include "value.hpp"

namespace slisp {

    class VM {
    public:
        VM();

        Value* run(const Chunk &chunk);

    private:
        std::size_t ip{};

        std::stack<Value*> stack;

        Value* pop();

        // Add environment
    };

}
