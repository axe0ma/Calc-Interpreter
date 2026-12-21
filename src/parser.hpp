#pragma once

#include "typedefs.hpp"

#include "lexer.hpp"
#include "expression.hpp"

struct BindingPwr {
    float left;
    float right;
};

class Parser {
public:
    Parser() = delete;
    Parser(Lexer& lexer); //parses the given tokens into a tree of recursive expressions

    auto getExpression() const -> Expression;

private:
    Expression expression;

    //will be a recursive function
    auto parseExpression(Lexer& lexer, float min_binding_pwr ) -> Expression;
    auto getBindingPower(const char) -> BindingPwr;
};
