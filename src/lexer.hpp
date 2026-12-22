#pragma once

#include "typedefs.hpp"
#include "token.hpp"

class Lexer {
public:
    Lexer() = delete;
    Lexer(StrView str);

    auto next() -> Token;
    auto peek() const -> Token;

    private:
        Vec<Token> tokens;

private: //not sure whether it should be private
    auto reverse() -> void;
};

