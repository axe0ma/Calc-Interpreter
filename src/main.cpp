#include "lexer.hpp"
#include "parser.hpp"
#include "token.hpp"
#include "expression.hpp"

#include "typedefs.hpp"

#include <iostream>

void prnt(Lexer l) {
    std::println("printing...");

    if (l.peek().match() == Token::VARIANT::END_OF_FILE) {
        std::cout << "Lexer is empty!" << std::endl;
        return;
    }

    std::cout << "Lexer: ";
    while ( l.peek().match() != Token::VARIANT::END_OF_FILE ) {
        std::cout << "'";
        std::visit( Token::printVisitor(), l.next() );
        std::cout << "' ";
    }
    std::cout << std::endl;
}

int main() {
    {
        Expression e  {{'+', 
                 {11, {{'-', 
                     {15, 10 }} }} 
        }};
        std::visit(Expression::printVisitor(), e);
    }

    Lexer l { "31 * 100" };
    prnt(l);

    Parser p {l};
    Expression e {p.getExpression()};

    
    std::visit(Expression::printVisitor(), e);
}
