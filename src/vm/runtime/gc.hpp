#pragma once
#include <unordered_set>
#include <vector>

#include "value.hpp"

namespace slisp {

    struct Environment;
    struct Chunk;

    class GarbageCollector {
    public:
        explicit GarbageCollector()= default;
        ~GarbageCollector();

        void collect(std::span<Value*> stack, std::unordered_set<Environment*> &active_envs, Chunk *current_chunk);

        void track_value(Value *value);
        void track_env(Environment *environment);
        void track_chunk(Chunk *chunk);

        [[nodiscard]] std::size_t get_num_objects() const;

    private:
        std::vector<Value*> tracked_values;
        std::vector<Environment*> tracked_environments;
        std::vector<Chunk*> tracked_chunks;

        void mark(std::span<Value*> stack, const std::unordered_set<Environment*> &active_envs, Chunk *root_chunk);
        void mark_value(Value *value);
        void mark_environment(Environment *env);
        void mark_chunk(Chunk *chunk);
        void sweep();

        void sweep_all();

    };
}