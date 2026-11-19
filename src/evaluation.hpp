#pragma once

#include "environment.hpp"
#include "value.hpp"

namespace slisp {

    class EvaluationError : public std::runtime_error {
        public:
         explicit EvaluationError(const std::string &message);
    };

    std::vector<Value*> evaluate_string(const std::string &str, Environment *env);
    Value* eval_value(Value* value, Environment *env);

    Value* eval_cons(const Value* value, Environment *env);

    Value* eval_special_form(SpecialForm form, std::span<Value*> args, Environment *env);

    void eval_span(std::span<Value*> vals, Environment *env);

}
