#include "opcode.hpp"

std::string slisp::opcode_to_string(const Opcode opcode) {
    switch(opcode) {
        case Opcode::PUSH_CONST:
            return "PUSH_CONST";
        case Opcode::POP:
            return "POP";
        case Opcode::LOAD_NAME:
            return "LOAD_NAME";
        case Opcode::STORE_NAME:
            return "STORE_NAME";
        case Opcode::PLUS:
            return "PLUS";
        case Opcode::MINUS:
            return "MINUS";
        case Opcode::MULTIPLY:
            return "MULTIPLY";
        case Opcode::DIVIDE:
            return "DIVIDE";
    }

    return "UNKNOWN";
}
