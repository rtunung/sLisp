#include "debug.hpp"

#include <iostream>

#include "vm/tools/diss.hpp"

namespace slisp {
    void register_builtin_debug(Environment &env, GarbageCollector &gc) {

        const auto diss = new NativeFunction([&gc](const std::span<Value*> args) {
            if (args.size() != 1)
                throw std::runtime_error("Expected 1 argument but got " + std::to_string(args.size()));
            if (args[0]->type != ValueType::Closure)
                throw std::runtime_error("'diss' requires exactly one closure as argument");

            std::cout << disassemble(*args[0]->as.closure->code_object);

            return Value::make_nil(gc);
        });
        env.symbols["diss"] = Value::make_native_function(diss, gc);
    }
}
