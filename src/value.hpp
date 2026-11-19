#pragma once

#include <functional>
#include <span>
#include <string>

#include <gmpxx.h>

namespace slisp {

    constexpr std::size_t STRING_NUMBER_COPY_BUFFER_SIZE = 512;


    enum class ValueType {
        SYMBOL,
        NUMBER,
        STRING,
        BUILTIN_FUNCTION,
        CLOSURE, // TODO: Later
        SPECIAL_FORM,
        CONS,
        NIL,
    };

    std::string type_to_string(ValueType type);

    enum class SpecialForm {
        DEFINE,
        SET,
        IF,
        IF_ELSE,
        DO,
        WHILE,
        QUOTE,
        LAMBDA,
    };

    struct Value;

    typedef std::function<Value*(std::span<Value*>)> ValueFunction;

    struct ConsCell {
        Value *car, *cdr;
    };

    struct Value {

        Value();

        // For garbage collector
        bool marked;

        ValueType type;
        union {
            mpq_class *number;
            std::string *string;
            SpecialForm special_form;
            ConsCell *cons;
            ValueFunction *function;
        } value;

        std::string to_string() const;
    };

    std::vector<Value*> gather_list_value(const Value *value);

    std::string special_form_to_string(SpecialForm form);
    std::string cons_cells_to_string(const ConsCell *cons);

    void destroy_value(const Value *value);

    // Tracker for all values; used by the garbage collector
    inline std::vector<Value*> all_values;

    // Create Values
    Value* create_value_special(SpecialForm special);
    Value* create_value_number(std::string_view number_str);
    Value* create_value_number(int number);
    Value* create_value_string(std::string_view string);
    Value* create_value_symbol(std::string_view symbol);
    Value* create_value_builtin_function(ValueFunction *function);
    Value* create_value_cons(Value *car, Value *cdr);
    Value* create_value_nil();

}
