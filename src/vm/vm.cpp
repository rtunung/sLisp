#include "vm.hpp"

#include <cassert>

#include "opcode.hpp"

namespace slisp {
    VM::VM() : ip(0) { }

    Value* VM::run(const Chunk &chunk) {

        ip = 0;

        while (ip < chunk.code.size()) {
            switch (static_cast<Opcode>(chunk.code[ip])) {
                case Opcode::PUSH_CONST:
                    stack.push(chunk.constants[chunk.code[++ip]]);
                    break;

                case Opcode::PLUS: {
                    const auto lhs = pop();
                    const auto rhs = pop();

                    assert(lhs->type == ValueType::Integer);
                    assert(rhs->type == ValueType::Integer);

                    auto res = new Value();
                    res->type = ValueType::Integer;
                    res->as.integer = lhs->as.integer + rhs->as.integer;

                    stack.push(res);
                }
            }

            ip++;
        }

        if (stack.empty())
            return nullptr;
        return stack.top();
    }

    Value * VM::pop() {
        const auto val = stack.top();
        stack.pop();
        return val;
    }
}

