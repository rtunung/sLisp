#include "util.hpp"

int eval_int(VM& vm, const std::string& source) {
    const auto result = vm.run_string(source);
    if (!result || result->type != ValueType::Integer) {
        throw std::runtime_error("Expected Integer result from: " + source);
    }
    return result->as.integer;
}
