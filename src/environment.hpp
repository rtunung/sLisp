#pragma once
#include <string>
#include <unordered_map>

#include "value.hpp"

namespace slisp {

    struct Environment {
        explicit Environment(Environment* parent = nullptr);

        // For garbage collector
        bool marked;

        std::unordered_map<std::string, Value*> symbol_map;

        Environment* parent;

        void add_value(const std::string &symbol, Value* value);
        Value* get_value(const std::string &symbol);
    };

    inline std::vector<Environment*> all_environments;
}
