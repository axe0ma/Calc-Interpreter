#include "typedefs.hpp"
#include "lexer.hpp"

#include <variant>

struct Expression {
    std::variant<i64, std::pair<Token::Operator, Vec<Expression>>> variant;
};

class Parser {
public:
    Parser() = delete;
    Parser(Lexer& lexer); //parses the given tokens into a tree of expressions

    auto getExpression() const -> Expression;
private:
    Expression expression;

    //will be a recursive function
    auto parseExpression(Lexer& lexer, float min_binding_pwr ) -> Expression;
    auto getBindingPower(const char) -> std::pair<float, float>;
};
