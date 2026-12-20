#include "typedefs.hpp"
#include <variant>


//would like to use this but its not consistent cus cant make recursive std::variant for expression
//struct Eof {};
// using Token = std::variant<Number, Operator, Eof>;


//contains std::variant<i64, Operator, Eof>
struct Token {
    struct Eof {};
    using Operator = char;

    std::variant<i64, Operator, Eof> variant;
};


class Lexer {
private:
        Vec<Token> tokens;
public:
//     auto getTokens() const -> std::vector<Token>; replaced by next() and peek()

    Lexer() = delete;
    Lexer(StrView str);

    [[nodiscard("token must be processed!")]]
    auto next() -> Token;
    auto peek() const -> Token;

private: //not sure whether it should be private
    auto reverse() -> void;
};

