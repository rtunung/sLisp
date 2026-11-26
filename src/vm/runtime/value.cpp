#include "value.hpp"

#include <format>

namespace slisp {

    std::string Value::to_string() const {
        switch (type) {
            case ValueType::Integer:
                return std::to_string(as.integer);

            case ValueType::String:
                return std::format("\"{}\"", *as.string);

            case ValueType::Symbol:
                return *as.symbol;

            case ValueType::Nil:
                return "nil";

            case ValueType::Boolean:
                return as.boolean ? "#t" : "#f";

            case ValueType::Native_Function:
                return "<native function>";

            case ValueType::Code:
                return "<code chunk>";

            case ValueType::Closure: {
                return std::format("<closure; args: {}>", as.closure->num_args);
            }

            default:
                return "Not implemented";
        }
    }

    bool Value::as_bool() const {
        if (type == ValueType::Nil || (type == ValueType::Boolean && !as.boolean))
            return false;
        return true;
    }

    bool Value::equal(const Value &a, const Value &b) {
        if (&a == &b)
            return true;

        if (a.type != b.type)
            return false;

        switch (a.type) {
            case ValueType::Integer:
                return a.as.integer == b.as.integer;
            case ValueType::String:
                return a.as.string == b.as.string;
            case ValueType::Symbol:
                return a.as.symbol == b.as.symbol;
            case ValueType::Nil:
                return true;

            // All other types like closures and lists are treated as references and are handled by the reference comparison
            default:
                return false;
        }
    }

    Value * Value::make_integer(const std::int64_t integer) {
        const auto val = new Value();
        val->type = ValueType::Integer;
        val->as.integer = integer;
        return val;
    }

    Value * Value::make_boolean(const bool boolean) {
        const auto val = new Value();
        val->type = ValueType::Boolean;
        val->as.boolean = boolean;
        return val;
    }

    Value* Value::make_string(const std::string &string) {
        const auto val = new Value();
        val->type = ValueType::String;
        val->as.string = new std::string(string);
        return val;
    }

    Value * Value::make_symbol(const std::string &symbol) {
        const auto val = new Value();
        val->type = ValueType::Symbol;
        val->as.symbol = new std::string(symbol);
        return val;
    }

    Value * Value::make_native_function(NativeFunction *native_function) {
        const auto val = new Value();
        val->type = ValueType::Native_Function;
        val->as.native_function = native_function;
        return val;
    }

    Value * Value::make_code_object(Chunk *code_object) {
        const auto val = new Value();
        val->type = ValueType::Code;
        val->as.code = code_object;
        return val;
    }

    Value * Value::make_closure(Closure *closure) {
        const auto val = new Value();
        val->type = ValueType::Closure;
        val->as.closure = closure;
        return val;
    }

    Value * Value::make_nil() {
        const auto val = new Value();
        val->type = ValueType::Nil;
        return val;
    }
}
