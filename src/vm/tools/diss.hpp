#pragma once
#include <string>

#include "vm/runtime/chunk.hpp"

namespace slisp {

    std::string disassemble(const Chunk &chunk);

}
