#pragma once

#include "typedefs.hpp"

#include "lexer.hpp"
#include "expression.hpp"


#include <variant>

class Parser {
public:
    //could've make an alias via "using" but for the constitency i will not
    //cus i cant make a recursive std::variant for Lexer::Token :<
    struct Expression {
        Expression()
        : variant() {}

        Expression( i64 n )
        : variant(n) {}

        Expression( std::pair<Lexer::Token::Operator, Vec<Expression>> pair )
        : variant(pair) {}

        std::variant<i64, std::pair<Lexer::Token::Operator, Vec<Expression>>> variant;
    };

    struct BindingPwr {
        float left;
        float right;
    };

    Parser() = delete;
    Parser(Lexer& lexer); //parses the given tokens into a tree of expressions

    auto getExpression() const -> Expression;

private:
    Expression expression;

    //will be a recursive function
    auto parseExpression(Lexer& lexer, float min_binding_pwr ) -> Expression;
    auto getBindingPower(const char) -> BindingPwr;
};
