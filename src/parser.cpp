#include "parser.hpp"
#include "typedefs.hpp"

#include <stdexcept>


auto Parser::getBindingPower(const Token::Operator op ) -> std::pair<float, float> {
    switch ( op ) {
        case '+':
        return { 1.1, 1.0 };

        case '-':
        return { 1.1, 1.0 };

        case '*':
        return { 2.1, 2.0 };

        case '/':
        return { 2.1, 2.0 };

        case '(':
        return { 0.0, 0.1 };

        case ')':
        return { 0.1, 0.0 };
        
        default:
        throw std::logic_error( "getBindingPower: invalid operator" );
    }
}


// auto Parser::parseExpression(Lexer& lexer, float min_binding_pwr ) -> Expression {
    
//     Token lh_token { lexer.next() };
    
//     switch (lh_token.variant.index()) {
//         case 0:
//             return { std::get<i64>(lh_token.variant) };
//         case 1:

//             const Token::Operator op { std::get<Token::Operator>(lh_token.variant) };
//             switch ( op ) {
//                 case '(':

//             }



//         default:
//         throw std::logic_error( "parseExpression: invalid token, expected i64" );
//     }

    
// }
