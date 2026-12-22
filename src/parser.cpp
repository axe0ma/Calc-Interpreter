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
auto Parser::parseExpression(Lexer& lexer, BindingPower lhs_pwr = {0.0, 0.0} ) -> Expression {
    Num lhs{};

    switch( auto token = lexer.next(); token.match()) {
        case Token::VARIANT::NUM :
            lhs = std::get<Num>(token);
            break;

        [[fallthrough]];
        case Token::VARIANT::END_OF_FILE : //idt i should handle this

        default:
            throw std::invalid_argument(
                std::format("invalid token: expected Num got {}", std::get<Operator>(token))
            );
    }

    Operator op{};

    switch( auto token = lexer.peek(); token.match() ) {
        case Token::VARIANT::OPERATOR :
            op = std::get<Operator>(token);
            break;

        case Token::VARIANT::END_OF_FILE :
            return lhs;

        default:
            throw std::invalid_argument("invalid token: expected Operator");
    }
    lexer.next(); 

    Num rhs{};

    switch( auto token = lexer.next(); token.match()) {
        case Token::VARIANT::NUM :
            lhs = std::get<Num>(token);
            break;

        default:
            throw std::invalid_argument(
                std::format("invalid token: expected Num got {}", std::get<Operator>(token))
            );
    }

    return {{op, { lhs, rhs }}};
}

auto Parser::getExpression() const -> Expression {
    return expression;
}

Parser::Parser(Lexer& lexer) : expression(parseExpression(lexer)) {} //cat throw
