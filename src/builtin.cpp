#include "builtin.hpp"

#include <format>

#include "evaluation.hpp"

namespace slisp {

    static void check_arg_types(const std::span<Value*> args, const ValueType expected) {
        for (const auto &arg : args) {
            if (arg->type != expected)
                throw EvaluationError(std::format("Expected argument to be of type '{}', actual type is '{}'",
                    type_to_string(expected), type_to_string(arg->type)));
        }
    }

    void register_math_operators(Environment *env) {

        auto *plus = new ValueFunction([](const std::span<Value*> args) {
            check_arg_types(args, ValueType::NUMBER);

            const auto sum = create_value_number(0);

            for (const auto &arg : args) {
                *sum->value.number += *arg->value.number;
            }

            return sum;
        });
        env->add_value("+", create_value_builtin_function(plus));

        auto *minus = new ValueFunction([](const std::span<Value*> args) {
            check_arg_types(args, ValueType::NUMBER);

            if (args.size() == 1) {
                Value* result = create_value_number(0);
                *result->value.number = -*args[0]->value.number;
                return result;
            }

            const auto diff = create_value_number("0");
            *diff->value.number = *args[0]->value.number;

            for (std::size_t i = 1; i < args.size(); ++i) {
                *diff->value.number -= *args[i]->value.number;
            }

            return diff;
        });
        env->add_value("-", create_value_builtin_function(minus));


        auto *multiply = new ValueFunction([](const std::span<Value*> args) {
            check_arg_types(args, ValueType::NUMBER);

            const auto prod = create_value_number(1);

            for (const auto &arg : args) {
                *prod->value.number *= *arg->value.number;
            }

            return prod;
        });
        env->add_value("*", create_value_builtin_function(multiply));

        auto *divide = new ValueFunction([](const std::span<Value*> args) {
            check_arg_types(args, ValueType::NUMBER);

            if (args.size() == 1) {
                const auto result = create_value_number(1);
                *result->value.number /= *args[0]->value.number;
                return result;
            }

            if (args.empty()) {
                throw EvaluationError("Division requites at least one argument");
            }

            const auto result = create_value_number(0);
            *result->value.number = *args[0]->value.number;

            for (std::size_t i = 1; i < args.size(); ++i) {
                *result->value.number /= *args[i]->value.number;
            }

            return result;
        });
        env->add_value("/", create_value_builtin_function(divide));
    }

}
