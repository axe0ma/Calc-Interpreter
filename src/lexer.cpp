#include "lexer.hpp"

Lexer::Lexer(StrView str) {

    for ( auto it { str.cbegin() }; it != str.cend(); it++  ) {

        if ( *it == ' ' ) {
            continue;
        }
        //this iteration is stupido idk how to make it better
        else if ( *it >= '0' && *it <= '9' ) {
            i64 num {0};

            num += *it - '0';
            num *= 10;
            it++;

            while ( *it >= '0' && *it <= '9' && it != str.cend() ) {
                num += *it - '0';
                num *= 10;
                it++;
            }

            num /= 10; //removing the extra *= 10
            it--; 
            //upon hitting the continue the it++ will be executed twice
            //so it can easely get out of bounds since we're checking only for its !=

            tokens.push_back( num );
            std::println("lexer: added {}", num);

            continue;
        }
        else {
            tokens.push_back({ *it });
            std::println("lexer: added {}", *it);
        }
    }

    tokens.push_back( Eof() );
    std::println("lexer: added eof");

    reverse();
}

auto Lexer::next() -> Token {
    auto next_token { tokens.back() };
    tokens.pop_back();
    return next_token;
}

auto Lexer::peek() const -> Token {
    return tokens.back();
}

auto Lexer::reverse() -> void {
    tokens = { tokens.rbegin(), tokens.rend() };
}
