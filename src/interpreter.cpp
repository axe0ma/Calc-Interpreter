#include "interpreter.hpp"
#include "parser.hpp"
#include "expression.hpp"

Interpreter::Interpreter(const Expression& expr) : result(Evaluate(expr)) {} 

auto Interpreter::Evaluate(Expression expr) -> double {
    switch (expr.match()) {
        case Expression::VARIANT::NUM :
            return std::get<Num>(expr);

        case Expression::VARIANT::OPERATION :
            auto [ op, vec ] { std::get<Operation>(expr) };

            double left { Evaluate(vec.at(0)) };
            double right { Evaluate(vec.at(1)) };

            switch (op) {
                case '+': return left + right;
                case '-': return left - right;
                case '*': return left * right;
                case '/': 
                    if ( right == 0 ) {
                        throw std::invalid_argument("invalid token: division by zero");
                    }
                    else {
                        return left / right;
                    }
                    
                default:
                    throw std::invalid_argument("Interpreter::Evaluate(): unknown operator!");
            }
    }
}

auto Interpreter::getRes() -> double {
    return result;
}
