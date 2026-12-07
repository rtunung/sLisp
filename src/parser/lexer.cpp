#include "lexer.hpp"

#include <algorithm>
#include <format>

namespace slisp {

    std::string token_type_to_string(const TokenType type) noexcept {
        switch (type) {
            case TokenType::OPEN_PAREN: return "(";
            case TokenType::CLOSE_PAREN: return ")";
            case TokenType::QUOTE: return "\'";
            case TokenType::STRING: return "String";
            case TokenType::NUMBER: return "Number";
            case TokenType::SYMBOL: return "Symbol";
            case TokenType::DEFINE: return "define";
            case TokenType::LAMBDA: return "lambda";
            case TokenType::SET: return "set";
            case TokenType::IF: return "if";
            case TokenType::WHILE: return "while";
            case TokenType::DO: return "do";
            case TokenType::SPF_QUOTE: return "quote";
            case TokenType::END_OF_FILE: return "EOF";
            case TokenType::TRUE: return "#t";
            case TokenType::FALSE: return "#f";
            case TokenType::AND: return "and";
            case TokenType::OR: return "or";
        }
        return "Not a valid token";
    }

    std::string token_to_string(const Token &token) noexcept {
        return std::format("Type: {}, Value: {}, Position: {}:{}",
            token_type_to_string(token.type), token.lexeme, token.position.line, token.position.column);
    }

    TokenType match_string_to_token_type(const std::string_view string) noexcept {
        if (string == "do")
            return TokenType::DO;
        if (string == "define")
            return TokenType::DEFINE;
        if (string == "lambda")
            return TokenType::LAMBDA;
        if (string == "set")
            return TokenType::SET;
        if (string == "if")
            return TokenType::IF;
        if (string == "while")
            return TokenType::WHILE;
        if (string == "quote")
            return TokenType::SPF_QUOTE;
        if (string == "and")
            return TokenType::AND;
        if (string =="or")
            return TokenType::OR;
        if (string == "+")
            return TokenType::PLUS;
        if (string == "-")
            return TokenType::MINUS;
        if (string == "*")
            return TokenType::ASTERISK;
        if (string == "/")
            return TokenType::SLASH;

        return TokenType::SYMBOL;
    }

    LexerError::LexerError(const std::string &message) noexcept : runtime_error(message) { }

    Lexer::Lexer(const std::string_view input) : text(input), current_char_offset(0), current_position({1, 1}) {}

    Token Lexer::next() {
        auto skipping = true;
        while (skipping) {
            skipping = false;

            // Skip white spaces
            while (std::isspace(current_char()))
                advance();

            // Skip comments
            if (current_char() == ';') {
                while (current_char() != '\n' && current_char() != '\0')
                    advance();
                skipping = true;
            }
        }


        Token token{};

        // Check EOF
        if (current_char_offset >= text.length())
            return make_token(TokenType::END_OF_FILE, "");

        switch (current_char()) {
            case '(':
                token = make_token(TokenType::OPEN_PAREN, "");
                advance();
                break;
            case ')':
                token = make_token(TokenType::CLOSE_PAREN, "");
                advance();
                break;
            case '\'':
                token = make_token(TokenType::QUOTE, "\"" "'");
                advance();
                break;
            case '"':
                token = lex_string();
                break;

            case '#': {
                advance();
                switch (current_char()) {
                    case 't':
                        token = make_token(TokenType::TRUE, "");
                        break;
                    case 'f':
                        token = make_token(TokenType::FALSE, "");
                        break;
                    default:
                        throw LexerError(std::format("Unexpected character '{}' at {}:{}, expected 't' or 'f'",
                            current_char(), current_position.line, current_position.column));
                }
                advance();
                break;
            }
            default:
                if (std::isdigit(current_char()) ||
                    (current_char() == '-' && std::isdigit(peek_next_char()))) {
                    token = lex_number();
                } else if (std::isalpha(current_char()) || is_allowed_symbol_char(current_char())) {
                    token = lex_symbol_spform();
                } else {
                    throw LexerError(std::format("Unexpected character '{}' at {}:{}",
                        current_char(), current_position.line, current_position.column));
                }
        }

        return token;
    }

    std::vector<Token> Lexer::lex_all() {
        std::vector<Token> tokens;

        Token token = next();
        tokens.push_back(token);
        while (token.type != TokenType::END_OF_FILE) {
            token = next();
            tokens.push_back(token);
        }

        return tokens;
    }

    char Lexer::current_char() const noexcept {
        if (current_char_offset >= text.length())
            return '\0';
        return text[current_char_offset];
    }

    char Lexer::peek_next_char() const noexcept {
        if (current_char_offset + 1 >= text.length())
            return '\0';
        return text[current_char_offset + 1];
    }

    void Lexer::advance() noexcept {
        if (current_char_offset > text.length())
            return;

        if (current_char() == '\n') {
            current_position.line++;
            current_position.column = 1;
        } else {
            current_position.column++;
        }

        current_char_offset++;
    }

    Token Lexer::lex_symbol_spform() noexcept {
        const size_t start_offset = current_char_offset;
        const Position position = current_position;

        while (std::isalnum(current_char()) || is_allowed_symbol_char(current_char())) {
            advance();
        }

        const std::string_view value = text.substr(start_offset, current_char_offset - start_offset);
        return make_token(match_string_to_token_type(value), value, position);
    }

    Token Lexer::lex_number() noexcept {
        const size_t start_offset = current_char_offset;
        const Position position = current_position;
        if (current_char() == '-')
            advance();

        while (std::isdigit(current_char()))
            advance();

        const std::string_view value = text.substr(start_offset, current_char_offset - start_offset);
        return make_token(TokenType::NUMBER, value, position);
    }

    Token Lexer::lex_string() {
        const Position position = current_position;

        // Skip the "
        advance();

        const size_t start_offset = current_char_offset;

        while (current_char() != '"') {

            // Check if we have reached if source ends before the string terminates
            if (current_char() == '\0') {
                const std::string message = std::format("Unexpected end of input, missing \" at {}:{}",
                    current_position.line, current_position.column);
                throw LexerError(message);
            }

            advance();

            // Skip over escaped characters
            if (current_char() == '\\')
                advance();
        }

        const std::string_view value = text.substr(start_offset, current_char_offset - start_offset);

        // Skip the ending "
        advance();

        return make_token(TokenType::STRING, value, position);
    }

    Token Lexer::make_token(const TokenType type, const std::string_view value) const noexcept {
        return Token {
            .type = type,
            .lexeme = value,
            .position = current_position};
    }

    Token Lexer::make_token(const TokenType type, const std::string_view value, const Position position) noexcept {
        return Token {
            .type = type,
            .lexeme = value,
            .position = position};
    }

    bool Lexer::is_allowed_symbol_char(char chr) {
        static constexpr char allowed[] = {'+', '-', '/', '*', '&', '$', '%', '_', '?', '=', '<', '>'};
        return std::ranges::any_of(allowed, [chr](const char c) { return c == chr; });
    }
}
