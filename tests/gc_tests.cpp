#include <algorithm>
#include <ranges>
#include <catch2/catch_test_macros.hpp>

#include "vm/runtime/gc.hpp"

using namespace slisp;

TEST_CASE("Basic Garbage Collection", "[gc]") {

    std::unordered_set<Environment*> empty_env;

    SECTION("Erase elements") {
        GarbageCollector gc;
        for (int i = 0; i < 10; i++) {
            Value::make_nil(gc);
        }

        CHECK(gc.get_num_objects() == 10);
        gc.collect({}, empty_env, nullptr);
        CHECK(gc.get_num_objects() == 0);
    }

    SECTION("Keep stack") {
        GarbageCollector gc;
        std::vector<Value*> stack = {Value::make_nil(gc), Value::make_nil(gc), Value::make_nil(gc)};
        for (int i = 0; i < 10; i++) {
            Value::make_nil(gc);
        }

        CHECK(gc.get_num_objects() == 13);
        gc.collect(stack, empty_env, nullptr);
        CHECK(gc.get_num_objects() == 3);
        gc.collect({}, empty_env, nullptr);
        CHECK(gc.get_num_objects() == 0);
    }

    SECTION("Keep Environment") {
        GarbageCollector gc;

        auto global_env = Environment::make_environment(gc);
        auto child_env = Environment::make_environment(gc);
        child_env->parent = global_env;

        auto global_val = Value::make_nil(gc);
        global_env->symbols["a"] = global_val;
        auto child_val = Value::make_nil(gc);
        child_env->symbols["b"] = child_val;

        for (int i = 0; i < 10; i++) {
            Value::make_nil(gc);
        }

        std::unordered_set<Environment*> both_env = {global_env, child_env};
        std::unordered_set<Environment*> global_only_env = {global_env};

        CHECK(gc.get_num_objects() == 14);
        gc.collect({}, both_env, nullptr);
        CHECK(gc.get_num_objects() == 4);
        gc.collect({}, global_only_env, nullptr);
        CHECK(gc.get_num_objects() == 2);
    }

    SECTION("Keep root chunk constants") {
        GarbageCollector gc;

        auto chunk = new Chunk();
        gc.track_chunk(chunk);
        chunk->constants.push_back(Value::make_nil(gc));
        chunk->constants.push_back(Value::make_nil(gc));
        chunk->constants.push_back(Value::make_nil(gc));

        for (int i = 0; i < 10; i++) {
            Value::make_nil(gc);
        }

        CHECK(gc.get_num_objects() == 13);
        gc.collect({}, empty_env, chunk);
        CHECK(gc.get_num_objects() == 3);
        gc.collect({}, empty_env, nullptr);
        CHECK(gc.get_num_objects() == 0);
    }

    SECTION("Lists are fully marked") {
        GarbageCollector gc;

        auto inner_list = new std::vector({Value::make_nil(gc), Value::make_nil(gc), Value::make_nil(gc)});
        auto list = Value::make_list(inner_list, gc);

        std::vector<Value*> stack = {list};

        CHECK(gc.get_num_objects() == 4);
        gc.collect(stack, empty_env, nullptr);
        CHECK(gc.get_num_objects() == 4);
        gc.collect({}, empty_env, nullptr);
        CHECK(gc.get_num_objects() == 0);
    }

    SECTION("Closures are kept") {
        GarbageCollector gc;

        auto closure = new Closure();
        closure->captured_env = Environment::make_environment(gc);
        closure->captured_env->symbols["a"] = Value::make_nil(gc);
        closure->captured_env->symbols["b"] = Value::make_nil(gc);
        closure->captured_env->symbols["c"] = Value::make_nil(gc);
        auto closure_val = Value::make_closure(closure, gc);

        std::vector<Value*> stack = {closure_val};

        CHECK(gc.get_num_objects() == 5);
        gc.collect(stack, empty_env, nullptr);
        CHECK(gc.get_num_objects() == 5);
        gc.collect({}, empty_env, nullptr);
        CHECK(gc.get_num_objects() == 0);
    }

}