#pragma once
#include <cstdint>
#include <vector>

namespace slisp {

    struct Value;
    class GarbageCollector;

    struct Chunk {
        explicit Chunk(GarbageCollector &gc);

        bool marked;
        std::vector<std::uint8_t> code;
        std::vector<Value*> constants;
    };
}
