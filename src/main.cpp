#include "lexer.hpp"
#include "parser.hpp"
#include "token.hpp"
#include "expression.hpp"

#include "typedefs.hpp"

#include <iostream>

int main() {
    Expression e  {{'+', 
                 {11, {{'-', 
                     {15, 10 }} }} 
    }};
    std::visit(Expression::printVisitor(), e);
}
