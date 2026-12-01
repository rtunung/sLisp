#include "base.hpp"

#include <unordered_map>

namespace slisp {

    static auto make_comparison_fn(const std::string &name, const std::function<bool(std::int64_t, std::int64_t)>& op, GarbageCollector &gc) {
        return new NativeFunction([name, op, &gc](const std::span<Value*> args) {
            for (const auto& arg : args) {
                if (arg->type != ValueType::Integer)
                    throw std::runtime_error("'" + name + "' expects integer arguments");
            }
            if (args.empty())
                throw std::runtime_error("'" + name + "' expects at least one argument");

            for (int i = 0; i < args.size() - 1; i++) {
                if (!op(args[i]->as.integer, args[i+1]->as.integer))
                    return Value::make_boolean(false, gc);
            }
            return Value::make_boolean(true, gc);
        });
    }

    void register_builtin_base(Environment &env, GarbageCollector &gc) {
        const auto eq = new NativeFunction([&gc](const std::span<Value*> args) {
            if (args.size() < 2)
                throw std::runtime_error("'eq?' expects at least two arguments");

            for (int i = 0; i < args.size() -1; i++) {
                if (!Value::equal(*args[i], *args[i+1]))
                    return Value::make_boolean(false, gc);
            }

            return Value::make_boolean(true, gc);
        });
        env.symbols["eq?"] = Value::make_native_function(eq, gc);

        // Usage:
        env.symbols["<"] = Value::make_native_function(make_comparison_fn("<", std::less<>(), gc), gc);
        env.symbols[">"] = Value::make_native_function(make_comparison_fn(">", std::greater<>(), gc), gc);
        env.symbols["<="] = Value::make_native_function(make_comparison_fn("<=", std::less_equal<>(), gc), gc);
        env.symbols[">="] = Value::make_native_function(make_comparison_fn(">=", std::greater_equal<>(), gc), gc);
        env.symbols["="] = Value::make_native_function(make_comparison_fn("=", std::equal_to<>(), gc), gc);

        const auto not_ = new NativeFunction([&gc](const std::span<Value*> args) {
            if (args.size() != 1)
                throw std::runtime_error("'not' expects exactly one argument");

            return Value::make_boolean(!args[0]->as_bool(), gc);
        });
        env.symbols["not"] = Value::make_native_function(not_, gc);

    }
}
