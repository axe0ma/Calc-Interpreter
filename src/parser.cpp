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
auto Parser::parseExpression(Lexer& lexer, BindingPower lhs_op_pwr = {0.0, 0.0} ) -> Expression {
    
    Num lhs{};
    switch( auto token = lexer.next(); token.match()) {
        case Token::VARIANT::NUM :
            lhs = std::get<Num>(token);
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

    Operator op{};
    switch (auto token = lexer.next(); token.match()) {
        case Token::VARIANT::OPERATOR :
            op = std::get<Operator>(token);
            break;

        case Token::VARIANT::NUM:
            throw std::invalid_argument(
                std::format("invalid token: expected Num got {} (Operator)", std::get<Operator>(token))
            );

        case Token::VARIANT::END_OF_FILE:
            throw std::invalid_argument(
                std::format("invalid token: expected Operator got Eof")
            );
        }

    Num rhs{};
    switch ( auto token { lexer.peek() }; token.match() ) {
        case Token::VARIANT::END_OF_FILE :
            throw std::invalid_argument(
                std::format("invalid token: expected Num got Eof")
            );
            
        
        case Token::VARIANT::OPERATOR :
            throw std::invalid_argument(
                std::format("invalid token: expected Num got {} (Operator)", std::get<Operator>(token))
            );

        case Token::VARIANT::NUM :
            BindingPower rhs_op_pwr { getBindingPower(op) };
          
            parseExpression(lexer, rhs_op_pwr);
            
            
        
    }
        
    }
    
        
}

auto Parser::getExpression() const -> Expression {
    return expression;
}

Parser::Parser(Lexer &lexer) : expression(parseExpression(lexer)) {} //can throw
