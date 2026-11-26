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
        // Pops two values: symbol and values to be stored
        // 1 Byte
        STORE_NAME,

        // Push Value from Environment onto the stack
        // Pops one value: symbol to be loaded
        // 1 Byte
        LOAD_NAME,

        // Math Operations
        // All pop 2 values from the stack and push one result back
        // All 1 Byte
        PLUS,
        MINUS,
        MULTIPLY,
        DIVIDE,

        // Control Flow

        // Just Jump
        // 3 Bytes: 1 Opcode, 2 jump length forward
        JUMP,

        // Looks at the top of the stack and jumps if the value is either true or false
        // 3 Bytes: 1 Opcode, 2 jump length forward
        JUMP_IF_FALSE,
        JUMP_IF_TRUE,

        // Environment

        // Creates a new environment with the current one as parent
        // 1 Byte
        CREATE_ENV,

        // Destroys the current environment and changes the current one to the parent one
        // 1 Byte
        DESTROY_ENV,

        // Functions

        // Pops n + 1 values from the stack; n is the number of arguments
        // For native functions it packs the n args into a vector a passes them to the handler
        // For closures the n arguments get inserted into the env of the closure
        // 2 bytes: 1 opcode, 1 num of arguments
        CALL,

        // Create a closure
        // Pops n+1 values: One Code Object and n symbols
        // Captures the current environment and adds the symbols to the list of arguments
        // 2 Bytes: 1 opcode, 1 num of arguments
        CLOSURE
    };

    //std::string opcode_to_string(Opcode opcode);


}

