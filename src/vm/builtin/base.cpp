#include "base.hpp"

#include <format>
#include <ranges>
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
        // Value Equality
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

        // Numeric Comparisons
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

        // List Operations
        const auto car = new NativeFunction([&gc](const std::span<Value*> args) {
            if (args.size() != 1)
                throw std::runtime_error("'car' expects exactly one argument");
            if (args[0]->type != ValueType::List)
                throw std::runtime_error("'car' expects a list argument");
            if (args[0]->as.list->empty())
                throw std::runtime_error("'car' expects a list with at least one item");

            return args[0]->as.list->front();
        });
        env.symbols["car"] = Value::make_native_function(car, gc);

        const auto cdr = new NativeFunction([&gc](const std::span<Value*> args) {
            if (args.size() != 1)
                throw std::runtime_error("'cdr' expects exactly one argument");
            if (args[0]->type != ValueType::List)
                throw std::runtime_error("'cdr' expects a list argument");
            if (args[0]->as.list->empty())
                throw std::runtime_error("'cdr' expects a list with at least one item");

            const auto result = new std::vector<Value*>(args[0]->as.list->begin() + 1, args[0]->as.list->end());
            return Value::make_list(result, gc);
        });
        env.symbols["cdr"] = Value::make_native_function(cdr, gc);

        const auto cons = new NativeFunction([&gc](const std::span<Value*> args) {
            if (args.size() != 2)
                throw std::runtime_error("'cons' expects exactly two arguments");
            if (args[1]->type != ValueType::List)
                throw std::runtime_error("'cons' expects a list as the second argument");

            const auto result = new std::vector(*args[1]->as.list);
            result->insert(result->begin(), args[0]);

            return Value::make_list(result, gc);
        });
        env.symbols["cons"] = Value::make_native_function(cons, gc);

        const auto nth = new NativeFunction([&gc](const std::span<Value*> args) {
           if (args.size() != 2)
               throw std::runtime_error("'nth' expects exactly two arguments");
            if (args[0]->type != ValueType::Integer)
                throw std::runtime_error("'nth' expects an integer as the first argument");
            if (args[1]->type != ValueType::List)
                throw std::runtime_error("'nth' expects a list as the second argument");

            const auto index = args[0]->as.integer;
            if (index < 0 || index >= args[1]->as.list->size())
                throw std::runtime_error(std::format("Invalid index argument for function 'nth'", std::to_string(index)));

            return args[1]->as.list->at(index);
        });
        env.symbols["nth"] = Value::make_native_function(nth, gc);

        const auto list = new NativeFunction([&gc](const std::span<Value*> args) {
           const auto values = new std::vector<Value*>();
            for (const auto& arg : args)
                values->push_back(arg);

            return Value::make_list(values, gc);
        });
        env.symbols["list"] = Value::make_native_function(list, gc);

        const auto append = new NativeFunction([&gc](const std::span<Value*> args) {
            for (const auto& arg : args)
                if (arg->type != ValueType::List)
                    throw std::runtime_error("'append' lists as arguments");

            const auto values = new std::vector<Value*>();
            for (const auto& arg : args)
                values->append_range(*arg->as.list);

            return Value::make_list(values, gc);
        });
        env.symbols["append"] = Value::make_native_function(append, gc);
    }
}