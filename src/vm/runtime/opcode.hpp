#pragma once
#include <cstdint>
#include <string>

namespace slisp {

    enum class Opcode : std::uint8_t {
        // Push Constant fron Chunk onto the stack
        // 2 Bytes: 1 Opcode, 1 Id for constant
        PUSH_CONST,

        // Pushes Nil onto the stack
        // 1 byte
        PUSH_NIL,

        // Same as PUSH_CONST but with larger index
        // 4 Bytes: 1 Opcode, 3 Id for constant
        PUSH_CONST_LONG,

        // Pop the top value of the stack
        // 1 Byte
        POP,

        // Store Value in the Environment
        // 1 Byte
        STORE_NAME,
        // Push Value from Environment onto the stack
        // 1 Byte
        LOAD_NAME,

        // Math Operations
        // All 1 Byte
        PLUS,
        MINUS,
        MULTIPLY,
        DIVIDE,

        // Control Flow
        // 2 Bytes: 1 Opcode, 1 jump length forward
        JUMP,

        // 2 Bytes: 1 Opcode, 1 jump length forward
        JUMP_IF_FALSE,

        // Function call
        // 2 bytes, 1 opcode, 1 num of arguments
        CALL
    };

    std::string opcode_to_string(Opcode opcode);


}

