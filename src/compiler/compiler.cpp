#include "compiler.hpp"

#include <array>
#include <cassert>

#include "vm/opcode.hpp"

namespace slisp {
    static std::array<std::uint8_t, 2> push_constant(Value *value, std::vector<Value*> &constants) {
        const auto id = add_constant(value, constants);
        return {static_cast<std::uint8_t>(Opcode::PUSH_CONST), id};
    }

    Chunk compile(const AST &ast) {
        Chunk chunk;

        chunk.code = compile_expression(ast, chunk.constants);
        return chunk;
    }

    std::vector<uint8_t> compile_expression(const AST &expr, std::vector<Value *> &constants) {
        std::vector<uint8_t> code;

        switch (expr.type) {
            case ExpressionType::INTEGER: {
                code.append_range(push_constant(Value::make_integer(expr.as.integer), constants));
                break;
            }

            case ExpressionType::STRING: {
                code.append_range(push_constant(Value::make_string(expr.as.string), constants));
                break;
            }

            case ExpressionType::LIST: {
                code = compile_list(expr, constants);
                break;
            }

            default:
                throw CompilerError("Unknown expression type");
        }

        return code;
    }

    std::vector<uint8_t> compile_list(const AST &expr, std::vector<Value*> &constants) {
        assert(expr.type == ExpressionType::LIST);

        const auto list = expr.as.list;

        std::vector<uint8_t> code;

        if (list->empty()) {
            const auto id = add_constant(Value::make_nil(), constants);
            code.push_back(static_cast<uint8_t>(Opcode::PUSH_CONST));
            code.push_back(id);
            return code;
        }

        // Handle Math operations
        if (list->front()->type == ExpressionType::SYMBOL && *list->front()->as.symbol == "+") {

            if (list->size() == 1) {
                code.append_range(push_constant(Value::make_integer(0), constants));
                return code;
            }

            code.append_range(compile_expression(*list->at(1), constants));
            if (list->size() > 2) {
                code.append_range(compile_expression(*list->at(2), constants));
                code.push_back(static_cast<uint8_t>(Opcode::PLUS));

                for (std::size_t i = 3; i < list->size(); ++i) {
                    code.append_range(compile_expression(*list->at(i), constants));
                    code.push_back(static_cast<uint8_t>(Opcode::PLUS));
                }
            }

            return code;
        }

        if (list->front()->type == ExpressionType::SYMBOL && *list->front()->as.symbol == "-") {
            if (list->size() == 1)
                throw CompilerError("The '-' operator expects at least one argument");

            if (list->size() == 2) {
                code.append_range(compile_expression(*list->at(1), constants));
                code.append_range(push_constant(Value::make_integer(0), constants));
                code.push_back(static_cast<uint8_t>(Opcode::MINUS));
            } else {
                code.append_range(compile_expression(*list->at(1), constants));
                for (std::size_t i = 2; i < list->size(); ++i) {
                    code.append_range(compile_expression(*list->at(i), constants));
                    code.push_back(static_cast<uint8_t>(Opcode::MINUS));
                }
            }

            return code;
        }

        if (list->front()->type == ExpressionType::SYMBOL && *list->front()->as.symbol == "*") {
            if (list->size() == 1) {
                code.append_range(push_constant(Value::make_integer(1), constants));
            } else {
                code.append_range(compile_expression(*list->at(1), constants));

                if (list->size() > 2) {
                    for (std::size_t i = 2; i < list->size(); ++i) {
                        code.append_range(compile_expression(*list->at(i), constants));
                        code.push_back(static_cast<uint8_t>(Opcode::MULTIPLY));
                    }
                }
            }

            return code;
        }

        if (list->front()->type == ExpressionType::SYMBOL && *list->front()->as.symbol == "/") {
            if (list->size() < 3)
                throw CompilerError("The '/' operator expects at least two arguments");

            code.append_range(compile_expression(*list->at(1), constants));
            for (std::size_t i = 2; i < list->size(); ++i) {
                code.append_range(compile_expression(*list->at(i), constants));
                code.push_back(static_cast<uint8_t>(Opcode::DIVIDE));
            }

            return code;
        }

        return code;
    }

    std::uint8_t add_constant(Value *value, std::vector<Value *> &constants) {
        constants.push_back(value);
        return constants.size() - 1;
    }
}
