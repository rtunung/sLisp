#include "value.hpp"

#include <cassert>
#include <format>
#include <sstream>

namespace slisp {
    std::string type_to_string(const ValueType type) {
        switch (type) {
            case ValueType::SYMBOL:
                return "Symbol";
            case ValueType::STRING:
                return "String";
            case ValueType::BUILTIN_FUNCTION:
                return "BuiltinFunction";
            case ValueType::CLOSURE:
                return "Closure";
            case ValueType::SPECIAL_FORM:
                return "SpecialForm";
            case ValueType::CONS:
                return "Cons";
            case ValueType::NIL:
                return "Nil";
            case ValueType::NUMBER:
                return "Number";
        }

        return "Undefined type";
    }

    Value::Value() : marked(false), type(ValueType::NIL), value(0) {
        all_values.push_back(this);
    }

    std::string Value::to_string() const {
        switch (type) {
            case ValueType::NIL:
                return "nil";
            case ValueType::SYMBOL:
                return *value.string;
            case ValueType::STRING:
                return std::format("\"{}\"", *value.string);
            case ValueType::NUMBER:
                return value.number->get_str();
            case ValueType::BUILTIN_FUNCTION:
                return std::format("<builtin_function:{}>", reinterpret_cast<std::uint64_t>(value.function));
            case ValueType::CLOSURE:
                return "Not yet implemented";
            case ValueType::SPECIAL_FORM:
                return special_form_to_string(value.special_form);
            case ValueType::CONS:
                return cons_cells_to_string(value.cons);
        }
        return "False Value Type";
    }

    std::vector<Value *> gather_list_value(const Value *value) {
        std::vector<Value *> values;
        auto current_value = value;

        while (current_value != nullptr && current_value->type == ValueType::CONS) {
            values.push_back(current_value->value.cons->car);
            current_value = current_value->value.cons->cdr;
        }

        return values;
    }

    std::string special_form_to_string(const SpecialForm form) {
        switch (form) {
            case SpecialForm::DEFINE:
                return "define";
            case SpecialForm::LAMBDA:
                return "lambda";
            case SpecialForm::DO:
                return "do";
            case SpecialForm::IF:
                return "if";
            case SpecialForm::IF_ELSE:
                return "if-else";
            case SpecialForm::SET:
                return "set";
            case SpecialForm::WHILE:
                return "while";
            case SpecialForm::QUOTE:
                return "quote";
        }

        return "False special form";
    }

    std::string cons_cells_to_string(const ConsCell *cons) {

        std::stringstream ss;
        auto current_cons = cons;

        if (cons->car->type == ValueType::SPECIAL_FORM && cons->car->value.special_form == SpecialForm::QUOTE) {
            auto next = cons->cdr;
            if (next != nullptr && next->type == ValueType::CONS
                && next->value.cons->car != nullptr) {
                next = next->value.cons->car;
                if (next->type == ValueType::SYMBOL) {
                    ss << "'";
                    ss << next->to_string();
                    return ss.str();
                }

                if ( next->type != ValueType::CONS) {
                    return next->to_string();
                }
            }

            ss << "'";
            current_cons = next->value.cons;
        }

        ss << "(";

        bool first = true;
        while (current_cons != nullptr) {

            if (!first)
                ss << " ";
            else
                first = false;

            ss << current_cons->car->to_string();
            const auto next_val = current_cons->cdr;

            if (next_val == nullptr || next_val->type == ValueType::NIL) {;
                break;
            }

            if (next_val->type == ValueType::CONS) {
                current_cons = next_val->value.cons;
            } else {
                break;
            }
        }

        ss << ")";

        return ss.str();
    }

    void destroy_value(const Value *value) {
        if (value->type == ValueType::STRING || value->type == ValueType::SYMBOL)
            delete value->value.string;

        if (value->type == ValueType::BUILTIN_FUNCTION)
            delete value->value.function;

        if (value->type == ValueType::CONS)
            delete value->value.cons;

        if (value->type == ValueType::NUMBER)
            delete value->value.number;

        delete value;
    }

    Value* create_value_special(const SpecialForm special) {
        const auto val = new Value();
        val->type = ValueType::SPECIAL_FORM;
        val->value.special_form = special;
        return val;
    }

    Value* create_value_number(const std::string_view number_str) {

        const auto val = new Value();
        val->type = ValueType::NUMBER;

        if (number_str.size() >= STRING_NUMBER_COPY_BUFFER_SIZE) {
            val->value.number = new mpq_class(std::string(number_str), 10);
            return val;
        }

        // If the number string is small enough, we copy it to the stack and then use it construct the mpq_class
        // This avoids a heap allocation!
        std::array<char, STRING_NUMBER_COPY_BUFFER_SIZE> number_str_buffer{};
        std::memcpy(number_str_buffer.data(), number_str.data(), number_str.size());
        number_str_buffer[number_str.size()] = '\0';

        val->value.number = new mpq_class(number_str_buffer.data(), 10);
        return val;
    }

    Value * create_value_number(const int number) {
        const auto val = new Value();
        val->type = ValueType::NUMBER;
        val->value.number = new mpq_class(number);
        return val;
    }

    Value* create_value_string(const std::string_view string) {
        auto *new_string = new std::string();

        for (std::size_t i = 0; i < string.size(); ++i) {
            if (string[i] == '\\' && i + 1 < string.size()) {
                i++;
                switch (string[i]) {
                    case 'n':
                        new_string->append("\n");
                        break;
                    case 'r':
                        new_string->append("\r");
                        break;
                    case 't':
                        new_string->append("\t");
                        break;
                    case '\\':
                        new_string->append("\\");
                        break;
                    default:
                        new_string->push_back(string[i]);
                }
            } else {
                new_string->push_back(string[i]);
            }
        }

        auto* value = new Value();
        value->type = ValueType::STRING;
        value->value.string = new_string;
        return value;
    }

    Value* create_value_symbol(const std::string_view symbol) {
        auto* value = new Value();
        value->type = ValueType::SYMBOL;
        value->value.string = new std::string(symbol);
        return value;
    }

    Value* create_value_builtin_function(ValueFunction *function) {
        auto *value = new Value();
        value->type = ValueType::BUILTIN_FUNCTION;
        value->value.function = function;
        return value;
    }

    Value* create_value_cons(Value *car, Value *cdr) {
        auto *cons = new ConsCell();
        cons->car = car;
        cons->cdr = cdr;

        auto* value = new Value();
        value->type = ValueType::CONS;
        value->value.cons = cons;
        return value;
    }

    Value* create_value_nil() {
        auto *value = new Value();
        value->type = ValueType::NIL;
        return value;
    }
}
