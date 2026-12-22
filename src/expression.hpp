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
    constexpr auto visit(Visitor&& v, Expression expr);

    template <class T>
    auto get(Expression expr) -> T;
}

using Operation = std::pair<Operator, Vec<Expression>>;

struct Expression {
    Expression() = delete;
    Expression(Num n) noexcept : variant(n) {}
    Expression(Operation pair) noexcept : variant(pair) {}
    //not sure whether i have to apply the rule of five :c
    
    //try making std::format overload maybe?
    struct printVisitor {
        void operator()(Num n) {
            std::cout << n << std::endl;
        }

        void operator()(Expression expr) noexcept {
            switch(expr.match()) {
                case Expression::Type::Num :

                    std::cout << std::get<Num>(expr);
                    return;

                case Expression::Type::Operation :

                    auto [op, vec] = std::get<Operation>(expr);

                    std::cout << "("; 
                    (*this)(vec.at(0));
                    std::cout << ' ' << op << ' '; 
                    (*this)(vec.at(1)); 
                    std::cout << ") ";
            }
        }
    };


    enum struct Type : std::size_t {
        Num = 0,
        Operation = 1,
    };

    auto match() const -> Type {
        return Type{variant.index()};
    }
    
    template <class Visitor>
    friend constexpr auto std::visit(Visitor&& v, Expression expr);
    template <class T>
    friend auto std::get(Expression expr) -> T;

    private:
    const std::variant<Num, Operation> variant;
};

namespace std {
    //no trailing return type so both void and non-void can be automatically deduced
    template <class Visitor>
    constexpr auto visit(Visitor&& v, Expression expr) {
        return std::visit( v, expr.variant );
    }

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
