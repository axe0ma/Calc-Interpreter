#include "lexer.hpp"
#include "parser.hpp"
#include "token.hpp"
#include "expression.hpp"
#include "interpreter.hpp"

#include "typedefs.hpp"

#include <iostream>
#include <print>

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
    Str str { "100 - 14 * 10 * 11 - 2" };
    std::println("{}", str);

    Lexer l {str};
    // prnt(l);

    Parser p {l};
    Expression e { p.getExpression() };

    std::visit( Expression::printVisitor(), e);
    std::cout << std::endl;

    Interpreter i {e};
    std::println("{} = {}", str, i.getRes());
}

//TODO: add a main loop to communicate, fix parser, add parenthesis, add power and --help commands
