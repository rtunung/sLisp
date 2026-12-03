#include "parser.hpp"

#include <format>
#include <utility>

namespace slisp {
    ParserError::ParserError(std::string const &message) : std::runtime_error(message) {}

    Parser::Parser(const std::string &str) : lexer(Lexer(str)) { }

    ASTPtr Parser::next() {
        return next(lexer.next());
    }

    ASTPtr Parser::next(const Token &token) {

        switch (token.type) {

            case TokenType::END_OF_FILE:
                return nullptr;

            case TokenType::SYMBOL:
                return AST::make_symbol(token.lexeme, token.position);

            case TokenType::NUMBER:
                return AST::make_integer(std::stoi(std::string(token.lexeme)), token.position);

            case TokenType::STRING:
                return AST::make_string(new std::string(token.lexeme), token.position);

            case TokenType::TRUE:
                return AST::make_boolean(true, token.position);
            case TokenType::FALSE:
                return AST::make_boolean(false, token.position);

            case TokenType::AND:
                return AST::make_special_form(SpecialForm::AND, token.position);
            case TokenType::OR:
                return AST::make_special_form(SpecialForm::OR, token.position);

            case TokenType::QUOTE: {
                const auto val = new std::vector<ASTPtr>();
                val->push_back(AST::make_special_form(SpecialForm::QUOTE, token.position));
                val->push_back(next());
                return AST::make_list(val, token.position);
            }

            case TokenType::OPEN_PAREN: {
                const auto val = new std::vector<ASTPtr>();

                auto new_token = lexer.next();
                while (new_token.type != TokenType::CLOSE_PAREN) {

                    if (new_token.type == TokenType::END_OF_FILE) {
                        throw ParserError(std::format("Unexpected End of File at {}:{}, missing closing Parenthesis",
                            new_token.position.line, new_token.position.column));
                    }

                    val->push_back(next(new_token));
                    new_token = lexer.next();
                }

                return AST::make_list(val, token.position);
            }

            // Special Forms
            case TokenType::DEFINE:
                return AST::make_special_form(SpecialForm::DEFINE, token.position);
            case TokenType::SET:
                return AST::make_special_form(SpecialForm::SET, token.position);
            case TokenType::LAMBDA:
                return AST::make_special_form(SpecialForm::LAMBDA, token.position);
            case TokenType::IF:
                return AST::make_special_form(SpecialForm::IF, token.position);
            case TokenType::WHILE:
                return AST::make_special_form(SpecialForm::WHILE, token.position);
            case TokenType::DO:
                return AST::make_special_form(SpecialForm::DO, token.position);
            case TokenType::SPF_QUOTE:
                return AST::make_special_form(SpecialForm::QUOTE, token.position);

            case TokenType::CLOSE_PAREN:
                throw ParserError(std::format("Unexpected Closing Parenthesis at {}:{}",
                    token.position.line, token.position.column));
            case TokenType::PLUS:
                return AST::make_special_form(SpecialForm::ADD, token.position);
            case TokenType::MINUS:
                return AST::make_special_form(SpecialForm::SUB, token.position);
            case TokenType::ASTERISK:
                return AST::make_special_form(SpecialForm::MUL, token.position);
            case TokenType::SLASH:
                return AST::make_special_form(SpecialForm::DIV, token.position);
        }

        throw ParserError(std::format("Unknown Token at {}:{}",
            token.position.line, token.position.column));
    }
}
