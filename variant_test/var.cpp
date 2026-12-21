#include <variant>
#include <print>

#include "typedefs.hpp"
#include <type_traits>


using Operator = char;
struct Token;

// namespace std {
// template <class R, class Visitor>
// constexpr auto visit(Visitor&& visitor, Token token) -> R;
// }

struct Token {
    struct Eof {};

    Token() = delete;
    Token(i64 n) : variant(n) {}
    Token(std::pair<Operator, Vec<Token>> pair) : variant(pair) {}

    // template <class R, class Visitor>
    // friend constexpr auto std::visit(Visitor&& visitor, Token token) -> R;

    template <class R, class Visitor, class... Variants>
    friend constexpr auto std::visit(Visitor&& v, Variants&&... value) -> R;

    // private:
    const std::variant<i64, std::pair<Operator, Vec<Token>>> variant;
};

// template <class R, class Visitor>
// auto constexpr std::visit(Visitor&& visitor, Token token) -> R {
//     if constexpr ( std::is_same_v<R, void> ) {
//         std::visit(visitor, token.variant);
//         return;
//     }
//     else {
//         return std::visit(visitor, token.variant);
//     }
// };

enum struct TYPE {
    NUM_t,
    OPERATOR_t,
    EOF_t
};

struct matchType {
    TYPE operator() (i64 n) {
        return TYPE::NUM_t;
    }
    TYPE operator() (Operator op) {
        return TYPE::OPERATOR_t;
    }
    TYPE operator() (Token::Eof end) {
        return TYPE::EOF_t;
    }
};

int main() {
    Token t { '+' };
    Token b { 32 };

    std::visit(matchType(), t.variant);

    

}
