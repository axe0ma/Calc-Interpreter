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
}

using Operation = std::pair<Operator, Vec<Expression>>;

struct Expression {
    Expression() = delete;
    Expression(Num n) noexcept : variant(n) {}
    Expression(Operation pair) noexcept : variant(pair) {}
    //not sure whether i have to apply the rule of five :c
    

    struct printVisitor {
        void operator()(Num n) {
            std::cout << n << std::endl;
        }

        void operator()(Expression expr) {
            switch(expr.variant.index()) {
                case 0:
                    std::cout << std::get<Num>(expr.variant);
                    return;
                case 1:
                    auto [op, vec] = std::get<Operation>(expr.variant);
                    std::cout << "(";
                    (*this)(vec.at(0));
                    std::cout << ' ' << op << ' ';
                    (*this)(vec.at(1));
                    std::cout << ") ";
            }
        }
    };

    //cant template this, its a runtime check
    //also using std::expected to exceptions cus they're more nice syntactically 
    //im curious how to reason when to use which

    //also not sure whether these handlers are even needed or ever used...
    struct expectNumVisitor {
        auto operator()( Num n ) -> std::expected<Num, Str> {
            return std::expected<Num, Str>(n); //explicitly returning as std::expected to get RVO
        }
        auto operator()( auto unexpected ) -> std::expected<Num, Str> {
            return std::unexpected("expcected Num!");
        }
    };

    struct getOperatorVisitor {
        auto operator()( Operator op ) -> std::expected<Num, Str> {
            return std::expected<Operator, Str>(op);
        }
        auto operator()( auto unexpected ) -> std::expected<Num, Str> {
            return std::unexpected("expcected Operator!");
        }
    };

    template <class Visitor>
    friend constexpr auto std::visit(Visitor&& v, Expression expr);

    private:
    const std::variant<Num, Operation> variant;
};

namespace std {
    //no trailing return type so both void and non-void can be automatically deduced
    template <class Visitor>
    constexpr auto visit(Visitor&& v, Expression expr) {
        return std::visit( v, expr.variant );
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
