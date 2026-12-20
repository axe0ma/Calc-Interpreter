#include "typedefs.hpp"

#include <variant>

class Lexer {
public:
    struct Token {
        struct Eof {};
        using Operator = char;

        std::variant<i64, Operator, Eof> variant;
    };

    Lexer() = delete;
    Lexer(StrView str);

    auto next() -> Token;
    auto peek() const -> Token;

    private:
        Vec<Token> tokens;

private: //not sure whether it should be private
    auto reverse() -> void;
};

