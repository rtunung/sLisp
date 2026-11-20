#include "compiler.hpp"

#include <cassert>

#include "vm/opcode.hpp"

namespace slisp {
    Chunk compile(const AST &ast) {
        Chunk chunk;

        chunk.code = compile_expression(ast, chunk.constants);
        return chunk;
    }

    std::vector<uint8_t> compile_expression(const AST &expr, std::vector<Value *> &constants) {
        std::vector<uint8_t> code;

        switch (expr.type) {
            case ExpressionType::INTEGER: {
                constants.push_back(Value::make_integer(expr.as.integer));
                const auto id = constants.size() - 1;
                code.push_back(static_cast<uint8_t>(Opcode::PUSH_CONST));
                code.push_back(id);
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
            return code;
        }
        // Handle Math operations
        if ( list->front()->type == ExpressionType::SYMBOL && *list->front()->as.symbol == "+") {
            if (list->size() == 2) {
                code.append_range(compile_expression(*list->at(1), constants));
            } else {
                code.append_range(compile_expression(*list->at(1), constants));
                code.append_range(compile_expression(*list->at(2), constants));
                code.push_back(static_cast<uint8_t>(Opcode::PLUS));

                for (std::size_t i = 3; i < list->size(); ++i) {
                    code.append_range(compile_expression(*list->at(i), constants));
                    code.push_back(static_cast<uint8_t>(Opcode::PLUS));
                }
            }
        }

        return code;
    }

    std::uint8_t add_constant(Value *value, std::vector<Value *> &constants) {
        constants.push_back(value);
        return constants.size() - 1;
    }
}
