#include "lexer.hpp"
#include "parser.hpp"
#include "token.hpp"
#include "expression.hpp"
#include "interpreter.hpp"

#include "typedefs.hpp"

#include <iostream>
#include <print>

int main() {
    std::string input {};

    bool is_running { true };
    while ( is_running ) {
        std::println("enter an expression here or type --exit to terminate:");
        std::getline(std::cin, input); //maybe add some std::cin handling ???

        if ( input == "--exit" ) {
            std::println("exitig...");
            return 0;
        }
        else {
            try {
                Lexer lexer(input);
                Parser parser(lexer);
                Interpreter interpreter(parser.getExpression());

                std::println(" = {}", interpreter.getRes());
            }
            catch( const std::invalid_argument& excpt ) {
                std::println("invalid argument: {}", excpt.what() );
                continue;
            }
        }
    }
}

//TODO: add a main loop to communicate, fix parser, add parenthesis, add power and --help commands
