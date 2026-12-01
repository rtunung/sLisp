#include "io.hpp"

#include <iostream>
#include <ostream>
#include <print>

namespace slisp {
    void register_basic_io(Environment &env, GarbageCollector &gc) {

        auto *println = new NativeFunction([&gc](const std::span<Value*>args) {
            for (const auto &arg : args) {
                if (arg->type == ValueType::String)
                    std::cout << *arg->as.string;
                else
                    std::cout << arg->to_string();
            }
            std::cout << std::endl;

            return Value::make_nil(gc);
        });
        env.symbols["println"] = Value::make_native_function(println, gc);

        auto *readln = new NativeFunction([&gc](const std::span<Value*>args) {

            if (!args.empty())
                throw std::runtime_error("'readln' takes no arguments");

            std::string line;
            std::getline(std::cin, line);

            return Value::make_string(line, gc);
        });
        env.symbols["readln"] = Value::make_native_function(readln, gc);
    }
}