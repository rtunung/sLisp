#pragma once
#include <cstdint>
#include <string>

namespace slisp {

    enum class Opcode : std::uint8_t {
        // Push Constant fron Chunk onto the stack
        PUSH_CONST,

        // Pop the top value of the stack
        POP,

        // Store Value in the Environment
        STORE_NAME,
        // Push Value from Environment onto the stack
        LOAD_NAME,

        // Math Operations
        PLUS,
        MINUS,
        MULTIPLY,
        DIVIDE,
    };

    std::string opcode_to_string(Opcode opcode);


}

