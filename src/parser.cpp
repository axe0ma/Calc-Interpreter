#include "parser.hpp"
#include "typedefs.hpp"

#include "token.hpp"
#include "expression.hpp"

#include <stdexcept>

auto Parser::getBindingPower(const Operator op ) -> BindingPwr {
    switch ( op ) {
        case '+':
        return { 1.1, 1.0 };

        case '-':
        return { 1.1, 1.0 };

        case '*':
        return { 2.1, 2.0 };

        case '/':
        return { 2.1, 2.0 };

        //will try to process later
        // case '(':
        // return { 0.0, 0.1 };

        // case ')':
        // return { 0.1, 0.0 };
        
        default:
        throw std::logic_error( "getBindingPower: invalid operator" );
    }
}

//the exception must be handled in main loop cus we cant construct an ill formed tree
auto Parser::parseExpression(Lexer& lexer, float min_binding_pwr ) -> Expression {
    auto lhs { std::visit( Token::expectNumVisitor(), lexer.next() ) };
    if ( !lhs ) {
        throw std::logic_error(lhs.error());
        //maybe i needn't to use std::expected here ???
    }

    auto op { std::visit( Token::expectOperatorVisitor(), lexer.peek() ) };
    if ( !op ) {
        throw std::logic_error(op.error());
    }
}
