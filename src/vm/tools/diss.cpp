#include "diss.hpp"

#include <sstream>

#include "vm/runtime/opcode.hpp"

namespace slisp {

    std::string disassemble(const Chunk &chunk) {
        std::stringstream ss;

        auto &code = chunk.code;
        for (std::size_t i = 0; i < chunk.code.size(); ++i) {
            const auto opcode = static_cast<Opcode>(chunk.code[i]);
            switch (opcode) {
                case Opcode::PUSH_CONST:
                    ss << "PUSH_CONST " << chunk.constants[code[++i]]->to_string();
                    break;
                case Opcode::PUSH_CONST_LONG: {
                    std::array<std::uint8_t, 3> bytes = {code[++i], code[++i], code[++i]};
                    const std::uint32_t val = bytes[0] << 16 | bytes[1] << 8 | bytes[2];
                    ss << "PUSH_CONST_LONG " << std::to_string(val);
                }
                    break;
                case Opcode::POP:
                    ss << "POP";
                    break;
                case Opcode::STORE_NAME:
                    ss << "STORE_NAME";
                    break;
                case Opcode::LOAD_NAME:
                    ss << "LOAD_NAME";
                    break;
                case Opcode::PLUS:
                    ss << "PLUS";
                    break;
                case Opcode::MINUS:
                    ss << "MINUS";
                    break;
                case Opcode::MULTIPLY:
                    ss << "MULTIPLY";
                    break;
                case Opcode::DIVIDE:
                    ss << "DIVIDE";
                    break;
                case Opcode::PUSH_NIL:
                    ss << "PUSH_NIL";
                    break;
                case Opcode::JUMP: {
                    const auto jump_length = *reinterpret_cast<const std::int16_t*>(&chunk.code[++i]);
                    i++;
                    ss << "JUMP " << jump_length;
                    break;
                }
                case Opcode::JUMP_IF_FALSE: {
                    const auto jump_length = *reinterpret_cast<const std::int16_t*>(&chunk.code[++i]);
                    i++;
                    ss << "JUMP_IF_FALSE " << jump_length;
                    break;
                }
                case Opcode::JUMP_IF_TRUE: {
                    const auto jump_length = *reinterpret_cast<const std::int16_t*>(&chunk.code[++i]);
                    i++;
                    ss << "JUMP_IF_TRUE " << jump_length;
                    break;
                }
                case Opcode::CREATE_ENV:
                    ss << "CREATE_ENV";
                    break;
                case Opcode::DESTROY_ENV:
                    ss << "DESTROY_ENV";
                    break;
                case Opcode::CALL:
                    ss << "CALL " << std::to_string(chunk.code[++i]);
                    break;
                case Opcode::CLOSURE:
                    ss << "CLOSURE " << std::to_string(chunk.code[++i]);
                    break;
            }
            ss << "\n";
        }

        return ss.str();
    }
}
