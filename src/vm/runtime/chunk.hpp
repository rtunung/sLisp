#pragma once
#include <cstdint>
#include <vector>

#include "value.hpp"

namespace slisp {

    struct Value;

    struct Chunk {
        bool marked;
        std::vector<std::uint8_t> code;
        std::vector<Value*> constants;
    };
}
