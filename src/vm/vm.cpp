#include "vm.hpp"

#include <algorithm>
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
                    const auto rhs = pop();
                    const auto lhs = pop();

                    if (lhs->type != ValueType::Integer || rhs->type != ValueType::Integer)
                        throw std::runtime_error("Unexpected type for addition");

                    stack.push(Value::make_integer(lhs->as.integer + rhs->as.integer));
                    break;
                }

                case Opcode::MINUS: {
                    const auto rhs = pop();
                    const auto lhs = pop();

                    if (lhs->type != ValueType::Integer || rhs->type != ValueType::Integer)
                        throw std::runtime_error("Unexpected type for subtraction");

                    stack.push(Value::make_integer(lhs->as.integer - rhs->as.integer));
                    break;
                }

                case Opcode::MULTIPLY: {
                    const auto lhs = pop();
                    const auto rhs = pop();

                    if (lhs->type != ValueType::Integer || rhs->type != ValueType::Integer)
                        throw std::runtime_error("Unexpected type for multiplication");

                    stack.push(Value::make_integer(lhs->as.integer * rhs->as.integer));
                    break;
                }

                case Opcode::DIVIDE: {
                    const auto rhs = pop();
                    const auto lhs = pop();

                    if (lhs->type != ValueType::Integer || rhs->type != ValueType::Integer)
                        throw std::runtime_error("Unexpected type for division");

                    stack.push(Value::make_integer(lhs->as.integer / rhs->as.integer));
                    break;
                }

                default:
                    throw std::runtime_error("Illegal operation");
            }

            ip++;
        }

        if (stack.empty())
            return nullptr;
        return stack.top();
    }

    Value * VM::pop() {
        if (stack.empty())
            throw std::runtime_error("Stack is empty");

        const auto val = stack.top();
        stack.pop();
        return val;
    }
}

