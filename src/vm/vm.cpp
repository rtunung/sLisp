#include "vm.hpp"

#include <cassert>
#include <format>

#include "builtin/base.hpp"
#include "builtin/debug.hpp"
#include "builtin/io.hpp"
#include "compiler/compiler.hpp"
#include "parser/parser.hpp"
#include "runtime/opcode.hpp"

namespace slisp {
    VM::VM() : global_nil(Value::make_nil()) {
        register_builtin_base(global_env);
        register_basic_io(global_env);
        register_builtin_debug(global_env);
    };

    Value* VM::run(const Chunk &chunk) {
        run_with_env(chunk, &global_env);
        return pop();
    }

    Value* VM::run_string(const std::string &str) {
        Parser parser(str);

        auto expr = parser.next();
        Value* result = nullptr;

        while (expr != nullptr) {
            Chunk chunk = compile(*expr);
            result = run(chunk);
            expr = parser.next();
        }

        return result;
    }

    bool VM::stack_empty() const {
        return stack.empty();
    }

    Value* VM::run_with_env(const Chunk &chunk, Environment *env) {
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
                    const auto jump_length = *reinterpret_cast<const std::int16_t*>(&chunk.code[++ip]);
                    ip++;
                    ip += jump_length;

                    break;
                }

                case Opcode::JUMP_IF_FALSE: {
                    const auto jump_length = *reinterpret_cast<const std::int16_t*>(&chunk.code[++ip]);
                    ip++;

                    const auto cond = stack.top();
                    if (!cond->as_bool())
                        ip += jump_length;

                    break;
                }

                case Opcode::JUMP_IF_TRUE: {
                    const auto jump_length = *reinterpret_cast<const std::int16_t*>(&chunk.code[++ip]);
                    ip++;

                    const auto cond = stack.top();
                    if (cond->as_bool())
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

                    if (func->type != ValueType::Native_Function && func->type != ValueType::Closure)
                        throw std::runtime_error("Unexpected type for call, expected Native Function or Closure");

                    // Handle Native Calls
                    if (func->type == ValueType::Native_Function) {
                        std::vector<Value*> args(num_args);

                        for (int i = num_args - 1; i >= 0; --i) {
                            args[i] = pop();
                        }

                        stack.push((*func->as.native_function)(args));
                    } else {
                        if (num_args != func->as.closure->num_args)
                            throw std::runtime_error(std::format("Function call expected {} arguments but it was called with {}",
                                func->as.closure->num_args, num_args));

                        // TODO: Handle tail call optimization
                        run_with_env(*func->as.closure->code_object, func->as.closure->captured_env);
                    }
                    break;
                }

                case Opcode::CLOSURE: {
                    const auto code_object = pop();
                    const auto num_args = static_cast<std::size_t>(chunk.code[++ip]);

                    if (code_object->type != ValueType::Code)
                        throw std::runtime_error(std::format("CLOSURE expected a code object, got {}", code_object->to_string()));

                    const auto closure = new Closure();
                    closure->code_object = code_object->as.code;
                    closure->num_args = num_args;
                    closure->captured_env = env;

                    stack.push(Value::make_closure(closure));
                    break;
                }

                default:
                    throw std::runtime_error("Illegal operation");
            }

            ip++;
        }

        if (stack.empty())
            return global_nil;
        return stack.top();
    }

    Value* VM::pop() {
        if (stack.empty())
            throw std::runtime_error("Stack is empty");

        const auto val = stack.top();
        stack.pop();
        return val;
    }
}

