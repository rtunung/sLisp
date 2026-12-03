#pragma once
#include <string>
#include <unordered_map>

#include "value.hpp"

namespace slisp {

    struct Value;
    class GarbageCollector;

    struct Environment {
        Environment(Environment *parent, GarbageCollector &gc);

        std::unordered_map<std::string, Value*> symbols;
        Environment *parent;
        bool marked;

        Value* get_value(const std::string& name);
    };
}
