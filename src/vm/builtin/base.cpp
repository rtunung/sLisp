#include "base.hpp"

namespace slisp {

    static auto make_comparison_fn(const std::string &name, const std::function<bool(std::int64_t, std::int64_t)>& op) {
        return new NativeFunction([name, op](const std::span<Value*> args) {
            for (const auto& arg : args) {
                if (arg->type != ValueType::Integer)
                    throw std::runtime_error("'" + name + "' expects integer arguments");
            }
            if (args.empty())
                throw std::runtime_error("'" + name + "' expects at least one argument");

            for (int i = 0; i < args.size() - 1; i++) {
                if (!op(args[i]->as.integer, args[i+1]->as.integer))
                    return Value::make_boolean(false);
            }
            return Value::make_boolean(true);
        });
    }

    void register_builtin_base(Environment &env) {
        const auto eq = new NativeFunction([](const std::span<Value*> args) {
            if (args.size() < 2) {}
                throw std::runtime_error("'eq?' expects at least two argument");

            for (int i = 0; i < args.size() -1; i++) {
                if (!Value::equal(*args[i], *args[i+1]))
                    return Value::make_boolean(false);
            }

            return Value::make_boolean(true);
        });
        env.symbols["eq?"] = Value::make_native_function(eq);

        // Usage:
        env.symbols["<"] = Value::make_native_function(make_comparison_fn("<", std::less<>()));
        env.symbols[">"] = Value::make_native_function(make_comparison_fn(">", std::greater<>()));
        env.symbols["<="] = Value::make_native_function(make_comparison_fn("<=", std::less_equal<>()));
        env.symbols[">="] = Value::make_native_function(make_comparison_fn(">=", std::greater_equal<>()));
        env.symbols["="] = Value::make_native_function(make_comparison_fn("=", std::equal_to<>()));

        const auto not_ = new NativeFunction([](const std::span<Value*> args) {
            if (args.size() != 1)
                throw std::runtime_error("'not' expects exactly one argument");

            return Value::make_boolean(!args[0]->as_bool());
        });
        env.symbols["not"] = Value::make_native_function(not_);
    }
}
