#include "chunk.hpp"

#include "gc.hpp"

namespace slisp {
    Chunk::Chunk(GarbageCollector &gc) : marked(false) {
        gc.track_chunk(this);
    }
}
