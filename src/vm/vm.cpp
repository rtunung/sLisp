#include "vm.hpp"

#include <cassert>
#include <format>
#include <iostream>
#include <ostream>

#include "builtin/base.hpp"
#include "builtin/debug.hpp"
#include "builtin/io.hpp"
#include "compiler/compiler.hpp"
#include "parser/parser.hpp"
#include "runtime/opcode.hpp"

namespace slisp {
    VM::VM(): global_nil(nullptr), global_env(nullptr) {
        global_nil = Value::make_nil(gc);
        global_env = Environment::make_environment(gc);
        register_builtin_base(*global_env, gc);
        register_basic_io(*global_env, gc);
        register_builtin_debug(*global_env, gc);
    };

    Value* VM::run(Chunk *chunk) {
        root_chunk = chunk;
        run_with_env(chunk, global_env);
        root_chunk = nullptr;
        return pop();
    }

    Value* VM::run_string(const std::string &str) {
        Parser parser(str);

        auto expr = parser.next();
        Value* result = nullptr;

        while (expr != nullptr) {
            auto chunk = compile(*expr, gc);
            result = run(chunk);
            expr = parser.next();
        }

        return result;
    }

    bool VM::stack_empty() const {
        return stack.empty();
    }

    void VM::run_gc(Environment *current_env) {
        if (gc.get_num_objects() >= num_to_collect) {
            global_nil->marked = true;
            gc.collect(stack, active_envs, root_chunk);
            num_to_collect = std::max(DEFAULT_NUM_TO_COLLECT, gc.get_num_objects() * 2);
        }
    }

    Value* VM::run_with_env(Chunk *chunk, Environment *env) {
        std::size_t ip = 0;

        active_envs.insert(env);

        while (ip < chunk->code.size()) {
            switch (static_cast<Opcode>(chunk->code[ip])) {
                case Opcode::PUSH_CONST:
                    push(chunk->constants[chunk->code[++ip]]);
                    break;

                case Opcode::PUSH_NIL:
                    push(global_nil);
                    break;

                case Opcode::POP:
                    pop();
                    break;

                case Opcode::LOAD_NAME: {
                    const auto name = pop();
                    if (name->type != ValueType::Symbol)
                        throw std::runtime_error("invalid value for LOAD_NAME, expected Symbol");

                    push(env->get_value(*name->as.symbol));
                    break;
                }

                case Opcode::STORE_NAME: {
                    const auto name = pop();
                    const auto val = pop();

                    if (name->type != ValueType::Symbol)
                        std::cout << "Error here!" << std::endl;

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

                    push(Value::make_integer(lhs->as.integer + rhs->as.integer, gc));
                    break;
                }

                case Opcode::MINUS: {
                    const auto rhs = pop();
                    const auto lhs = pop();

                    if (lhs->type != ValueType::Integer || rhs->type != ValueType::Integer)
                        throw std::runtime_error("Unexpected type for subtraction");

                    push(Value::make_integer(lhs->as.integer - rhs->as.integer, gc));
                    break;
                }

                case Opcode::MULTIPLY: {
                    const auto lhs = pop();
                    const auto rhs = pop();

                    if (lhs->type != ValueType::Integer || rhs->type != ValueType::Integer)
                        throw std::runtime_error("Unexpected type for multiplication");

                    push(Value::make_integer(lhs->as.integer * rhs->as.integer, gc));
                    break;
                }

                case Opcode::DIVIDE: {
                    const auto rhs = pop();
                    const auto lhs = pop();

                    if (lhs->type != ValueType::Integer || rhs->type != ValueType::Integer)
                        throw std::runtime_error("Unexpected type for division");

                    push(Value::make_integer(lhs->as.integer / rhs->as.integer, gc));
                    break;
                }

                case Opcode::JUMP: {
                    const auto jump_length = *reinterpret_cast<const std::int16_t*>(&chunk->code[++ip]);
                    ip++;
                    ip += jump_length;

                    break;
                }

                case Opcode::JUMP_IF_FALSE: {
                    const auto jump_length = *reinterpret_cast<const std::int16_t*>(&chunk->code[++ip]);
                    ip++;

                    const auto cond = top();
                    if (!cond->as_bool())
                        ip += jump_length;

                    break;
                }

                case Opcode::JUMP_IF_TRUE: {
                    const auto jump_length = *reinterpret_cast<const std::int16_t*>(&chunk->code[++ip]);
                    ip++;

                    const auto cond = top();
                    if (cond->as_bool())
                        ip += jump_length;

                    break;
                }

                case Opcode::CREATE_ENV: {
                    // DEPRECATED: REMOVE LATER
                    /**
                    const auto new_env = new Environment();
                    new_env->parent = env;
                    gc.track_env(new_env);
                    env = new_env;
                    */
                    break;
                }

                case Opcode::DESTROY_ENV: {
                    // DEPRECATED: REMOVE LATER
                    /**
                    if (env->parent == nullptr)
                        throw std::runtime_error("The global environment cannot be destroyed");

                    env = env->parent;
                    */
                    break;
                }

                case Opcode::CALL: {
                    auto num_args = static_cast<std::size_t>(chunk->code[++ip]);
                    const auto func = pop();

                    if (func->type != ValueType::Native_Function && func->type != ValueType::Closure)
                        throw std::runtime_error("Unexpected type for call, expected Native Function or Closure");

                    // Handle Native Calls
                    if (func->type == ValueType::Native_Function) {
                        std::vector<Value*> args(num_args);

                        for (int i = num_args - 1; i >= 0; --i) {
                            args[i] = pop();
                        }

                        push((*func->as.native_function)(args));
                    } else {
                        if (num_args != func->as.closure->num_args)
                            throw std::runtime_error(std::format("Function call expected {} arguments but it was called with {}",
                                func->as.closure->num_args, num_args));

                        // TODO: Handle tail call optimization
                        auto new_env = Environment::make_environment(gc);
                        new_env->parent = func->as.closure->captured_env;
                        run_with_env(func->as.closure->code_object, new_env);
                    }
                    break;
                }

                case Opcode::CLOSURE: {
                    const auto code_object = pop();
                    const auto num_args = static_cast<std::size_t>(chunk->code[++ip]);

                    if (code_object->type != ValueType::Code)
                        throw std::runtime_error(std::format("CLOSURE expected a code object, got {}", code_object->to_string()));

                    const auto closure = new Closure();
                    closure->code_object = code_object->as.code;
                    closure->num_args = num_args;
                    closure->captured_env = env;

                    push(Value::make_closure(closure, gc));
                    break;
                }

                default:
                    throw std::runtime_error("Illegal operation");
            }

            ip++;

            run_gc(env);
        }

        active_envs.erase(env);

        if (stack.empty())
            return global_nil;
        return top();
    }

    Value* VM::pop() {
        if (stack.empty())
            throw std::runtime_error("Stack is empty");

        const auto val = top();
        stack.erase(stack.end() - 1);
        return val;
    }

    Value* VM::top() const {
        return stack[stack.size() - 1];
    }

    void VM::push(Value *value) {
        stack.push_back(value);
    }
}

