#include "environment.hpp"

#include <format>

namespace slisp {
    Environment::Environment(Environment *parent, GarbageCollector &gc) : parent(parent), marked(false) {
        gc.track_env(this);
    }

    Value* Environment::get_value(const std::string &name) {
        const auto result = symbols.find(name);
        if (result != symbols.end())
            return result->second;

        if (parent != nullptr)
            return parent->get_value(name);

        throw std::runtime_error(std::format("Undefined symbol '{}'", name));
    }
}
