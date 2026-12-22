#include "parser.hpp"
#include "typedefs.hpp"

#include "lexer.hpp"
#include "token.hpp"
#include "expression.hpp"

#include <stdexcept>

auto Parser::getBindingPower(const Operator op ) -> BindingPower {
    switch ( op ) {
        case '+': return { 1.1, 1.0 };
        case '-': return { 1.1, 1.0 };
        case '*': return { 2.1, 2.0 };
        case '/': return { 2.1, 2.0 };
        
        default:
        throw std::invalid_argument( "getBindingPower: invalid operator" );
    }
}

//the exception must be handled in main loop cus we cant construct an ill formed tree
auto Parser::parseExpression(Lexer& lexer, float prev_right_bp = 0.1 ) -> Expression {

    //the whole idea came from the implementation video where rust's enums were used
    //i dont know much about trees and recusrion rn so this was pretty hard for me
    Expression left_expr {};

    switch( auto token {lexer.next()}; token.match()) {
        case Token::VARIANT::NUM :
            left_expr = Expression(std::get<Num>(token));
            break;

        case Token::VARIANT::END_OF_FILE:
            throw std::invalid_argument(
                std::format("invalid token: expected Num got Eof")
            );

        case Token::VARIANT::OPERATOR :
            throw std::invalid_argument(
                std::format("invalid token: expected Num got {} (operator)", std::get<Operator>(token))
            );
    }

    while ( true ) {
        Operator op{};

        switch ( auto token { lexer.peek() }; token.match() ) {
            case Token::VARIANT::END_OF_FILE : //sequential parsing case
                return left_expr;
            
            case Token::VARIANT::NUM :
                throw std::invalid_argument(
                std::format("invalid token: expected Operator got {} (Num)", std::get<Num>(token))
                );

            case Token::VARIANT::OPERATOR :
                op = std::get<Operator>(token);
                break;
        }

        //binding powers according to current operator
        auto [ left_bp, right_bp ] { getBindingPower(op) };

        if (prev_right_bp > left_bp)  {
            std::println("prev_right {} > left {}", prev_right_bp, left_bp);

            return left_expr;
        }

        lexer.next(); //after operator there must be a num, so next() must be called only for recursive functions
        //adding current Num to the tree
        left_expr = {{ op, { left_expr, parseExpression(lexer, right_bp) }}};
    }
}

auto Parser::getExpression() const -> Expression {
    return expression;
}

Parser::Parser(Lexer &lexer) : expression(parseExpression(lexer)) {} //can throw


/*
the recursion will continue till the power of the furthers operator is less
and if its a sequence of the same operator it still will iterate
cus for any operator its left_bp > right_bp 

(1 - 2 + 3)
               +
              / \
             -   3
            / \ 
           1   2

(1 - 2 * 3)
             -
            / \
           1   *   
              / \
             2   3 

(1 - 2 * 3 + 7)

each time it loops we add sequential nodes
if they arent sequential we inspect them recursively

*/


