#include "lexer.hpp"
#include "typedefs.hpp"

#include <iostream>

auto printLex (Lexer lexer) {
    
    for ( auto token { lexer.next() }; token.variant.index() != 2; token = lexer.next() ) {
        switch ( token.variant.index() ) {
            case 0:
                std::cout << "'" << std::get<i64>(token.variant) << "' "; 
                continue;
            case 1:
                std::cout << "'" << std::get<Lexer::Token::Operator>(token.variant) << "' ";
                continue;
            
            case 2:
                break;
        }
    }
}

auto main() -> int {
    Str a { "1 + 22 (31 - 199)" };
    Lexer lex { a };

    printLex(lex);
}
