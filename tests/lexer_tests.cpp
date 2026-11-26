#include <catch2/catch_test_macros.hpp>

#include "parser/lexer.hpp"

using namespace slisp;

TEST_CASE("Numbers", "[lexer]") {
    Lexer lexer{"321 -123 34"};

    auto tokens = lexer.lex_all();

    REQUIRE(tokens.size() == 4);
    CHECK(tokens[0].type == TokenType::NUMBER);
    CHECK(tokens[1].type == TokenType::NUMBER);
    CHECK(tokens[2].type == TokenType::NUMBER);
    CHECK(tokens[3].type == TokenType::END_OF_FILE);

    CHECK(tokens[0].lexeme == "321");
    CHECK(tokens[1].lexeme == "-123");
    CHECK(tokens[2].lexeme == "34");
}

TEST_CASE("strings", "[lexer]") {
    Lexer lexer{R"("Hello World!\n" "\t Good Byte")"};
    auto tokens = lexer.lex_all();

    REQUIRE(tokens.size() == 3);
    CHECK(tokens[0].type == TokenType::STRING);
    CHECK(tokens[1].type == TokenType::STRING);
    CHECK(tokens[2].type == TokenType::END_OF_FILE);

    CHECK(tokens[0].lexeme == R"(Hello World!\n)");
    CHECK(tokens[1].lexeme == R"(\t Good Byte)");
}

TEST_CASE("symbols", "[lexer]") {
    Lexer lexer{"variable x + *"};
    auto tokens = lexer.lex_all();

    REQUIRE(tokens.size() == 5);
    CHECK(tokens[0].type == TokenType::SYMBOL);
    CHECK(tokens[1].type == TokenType::SYMBOL);
    CHECK(tokens[2].type == TokenType::SYMBOL);
    CHECK(tokens[3].type == TokenType::SYMBOL);
    CHECK(tokens[4].type == TokenType::END_OF_FILE);

    CHECK(tokens[0].lexeme == "variable");
    CHECK(tokens[1].lexeme == "x");
    CHECK(tokens[2].lexeme == "+");
    CHECK(tokens[3].lexeme == "*");
}

TEST_CASE("special forms", "[lexer]") {
    Lexer lexer{"define lambda set if if-else quote do while and or"};
    auto tokens = lexer.lex_all();

    REQUIRE(tokens.size() == 11);
    CHECK(tokens[0].type == TokenType::DEFINE);
    CHECK(tokens[1].type == TokenType::LAMBDA);
    CHECK(tokens[2].type == TokenType::SET);
    CHECK(tokens[3].type == TokenType::IF);
    CHECK(tokens[5].type == TokenType::SPF_QUOTE);
    CHECK(tokens[6].type == TokenType::DO);
    CHECK(tokens[7].type == TokenType::WHILE);
    CHECK(tokens[8].type == TokenType::AND);
    CHECK(tokens[9].type == TokenType::OR);
    CHECK(tokens[10].type == TokenType::END_OF_FILE);
}

TEST_CASE("complete expression", "[lexer]") {
    Lexer lexer{"(define x '(2 3))"};
    auto tokens = lexer.lex_all();

    REQUIRE(tokens.size() == 10);
    CHECK(tokens[0].type == TokenType::OPEN_PAREN);
    CHECK(tokens[1].type == TokenType::DEFINE);
    CHECK(tokens[2].type == TokenType::SYMBOL);
    CHECK(tokens[3].type == TokenType::QUOTE);
    CHECK(tokens[4].type == TokenType::OPEN_PAREN);
    CHECK(tokens[5].type == TokenType::NUMBER);
    CHECK(tokens[6].type == TokenType::NUMBER);
    CHECK(tokens[7].type == TokenType::CLOSE_PAREN);
    CHECK(tokens[8].type == TokenType::CLOSE_PAREN);
    CHECK(tokens[9].type == TokenType::END_OF_FILE);

    CHECK(tokens[2].lexeme == "x");
    CHECK(tokens[5].lexeme == "2");
    CHECK(tokens[6].lexeme == "3");
}