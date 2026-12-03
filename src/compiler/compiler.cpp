#include "compiler.hpp"

#include <array>
#include <cassert>
#include <format>
#include <span>

#include "vm/runtime/opcode.hpp"
#include "vm/runtime/value.hpp"

namespace slisp {
    static std::array<std::uint8_t, 2> emit_push_constant(Value *value, std::vector<Value*> &constants) {
        const auto id = add_constant(value, constants);
        return {static_cast<std::uint8_t>(Opcode::PUSH_CONST), id};
    }

    static std::array<std::uint8_t, 3> emit_jump(const std::int16_t relative_jump) {
        std::array<std::uint8_t, 3> code{};
        code[0] = static_cast<std::uint8_t>(Opcode::JUMP);
        *reinterpret_cast<std::int16_t *>(code.data() + 1) = relative_jump;
        return code;
    }

    static std::array<std::uint8_t, 3> emit_jump_if_false(const std::int16_t relative_jump) {
        std::array<std::uint8_t, 3> code{};
        code[0] = static_cast<std::uint8_t>(Opcode::JUMP_IF_FALSE);
        *reinterpret_cast<std::int16_t *>(code.data() + 1) = relative_jump;
        return code;
    }

    static std::array<std::uint8_t, 3> emit_jump_if_true(const std::int16_t relative_jump) {
        std::array<std::uint8_t, 3> code{};
        code[0] = static_cast<std::uint8_t>(Opcode::JUMP_IF_TRUE);
        *reinterpret_cast<std::int16_t *>(code.data() + 1) = relative_jump;
        return code;
    }

    Chunk* compile(const AST &ast, GarbageCollector &gc) {
        const auto chunk = new Chunk(gc);

        chunk->code = compile_expression(ast, chunk->constants, gc);
        return chunk;
    }

    std::vector<uint8_t> compile_expression(const AST &expr, std::vector<Value *> &constants, GarbageCollector &gc) {
        std::vector<uint8_t> code;

        switch (expr.type) {
            case ExpressionType::INTEGER: {
                code.append_range(emit_push_constant(Value::make_integer(expr.as.integer, gc), constants));
                break;
            }

            case ExpressionType::BOOLEAN:
                code.append_range(emit_push_constant(Value::make_boolean(expr.as.boolean, gc), constants));
                break;

            case ExpressionType::STRING: {
                code.append_range(emit_push_constant(Value::make_string(*expr.as.string, gc), constants));
                break;
            }

            case ExpressionType::SYMBOL: {
                code.append_range(emit_push_constant(Value::make_symbol(*expr.as.symbol, gc), constants));
                code.push_back(static_cast<uint8_t>(Opcode::LOAD_NAME));
                break;
            }

            case ExpressionType::LIST: {
                code = compile_list(expr, constants, gc);
                break;
            }

            default:
                throw CompilerError(std::format("Unknown expression type at {}:{}", expr.position.line, expr.position.column));
        }

        return code;
    }

    std::vector<uint8_t> compile_list(const AST &expr, std::vector<Value*> &constants, GarbageCollector &gc) {
        assert(expr.type == ExpressionType::LIST);

        const auto list = expr.as.list;

        if (list->empty()) {
            std::vector<uint8_t> code;
            code.push_back(static_cast<uint8_t>(Opcode::PUSH_NIL));
            return code;
        }

        const auto &head = list->front();
        const auto args = std::span{list->data() + 1, list->size() - 1};
        if (head->type == ExpressionType::SPECIAL_FORM)
            return compile_special_form(head->as.special_form, args, constants, gc);


        return compile_function_call(*head, args, constants, gc);
    }

    std::vector<uint8_t> compile_special_form(const SpecialForm spf, const std::span<ASTPtr> args, std::vector<Value *> &constants,
        GarbageCollector &gc) {

        std::vector<uint8_t> code;

        switch (spf) {
            case SpecialForm::DEFINE: {

                if (args.size() != 2 && args.size() != 3)
                    throw CompilerError("The 'define' special form expects 2 or 3 arguments");

                if (args[0]->type != ExpressionType::SYMBOL)
                    throw CompilerError("The 'define' special form expects a symbol as the first argument");

                // Check for functions definition. Example: (define f (x y) (+ x y))
                if (args.size() == 3) {

                    if (args[1]->type != ExpressionType::LIST)
                        throw CompilerError("The 'define' special form for functions requires a list of parameters for the second argument");


                    auto *lambda_code = new Chunk(gc);
                    const auto num_args = args[1]->as.list->size();

                    lambda_code->code.append_range(compile_lambda(*args[1]->as.list, *args[2], lambda_code->constants, gc));
                    code.append_range(emit_push_constant(Value::make_code_object(lambda_code, gc), constants));
                    code.push_back(static_cast<uint8_t>(Opcode::CLOSURE));
                    code.push_back(static_cast<uint8_t>(num_args));
                }
                // Default usage for define. Example: (define x 2)
                else {
                    code.append_range(compile_expression(*args[1], constants, gc));
                }

                code.append_range(emit_push_constant(Value::make_symbol(*args[0]->as.symbol, gc), constants));
                code.push_back(static_cast<uint8_t>(Opcode::STORE_NAME));
                code.push_back(static_cast<uint8_t>(Opcode::PUSH_NIL));
                return code;
            }

            case SpecialForm::IF: {
                if (args.size() != 2 && args.size() != 3)
                    throw CompilerError("The 'if' special form expects two or three arguments");

                auto condition_code = compile_expression(*args[0], constants, gc);

                std::vector<uint8_t> true_code;
                true_code.push_back(static_cast<uint8_t>(Opcode::POP));
                true_code.append_range(compile_expression(*args[1], constants, gc));

                std::vector<std::uint8_t> false_code;
                false_code.push_back(static_cast<uint8_t>(Opcode::POP));
                if (args.size() == 3) {
                    false_code.append_range(compile_expression(*args[2], constants, gc));
                } else {
                    false_code.push_back(static_cast<uint8_t>(Opcode::PUSH_NIL));
                }

                true_code.append_range(emit_jump(false_code.size()));
                condition_code.append_range(emit_jump_if_false(true_code.size()));

                code.append_range(condition_code);
                code.append_range(true_code);
                code.append_range(false_code);

                return code;
            }

            case SpecialForm::DO: {
                if (args.empty())
                    throw CompilerError("The 'do' special form expects at least one argument");

                for (std::size_t i = 0; i < args.size(); ++i) {
                    code.append_range(compile_expression(*args[i], constants, gc));

                    if (i != args.size() - 1)
                        code.push_back(static_cast<uint8_t>(Opcode::POP));
                }

                return code;
            }

            case SpecialForm::LAMBDA: {
                if (args.size() != 2)
                    throw CompilerError("'lambda' expects exactly two arguments");

                const auto &argument_list = args[0];
                if (argument_list->type != ExpressionType::LIST)
                    throw CompilerError("The first argument for 'lambda' needs to be a list of symbols.");

                auto *lambda_code = new Chunk(gc);
                const auto num_args = argument_list->as.list->size();

                lambda_code->code.append_range(compile_lambda(*argument_list->as.list, *args[1], lambda_code->constants,gc));

                code.append_range(emit_push_constant(Value::make_code_object(lambda_code, gc), constants));
                code.push_back(static_cast<uint8_t>(Opcode::CLOSURE));
                code.push_back(static_cast<uint8_t>(num_args));

                return code;
            }

            case SpecialForm::AND: {
                if (args.empty()) {
                    code.append_range(emit_push_constant(Value::make_boolean(true, gc), constants));
                    return code;
                }

                // indexes to the int16 jump sizes in the code
                std::vector<std::size_t> jump_args;

                for (std::size_t i = 0; i < args.size(); ++i) {

                    if (i != 0)
                        code.push_back(static_cast<uint8_t>(Opcode::POP));

                    code.append_range(compile_expression(*args[i], constants, gc));

                    if (i != args.size() - 1) {
                        // as the jump argument we save the current position in the code
                        code.append_range(emit_jump_if_false(code.size() + 2));
                        jump_args.push_back(code.size() - 2);
                    }
                }

                // For each jump instruction we use the current position we saved and the full size of the code now
                // to calculate the relative jump distance and update the jump instruction with the correct jump distance
                for (std::size_t i = 0; i < jump_args.size(); ++i) {
                    auto *jump_arg = reinterpret_cast<std::int16_t*>(code.data() + jump_args[i]);
                    *jump_arg = code.size() - 1 - *jump_arg;
                }

                return code;
            }

            case SpecialForm::OR: {
                if (args.empty()) {
                    code.append_range(emit_push_constant(Value::make_boolean(false, gc), constants));
                    return code;
                }

                // Jump updated analogues to AND
                std::vector<std::size_t> jump_args;

                for (std::size_t i = 0; i < args.size(); ++i) {
                    if (i != 0)
                        code.push_back(static_cast<uint8_t>(Opcode::POP));

                    code.append_range(compile_expression(*args[i], constants, gc));

                    if (i != args.size() - 1) {
                        code.append_range(emit_jump_if_true(code.size() + 2));
                        jump_args.push_back(code.size() - 2);
                    }
                }

                for (std::size_t i = 0; i < jump_args.size(); ++i) {
                    auto *jump_arg = reinterpret_cast<std::int16_t*>(code.data() + jump_args[i]);
                    *jump_arg = code.size() - 1 - *jump_arg;
                }

                return code;
            }

            // Math Operations

            case SpecialForm::ADD: {
                if (args.empty()) {
                    code.append_range(emit_push_constant(Value::make_integer(0, gc), constants));
                    return code;
                }

                code.append_range(compile_expression(*args[0], constants, gc));
                if (args.size() > 1) {
                    code.append_range(compile_expression(*args[1], constants, gc));
                    code.push_back(static_cast<uint8_t>(Opcode::PLUS));

                    for (std::size_t i = 2; i < args.size(); ++i) {
                        code.append_range(compile_expression(*args[i], constants, gc));
                        code.push_back(static_cast<uint8_t>(Opcode::PLUS));
                    }
                }

                return code;
            }

            case SpecialForm::SUB: {
                if (args.empty())
                    throw CompilerError("The '-' operator expects at least one argument");

                if (args.size() == 1) {
                    code.append_range(emit_push_constant(Value::make_integer(0, gc), constants));
                    code.append_range(compile_expression(*args[0], constants, gc));
                    code.push_back(static_cast<uint8_t>(Opcode::MINUS));
                } else {
                    code.append_range(compile_expression(*args[0], constants, gc));
                    for (std::size_t i = 1; i < args.size(); ++i) {
                        code.append_range(compile_expression(*args[i], constants, gc));
                        code.push_back(static_cast<uint8_t>(Opcode::MINUS));
                    }
                }

                return code;
            }

            case SpecialForm::MUL: {
                if (args.empty()) {
                    code.append_range(emit_push_constant(Value::make_integer(1, gc), constants));
                } else {
                    code.append_range(compile_expression(*args[0], constants, gc));

                    if (args.size() > 1) {
                        for (std::size_t i = 1; i < args.size(); ++i) {
                            code.append_range(compile_expression(*args[i], constants, gc));
                            code.push_back(static_cast<uint8_t>(Opcode::MULTIPLY));
                        }
                    }
                }

                return code;
            }

            case SpecialForm::DIV: {
                if (args.size() < 2)
                    throw CompilerError("The '/' operator expects at least two arguments");

                code.append_range(compile_expression(*args[0], constants, gc));
                for (std::size_t i = 1; i < args.size(); ++i) {
                    code.append_range(compile_expression(*args[i], constants, gc));
                    code.push_back(static_cast<uint8_t>(Opcode::DIVIDE));
                }

                return code;
            }

            case SpecialForm::QUOTE: {
                if (args.size() != 1)
                    throw CompilerError("The 'quote' special form requires exactly one argument");

                const auto quoted_val = compile_ast_to_value(*args[0], gc);
                code.append_range(emit_push_constant(quoted_val, constants));
                return code;
            }

            default: {
                throw CompilerError("Special Form not implemented");
            }
        }

        throw CompilerError("NOT IMPLEMENTED");
    }

    std::vector<uint8_t> compile_function_call(const AST &head, const std::span<ASTPtr> args, std::vector<Value *> &constants,
        GarbageCollector &gc) {
        std::vector<uint8_t> code;

        for (auto &arg : args) {
            code.append_range(compile_expression(*arg, constants, gc));
        }

        code.append_range(compile_expression(head, constants, gc));
        code.push_back(static_cast<uint8_t>(Opcode::CALL));
        code.push_back(static_cast<uint8_t>(args.size()));

        return code;
    }

    std::vector<uint8_t> compile_lambda(const std::span<ASTPtr> args, const AST &epr, std::vector<Value *> &constants,
        GarbageCollector &gc) {
        std::vector<uint8_t> code;

        for (const auto &arg : args) {
            if (arg->type != ExpressionType::SYMBOL)
                throw CompilerError(std::format("Argument for lambda expression must be a symbol; at {}:{}",
                    arg->position.line, arg->position.column));
        }

        for (int i = args.size() - 1; i >= 0; --i) {
            code.append_range(emit_push_constant(Value::make_symbol(*args[i]->as.symbol, gc), constants));
            code.push_back(static_cast<uint8_t>(Opcode::STORE_NAME));
        }

        code.append_range(compile_expression(epr, constants, gc));

        return code;
    }

    Value* compile_ast_to_value(const AST &expr, GarbageCollector &gc) {

        switch (expr.type) {
            case ExpressionType::SYMBOL:
                return Value::make_symbol(*expr.as.symbol, gc);
            case ExpressionType::INTEGER:
                return Value::make_integer(expr.as.integer, gc);
            case ExpressionType::BOOLEAN:
                return Value::make_boolean(expr.as.boolean, gc);
            case ExpressionType::STRING:
                return Value::make_string(*expr.as.string, gc);
            case ExpressionType::SPECIAL_FORM:
                return Value::make_symbol(*expr.as.symbol, gc);
            case ExpressionType::LIST: {
                const auto vals = new std::vector<Value*>;
                for (auto &arg : *expr.as.list) {
                    vals->push_back(compile_ast_to_value(*arg, gc));
                }
                return Value::make_list(vals, gc);
            }
        }

        throw CompilerError(std::format("Unknown expression type at {}:{}", expr.position.line, expr.position.column));
    }

    std::uint8_t add_constant(Value *value, std::vector<Value *> &constants) {
        constants.push_back(value);
        return constants.size() - 1;
    }
}
