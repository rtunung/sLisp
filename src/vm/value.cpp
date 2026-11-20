#include "value.hpp"

namespace slisp {
    std::string Value::to_string() {
        switch (type) {
            case ValueType::Integer:
                return std::to_string(as.integer);

            default:
                return "Not implemented";
        }
    }

    Value * Value::make_integer(const std::int64_t integer) {
        const auto val = new Value();
        val->type = ValueType::Integer;
        val->as.integer = integer;
        return val;
    }
}
