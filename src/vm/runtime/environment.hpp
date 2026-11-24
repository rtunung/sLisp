#pragma once
#include <string>
#include <unordered_map>

#include "value.hpp"

namespace slisp {

    struct Value;

    struct Environment {
        Environment();

        std::unordered_map<std::string, Value*> symbols;
        Environment *parent;

        Value* get_value(const std::string& name);
    };
}
