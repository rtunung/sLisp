#include "parser.hpp"

#include <format>
#include <utility>

namespace slisp {
    ParserError::ParserError(const std::string &message) : std::runtime_error(message) { }

    Parser::Parser(Lexer lexer) : lexer(std::move(lexer)) {}

    Value* Parser::next() {
        return this->next(lexer.next());
    }

    Value* Parser::parse_list() {

        Value *start_of_list = create_value_cons(nullptr, nullptr);
        ConsCell *current_cons = start_of_list->value.cons;

        auto current_token = lexer.next();

        bool first = true;
        while (current_token.type != TokenType::CLOSE_PAREN) {

            if (current_token.type == TokenType::END_OF_FILE)
                throw ParserError(std::format("Unexpected end of file: {}:{}",
                    current_token.position.line, current_token.position.column));

            if (first) {
                current_cons->car = this->next(current_token);
                first = false;
            } else {
                const auto next_cdr = create_value_cons(nullptr, nullptr);
                const auto next_cons = next_cdr->value.cons;
                next_cons->car = this->next(current_token);

                current_cons->cdr = next_cdr;
                current_cons = next_cons;
            }

            current_token = lexer.next();
        }

        return start_of_list;
    }

    Value* Parser::next(const Token &token) {
        const auto [type, value, position] = token;

        if (type == TokenType::END_OF_FILE)
            return nullptr;

        switch (type) {
            case TokenType::SYMBOL:
                return create_value_symbol(value);
            case TokenType::NUMBER:
                return create_value_number(value);
            case TokenType::STRING:
                return create_value_string(value);

            case TokenType::DEFINE:
                return create_value_special(SpecialForm::DEFINE);
            case TokenType::LAMBDA:
                return create_value_special(SpecialForm::LAMBDA);
            case TokenType::SET:
                return create_value_special(SpecialForm::SET);
            case TokenType::IF:
                return create_value_special(SpecialForm::IF);
            case TokenType::WHILE:
                return create_value_special(SpecialForm::WHILE);
            case TokenType::IF_ELSE:
                return create_value_special(SpecialForm::IF_ELSE);
            case TokenType::DO:
                return create_value_special(SpecialForm::DO);
            case TokenType::QUOTE: {
                const auto quote = create_value_special(SpecialForm::QUOTE);
                const auto next_value = this->next();
                const auto next_cdr = create_value_cons(next_value, nullptr);
                return create_value_cons(quote, next_cdr);
            }

            case TokenType::END_OF_FILE:
                return nullptr;
            case TokenType::SPF_QUOTE:
                return create_value_special(SpecialForm::QUOTE);

            case TokenType::OPEN_PAREN:
                return this->parse_list();

            case TokenType::CLOSE_PAREN:
                throw ParserError(std::format("Unexpected ')' at {}:{}",
                    position.line, position.column));
        }

        // This should never happen
        throw ParserError(std::format("Unexpected token at {}:{}", position.line, position.column));
    }
}
