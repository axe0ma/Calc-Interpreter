#include "parser.hpp"
#include "typedefs.hpp"

#include "lexer.hpp"
#include "token.hpp"
#include "expression.hpp"

#include <stdexcept>

auto Parser::getBindingPower(const Operator op ) -> BindingPower {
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
        throw std::invalid_argument( "getBindingPower: invalid operator" );
    }
}

//the exception must be handled in main loop cus we cant construct an ill formed tree
auto Parser::parseExpression(Lexer& lexer, float prev_right_bp = 0.1 ) -> Expression {
    
    Num left_expr{};
    switch( auto token {lexer.next()}; token.match()) {
        case Token::VARIANT::NUM :
            left_expr = std::get<Num>(token);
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

    //idt we actually need a loop here, its was there just for elegant solution in the video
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
            lexer.next();

            //binding powers according to current operator
            auto [ left_bp, right_bp ] { getBindingPower(op) };

            if (left_bp < prev_right_bp) {
                return left_expr;
            }
            else {
                Expression right_expr { parseExpression(lexer, right_bp) };

                return {{ 
                    op, { left_expr, right_expr }
                }};
            }

    }
}

auto Parser::getExpression() const -> Expression {
    return expression;
}

Parser::Parser(Lexer &lexer) : expression(parseExpression(lexer)) {} //can throw


/*
even if both current and previous operators are same powers
the recursion will continue till eof is reached
cus left_bp < right_bp for the same operator
and thus while there is an operator and no eof the root will move right
and if the the previous operator bp > current bp the root moves left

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
*/
