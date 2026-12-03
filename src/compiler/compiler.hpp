#pragma once
#include <span>

#include "parser/ast.hpp"
#include "vm/runtime/chunk.hpp"

namespace slisp {

    class CompilerError : public std::runtime_error {
        public:
        explicit CompilerError(std::string const &message) : runtime_error(message) {};
    };

    Chunk* compile(const AST &ast, GarbageCollector &gc);

    std::vector<uint8_t> compile_expression(const AST &expr, std::vector<Value*> &constants, GarbageCollector &gc);
    std::vector<uint8_t> compile_list(const AST &expr, std::vector<Value*> &constants, GarbageCollector &gc);
    std::vector<uint8_t> compile_special_form(SpecialForm spf, std::span<ASTPtr> args, std::vector<Value*> &constants, GarbageCollector &gc);
    std::vector<uint8_t> compile_function_call(const AST &head, std::span<ASTPtr> args, std::vector<Value*> &constants, GarbageCollector &gc);
    std::vector<uint8_t> compile_lambda(std::span<ASTPtr> args, const AST &epr, std::vector<Value*> &constants, GarbageCollector &gc);

    Value* compile_ast_to_value(const AST &expr, GarbageCollector &gc);

    std::uint8_t add_constant(Value* value, std::vector<Value*> &constants);
}
