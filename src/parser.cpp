#include "parser.hpp"
#include "typedefs.hpp"

#include <stdexcept>


auto Parser::getBindingPower(const Lexer::Token::Operator op ) -> Parser::BindingPwr {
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


auto Parser::parseExpression(Lexer& lexer, float min_binding_pwr ) -> Expression {
    
    Expression lhs_expr {};
    try {
        lhs_expr.variant = std::get<i64>(lexer.next().variant);
    }
    catch (...) {
        throw std::logic_error(" parseExpression: bad token! expected i64 ");
    }

    Lexer::Token op {};
    //here instead of using next() im using peek() cus Eof isnt an error and i64 is an error
    //so i can switch on them
    switch ( auto token = lexer.peek(); token.variant.index() ) {
        case 0:
            throw std::logic_error(" parseExpression: bad token! expected an operator got i64 ");
        case 1:
            op.variant = std::get<Lexer::Token::Operator>(token.variant);
            break;
        case 2:
            return lhs_expr;
    }

    lexer.next();


    Expression rhs_expr {};
    try {
        lhs_expr.variant = std::get<i64>(lexer.next().variant);
    }
    catch (...) {
        throw std::logic_error(" parseExpression: bad token! expected i64 ");
    }

    //this gets more and more terrible, i should really look into recursive std::variant
    Expression operation {
        {
            std::get<Lexer::Token::Operator>(op.variant),
            Vec<Expression>{ Expression(lhs_expr), Expression(rhs_expr) } }
    };

    return operation;
}
