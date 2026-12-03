#pragma once

#include <stdexcept>
#include <string_view>
#include <string>
#include <vector>

namespace slisp {

    struct Position {
        int line, column;
    };

    enum class TokenType {
        OPEN_PAREN,     // (
        CLOSE_PAREN,    // )
        QUOTE,          // '
        SYMBOL,         // x
        STRING,         // "my string"
        NUMBER,         // 123
        // Special Forms
        DEFINE,         // define
        LAMBDA,         // lambda
        SET,            // set
        IF,             // if
        WHILE,          // while
        DO,             // do
        SPF_QUOTE,      // quote

        AND,            // and
        OR,             // or

        TRUE,           // #t
        FALSE,          // #f

        PLUS,           // +
        MINUS,          // -
        ASTERISK,       // *
        SLASH,          // /

        END_OF_FILE    // \0
    };

    struct Token {
        TokenType type;
        std::string_view lexeme;
        Position position;
    };

    std::string token_type_to_string(TokenType type) noexcept;
    std::string token_to_string(const Token &token) noexcept;

    TokenType match_string_to_token_type(std::string_view string) noexcept;

    class LexerError : public std::runtime_error {
    public:
        explicit LexerError(const std::string &message) noexcept;
    };

    class Lexer {
    public:
        explicit Lexer(std::string_view input);

        Token next();

        std::vector<Token> lex_all();

    private:
        const std::string_view text;
        std::size_t current_char_offset;

        Position current_position;

        char current_char() const noexcept;
        char peek_next_char() const noexcept;
        void advance() noexcept;

        Token lex_symbol_spform() noexcept;
        Token lex_number() noexcept;
        Token lex_string();

        Token make_token(TokenType type, std::string_view value) const noexcept;
        static Token make_token(TokenType type, std::string_view value, Position position) noexcept;

        static bool is_allowed_symbol_char(char chr);
    };
}
