#include "vm.hpp"

#include <cassert>

#include "builtin/io.hpp"
#include "runtime/opcode.hpp"

namespace slisp {
    VM::VM() : global_nil(Value::make_nil()) {
        register_basic_io(global_env);
    };

    Value* VM::run(const Chunk &chunk) {
        return run_with_env(chunk, &global_env);
    }

    Value * VM::run_with_env(const Chunk &chunk, Environment *env) {
        std::size_t ip = 0;

        while (ip < chunk.code.size()) {
            switch (static_cast<Opcode>(chunk.code[ip])) {
                case Opcode::PUSH_CONST:
                    stack.push(chunk.constants[chunk.code[++ip]]);
                    break;

                case Opcode::PUSH_NIL:
                    stack.push(global_nil);
                    break;

                case Opcode::POP:
                    pop();
                    break;

                case Opcode::LOAD_NAME: {
                    const auto name = pop();
                    if (name->type != ValueType::Symbol)
                        throw std::runtime_error("invalid value for LOAD_NAME, expected Symbol");

                    stack.push(env->get_value(*name->as.symbol));
                    break;
                }

                case Opcode::STORE_NAME: {
                    const auto name = pop();
                    const auto val = pop();

                    if (name->type != ValueType::Symbol)
                        throw std::runtime_error("invalid value for STORE_NAME, expected Symbol");

                    env->symbols[*name->as.symbol] = val;
                    break;
                }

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

                case Opcode::JUMP: {
                    const auto jump_length = static_cast<std::size_t>(chunk.code[++ip]);
                    ip += jump_length;
                    break;
                }

                case Opcode::JUMP_IF_FALSE: {
                    const auto jump_length = static_cast<std::size_t>(chunk.code[++ip]);
                    const auto cond = pop();

                    if (!cond->as_bool())
                        ip += jump_length;

                    break;
                }

                case Opcode::CREATE_ENV: {
                    const auto new_env = new Environment();
                    new_env->parent = env;
                    env = new_env;
                    break;
                }

                case Opcode::DESTROY_ENV: {
                    if (env->parent == nullptr)
                        throw std::runtime_error("The global environment cannot be destroyed");

                    env = env->parent;
                    break;
                }

                case Opcode::CALL: {
                    auto num_args = static_cast<std::size_t>(chunk.code[++ip]);
                    const auto func = pop();

                    // TODO: Support closures in the future
                    if (func->type != ValueType::Native_Function)
                        throw std::runtime_error("Unexpected type for call, expected Native Function");

                    std::vector<Value*> args(num_args);

                    for (int i = num_args - 1; i >= 0; --i) {
                        args[i] = pop();
                    }

                    stack.push((*func->as.native_function)(args));
                    break;
                }

                default:
                    throw std::runtime_error("Illegal operation");
            }

            ip++;
        }

        if (stack.empty())
            return global_nil;
        return pop();
    }

    Value* VM::pop() {
        if (stack.empty())
            throw std::runtime_error("Stack is empty");

        const auto val = stack.top();
        stack.pop();
        return val;
    }
}

