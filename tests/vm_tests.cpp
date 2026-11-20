#include <catch2/catch_test_macros.hpp>


#include "vm/vm.hpp"
#include "vm/opcode.hpp"

using namespace slisp;

TEST_CASE("addition", "[vm]") {

    Chunk chunk;

    chunk.code.push_back(static_cast<std::uint8_t>(Opcode::PUSH_CONST));
    chunk.code.push_back(0);
    chunk.code.push_back(static_cast<std::uint8_t>(Opcode::PUSH_CONST));
    chunk.code.push_back(1);
    chunk.code.push_back(static_cast<std::uint8_t>(Opcode::PLUS));

    chunk.constants.push_back(Value::make_integer(1));
    chunk.constants.push_back(Value::make_integer(2));

    VM vm;

    const auto result = vm.run(chunk);

    REQUIRE(result->type == ValueType::Integer);
    CHECK(result->as.integer == 3);
}
