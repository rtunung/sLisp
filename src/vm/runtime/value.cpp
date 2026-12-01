#include "value.hpp"

#include <format>

namespace slisp {
    Closure::~Closure() {
        // DO not delete code!!
        // Do not delete env!!!
        // They might still be in use! And the GC will handle it!
    }

    Value::~Value() {
        switch (type) {
            case ValueType::Integer:
                break;
            case ValueType::String:
                delete as.string;
                break;
            case ValueType::Symbol:
                delete as.symbol;
                break;
            case ValueType::Nil:
                break;
            case ValueType::Boolean:
                break;
            case ValueType::Closure:
                delete as.closure;
                break;
            case ValueType::Code:
                // Code blocks are handled by the GC, DO NOT TOUCH!
                break;
            case ValueType::Native_Function:
                delete as.native_function;
                break;
            case ValueType::List: {
                // Only delete the vector!
                // Do not delete members of the list! The GC is going to handle that!
                delete as.list;
                break;
            }
        }
    }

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

    Value * Value::make_integer(const std::int64_t integer, GarbageCollector &gc) {
        const auto val = new Value();
        val->type = ValueType::Integer;
        val->as.integer = integer;
        gc.track_value(val);
        return val;
    }

    Value * Value::make_boolean(const bool boolean, GarbageCollector &gc) {
        const auto val = new Value();
        val->type = ValueType::Boolean;
        val->as.boolean = boolean;
        gc.track_value(val);
        return val;
    }

    Value* Value::make_string(const std::string &string, GarbageCollector &gc) {
        const auto val = new Value();
        val->type = ValueType::String;
        val->as.string = new std::string(string);
        gc.track_value(val);
        return val;
    }

    Value * Value::make_symbol(const std::string &symbol, GarbageCollector &gc) {
        const auto val = new Value();
        val->type = ValueType::Symbol;
        val->as.symbol = new std::string(symbol);
        gc.track_value(val);
        return val;
    }

    Value * Value::make_list(std::vector<Value *> *list, GarbageCollector &gc) {
        const auto val = new Value();
        val->type = ValueType::List;
        val->as.list = list;
        gc.track_value(val);
        return val;
    }

    Value * Value::make_native_function(NativeFunction *native_function, GarbageCollector &gc) {
        const auto val = new Value();
        val->type = ValueType::Native_Function;
        val->as.native_function = native_function;
        gc.track_value(val);
        return val;
    }

    Value * Value::make_code_object(Chunk *code_object, GarbageCollector &gc) {
        const auto val = new Value();
        val->type = ValueType::Code;
        val->as.code = code_object;
        gc.track_value(val);
        return val;
    }

    Value * Value::make_closure(Closure *closure, GarbageCollector &gc) {
        const auto val = new Value();
        val->type = ValueType::Closure;
        val->as.closure = closure;
        gc.track_value(val);
        return val;
    }

    Value * Value::make_nil(GarbageCollector &gc) {
        const auto val = new Value();
        val->type = ValueType::Nil;
        gc.track_value(val);
        return val;
    }
}
