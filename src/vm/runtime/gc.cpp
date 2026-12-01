#include "gc.hpp"

#include <ranges>

slisp::GarbageCollector::~GarbageCollector() {
    sweep_all();
}

void slisp::GarbageCollector::collect(std::span<Value*> stack, std::unordered_set<Environment*> &active_envs, Chunk *current_chunk) {
    mark(stack, active_envs, current_chunk);
    sweep();
}

void slisp::GarbageCollector::track_value(Value *value) {
    tracked_values.push_back(value);
    value->marked = false;
}

void slisp::GarbageCollector::track_env(Environment *environment) {
    tracked_environments.push_back(environment);
    environment->marked = false;
}

void slisp::GarbageCollector::track_chunk(Chunk *chunk) {
    tracked_chunks.push_back(chunk);
    chunk->marked = false;
}

std::size_t slisp::GarbageCollector::get_num_objects() const {
    return tracked_environments.size() + tracked_values.size();
}

void slisp::GarbageCollector::mark(const std::span<Value*> stack, std::unordered_set<Environment*> &active_envs, Chunk *root_chunk) {
    for (const auto &val: stack) {
        mark_value(val);
    }

    for (const auto &env: active_envs) {
        mark_environment(env);
    }

    if (root_chunk != nullptr)
        mark_chunk(root_chunk);
}

void slisp::GarbageCollector::mark_value(Value *value) {

    if (value->marked)
        return;

    switch (value->type) {
        case ValueType::List: {
            for (const auto &val : *value->as.list) {
                mark_value(val);
            }
            break;
        }

        case ValueType::Closure:
            mark_environment(value->as.closure->captured_env);
            mark_chunk(value->as.closure->code_object);
            break;

        case ValueType::Code:
            mark_chunk(value->as.code);
            break;

        default:
            break;
    }

    value->marked = true;
}

void slisp::GarbageCollector::mark_environment(Environment *env) {

    if (env->marked)
        return;
    env->marked = true;

    for (const auto &val: env->symbols) {
        mark_value(val.second);
    }

    if (env->parent != nullptr)
        mark_environment(env->parent);
}

void slisp::GarbageCollector::mark_chunk(Chunk *chunk) {
    if (chunk == nullptr || chunk->marked)
        return;

    for (const auto &val: chunk->constants) {
        mark_value(val);
    }

    chunk->marked = true;
}

void slisp::GarbageCollector::sweep() {

    // Sweep envs

    for (auto it = tracked_environments.begin(); it != tracked_environments.end();) {
        if (!(*it)->marked) {
            delete *it;
            it = tracked_environments.erase(it);
        } else {
            (*it)->marked = false;
            ++it;
        }
    }


    // Sweep values
    for (auto it = tracked_values.begin(); it != tracked_values.end();) {
        if (!(*it)->marked) {
            delete *it;
            it = tracked_values.erase(it);
        } else {
            (*it)->marked = false;
            ++it;
        }
    }

    // Sweep Chunks
    for (auto it = tracked_chunks.begin(); it != tracked_chunks.end();) {
        if (!(*it)->marked) {
            delete *it;
            it = tracked_chunks.erase(it);
        } else {
            (*it)->marked = false;
            ++it;
        }
    }
}

void slisp::GarbageCollector::sweep_all() {
    for (auto env : tracked_environments) {
        delete env;
    }

    for (auto val: tracked_values) {
        delete val;
    }

    for (auto chunk : tracked_chunks) {
        delete chunk;
    }

    tracked_environments.clear();
    tracked_values.clear();
    tracked_chunks.clear();
}
