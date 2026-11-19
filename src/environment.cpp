#include "environment.hpp"

namespace slisp {

    Environment::Environment(Environment *parent) : marked(false), parent(parent) {
        all_environments.push_back(this);
    }

    void Environment::add_value(const std::string &symbol, Value *value) {
        this->symbol_map[symbol] = value;
    }

    Value* Environment::get_value(const std::string &symbol) {
        const auto result = symbol_map.find(symbol);

        if (result == symbol_map.end()) {
            if (parent != nullptr) {
                return parent->get_value(symbol);
            }
            return nullptr;
        }

        return result->second;
    }
}
