#pragma once
#include <stack>
#include <unordered_set>

#include "runtime/environment.hpp"
#include "runtime/gc.hpp"
#include "runtime/value.hpp"

namespace slisp {

    constexpr std::size_t DEFAULT_NUM_TO_COLLECT = 10;

    class VM {
    public:
        VM();

        Value* run(Chunk *chunk);

        Value* run_string(const std::string &str);

        bool stack_empty() const;

    private:
        std::vector<Value*> stack;
        Environment* global_env;
        Value* global_nil;
        Chunk* root_chunk;

        std::unordered_set<Environment*> active_envs;

        GarbageCollector gc;
        std::size_t num_to_collect = DEFAULT_NUM_TO_COLLECT;

        void run_gc(Environment *current_env);
        Value* run_with_env(Chunk *chunk, Environment *env);
        Value* pop();
        [[nodiscard]] Value* top() const;
        void push(Value* value);
    };

}
