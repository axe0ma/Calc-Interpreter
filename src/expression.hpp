#pragma once

#include <variant>
#include <print>
#include <iostream>
#include <expected>

#include "typedefs.hpp"
#include "token.hpp"

struct Expression;

namespace std {
    template <class Visitor>
    constexpr auto visit(Visitor&& v, Expression expr) -> void;

    // template <class Visitor>
    // constexpr auto visit(Visitor&& v, Expression expr) -> void;

    template <class T>
    auto get(Expression expr) -> T;
}

using Operation = std::pair<Operator, Vec<Expression>>;

struct Expression {
    Expression() noexcept = default;
    Expression(Num n) noexcept : variant(n) {}
    Expression(Operation pair) noexcept : variant(pair) {}

    Expression(const Expression& other) noexcept = default;
    Expression& operator=(const Expression& other) noexcept  = default;

    Expression(Expression&& other) noexcept = default;
    Expression& operator=(Expression&& other) noexcept  = default;
    //not sure whether i have to apply the rule of five :c

    //try making std::format overload maybe?
    struct printVisitor {
        void operator()(Num n) {
            std::cout << n;
        }

        void operator()(Operation operation) noexcept {
            auto [op, vec] { operation };
            auto left_expr { vec.at(0) };
            auto right_expr { vec.at(1) };

            //holy shit the recursion here is possible just need to guide the deduction
            std::cout << "( " << op << ' ';
            std::visit(Expression::printVisitor(), left_expr);
            std::cout << ' ';
            std::visit(Expression::printVisitor(), right_expr);
            std::cout << " )";
        }
    };


    enum struct VARIANT : std::size_t {
        NUM = 0,
        OPERATION = 1,
    };

    auto match() const -> VARIANT {
        return VARIANT{variant.index()};
    }
    
    template <class Visitor>
    friend constexpr auto std::visit(Visitor&& v, Expression expr) -> void;
    // template <class Visitor>
    // friend constexpr auto visit(Visitor&& v, Expression expr) -> void;
    template <class T>
    friend auto std::get(Expression expr) -> T;

    
    private:
    std::variant<Num, Operation> variant;
};

namespace std {
    //no trailing return type so both void and non-void can be automatically deduced
    template <class Visitor>
    constexpr auto visit(Visitor&& v, Expression expr) -> void {
        return std::visit( v, expr.variant );
    }

    // template <class Visitor>
    // constexpr auto visit(Visitor&& v, Expression expr) -> void {
    //     return std::visit( v, expr.variant );
    // }

    template <class T>
    auto get(Expression expr) -> T {
        return get<T>(expr.variant);
    }
}


// //tests...
// int main() {
//     Expression e  {{'+', 
//                  {11, {{'-', 
//                      {15, 10 }} }} 
//     }};
//     std::visit(Expression::printVisitor(), e);
// }
