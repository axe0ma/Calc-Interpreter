#pragma once

#include "parser.hpp"
#include "expression.hpp"

class Interpreter {
    public:
        Interpreter(const Expression& expr);
        auto getRes() -> double;

    private:
        auto Evaluate(Expression expr) -> double;
        double result;
        
};
