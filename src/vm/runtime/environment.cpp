#include "environment.hpp"

#include <format>

namespace slisp {
    Environment::Environment() : parent(nullptr) {
    }

    Value* Environment::get_value(const std::string &name) {
        const auto result = symbols.find(name);
        if (result != symbols.end())
            return result->second;

        if (parent != nullptr)
            return parent->get_value(name);

        throw std::runtime_error(std::format("Undefined symbol '{}'", name));
    }

    Environment* Environment::make_environment(GarbageCollector &gc) {
        auto env = new Environment();
        gc.track_env(env);
        return env;
    }
}
