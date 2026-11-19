#include "environment.hpp"

namespace slisp {

    Environment::Environment(Environment *parent) : marked(false), parent(parent) {
        all_environments.push_back(this);
    }

    void Environment::add_value(const std::string &symbol, Value *value) {
        this->symbol_map[symbol] = value;
    }

    Value* Environment::get_value(const std::string &symbol) {
        if (const auto result = this->symbol_map.find(symbol); result != this->symbol_map.end()) {
            return result->second;
        }
        return nullptr;
    }
}
