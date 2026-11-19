#include "evaluation.hpp"

#include <cassert>
#include <format>

#include "parser.hpp"

namespace slisp {
    EvaluationError::EvaluationError(const std::string &message) : std::runtime_error(message) {}

    std::vector<Value *> evaluate_string(const std::string &str, Environment *env) {
        const Lexer lexer{str};
        Parser parser{lexer};

        std::vector<Value*> values;

        auto parsed_value = parser.next();
        while (parsed_value != nullptr) {
            auto result = eval_value(parsed_value, env);
            values.push_back(result);
            parsed_value = parser.next();
        }

        return values;
    }

    Value* eval_value(Value *value, Environment *env) {

        switch (value->type) {
            case ValueType::NUMBER:
            case ValueType::STRING:
            case ValueType::BUILTIN_FUNCTION:
            case ValueType::CLOSURE:
            case ValueType::SPECIAL_FORM:
            case ValueType::NIL:
                return value;

            case ValueType::SYMBOL: {
                const auto result = env->get_value(*value->value.string);
                if (result == nullptr)
                    throw EvaluationError(std::format("Undefined symbol '{}'", *value->value.string));
                return result;
            }

            case ValueType::CONS:
                return eval_cons(value, env);
        }

        // This should not happen
        throw ParserError("Unexpected Value Type");
    }

    Value* eval_cons(const Value *value, Environment *env) {
        assert(value->type == ValueType::CONS);

        const auto head = eval_value(value->value.cons->car, env);
        auto args = gather_list_value(value->value.cons->cdr);

        if (head->type == ValueType::SPECIAL_FORM) {
            return eval_special_form(head->value.special_form, args, env);
        }

        if (head->type == ValueType::BUILTIN_FUNCTION) {
            eval_span(args, env);
            return (*head->value.function)(args);
        }

        if (head->type == ValueType::CLOSURE) {
            throw EvaluationError("Closures are not implemented yet");
        }

        throw EvaluationError(std::format("Invalid type '{}' at the head of list", type_to_string(head->type)));
    }

    Value* eval_special_form(const SpecialForm form, const std::span<Value*> args, Environment *env) {
        switch (form) {
            case SpecialForm::DEFINE:
                if (args.size() != 2)
                    throw EvaluationError(std::format(
                        "Unexpected number of arguments for 'define', expected 2 got {}", args.size()));

                if (args[0]->type != ValueType::SYMBOL)
                    throw EvaluationError(std::format("Invalid type for the first argument of 'define', expected symbol got {}",
                        type_to_string(args[0]->type)));

                args[1] = eval_value(args[1], env);
                env->add_value(*args[0]->value.string, args[1]);
                return create_value_nil();

            default:
                throw EvaluationError(std::format("Special Form {} is not implemented", special_form_to_string(form)));
        }

    }

    void eval_span(std::span<Value*> vals, Environment *env) {
        for (auto &val : vals) {
            val = eval_value(val, env);
        }
    }
}
