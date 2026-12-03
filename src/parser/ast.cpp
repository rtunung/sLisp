#include "ast.hpp"

#include <format>
#include <sstream>

namespace slisp {
    std::string spf_to_string(const SpecialForm special_form) {
        switch (special_form) {
            case SpecialForm::DEFINE: return "define";
            case SpecialForm::SET: return "set";
            case SpecialForm::LAMBDA: return "lambda";
            case SpecialForm::QUOTE: return "quote";
            case SpecialForm::IF: return "if";
            case SpecialForm::DO: return "do";
            case SpecialForm::WHILE: return "while";
            case SpecialForm::AND: return "and";
            case SpecialForm::OR:  return "or";
            case SpecialForm::ADD: return "+";
            case SpecialForm::SUB: return "-";
            case SpecialForm::MUL: return "*";
            case SpecialForm::DIV: return "/";
        }
        throw std::runtime_error("Unknown special form");
    }

    AST::AST(const Position position) : type(ExpressionType::INTEGER), as(0), position(position) {
    }

    AST::~AST() {
        switch (type) {
            case ExpressionType::STRING:
                delete as.string;
                break;

            case ExpressionType::SYMBOL:
                delete as.symbol;
                break;

            case ExpressionType::LIST:
                delete as.list;
                break;

            default:
                break;
        }
    }

    std::string AST::to_string(const int depth) const {
        switch (type) {
            case ExpressionType::SYMBOL:
                return std::format("(Symbol: {})", *as.symbol);
            case ExpressionType::INTEGER:
                return std::format("(Integer: {})", as.integer);
            case ExpressionType::STRING:
                return std::format("(String: \"{}\")", *as.string);
            case ExpressionType::SPECIAL_FORM:
                return std::format("({})", spf_to_string(as.special_form));

            case ExpressionType::LIST: {
                std::stringstream ss;
                ss << "(List: \n";

                const int next_depth = depth + 1;
                for (const auto &val : *as.list) {
                    ss << std::string(next_depth * 2, ' ');
                    ss << val->to_string(next_depth) << "\n";
                }

                ss << std::string(depth * 2, ' ') << ")";

                return ss.str();
            }
            case ExpressionType::BOOLEAN:
                return as.boolean ? "#t" : "#f";
        };

        return "Undefined expression";
    }

    ASTPtr AST::make_integer(const std::int64_t integer, const Position position) {
        auto result = std::make_unique<AST>(position);
        result->type = ExpressionType::INTEGER;
        result->as.integer = integer;
        return result;
    }

    ASTPtr AST::make_symbol(const std::string_view string, const Position position) {
        auto result = std::make_unique<AST>(position);
        result->type = ExpressionType::SYMBOL;
        result->as.symbol = new std::string(string);
        return result;
    }

    ASTPtr AST::make_string(std::string *string, const Position position) {
        auto result = std::make_unique<AST>(position);
        result->type = ExpressionType::STRING;
        result->as.string = string;
        return result;
    }

    ASTPtr AST::make_special_form(const SpecialForm special_form, const Position position) {
        auto result = std::make_unique<AST>(position);
        result->type = ExpressionType::SPECIAL_FORM;
        result->as.special_form = special_form;
        return result;
    }

    ASTPtr AST::make_list(std::vector<ASTPtr> *list, const Position position) {
        auto result = std::make_unique<AST>(position);
        result->type = ExpressionType::LIST;
        result->as.list = list;
        return result;
    }

    ASTPtr AST::make_boolean(const bool val, Position position) {
        auto result = std::make_unique<AST>(position);
        result->type = ExpressionType::BOOLEAN;
        result->as.boolean = val;
        return result;
    }
}
