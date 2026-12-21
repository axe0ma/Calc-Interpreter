#pragma once

#include <variant>
#include <print>
#include <iostream>
#include <expected>

#include "typedefs.hpp"

struct Token;
namespace std {
    template <class Visitor>
    constexpr auto visit(Visitor&& v, Token token);    
}

using Operator = char;
using Num = i64;
struct Eof {};

//maybe should've provided an interface for Expression and Token at this point???
struct Token {
    Token() = delete;
    Token( i32 n ) noexcept : variant(n) {} //had to specify it cus of int ambiguity with char
    Token( i64 n ) noexcept : variant(n) {}
    Token( Operator op ) noexcept : variant(op) {}
    Token( Eof eof ) noexcept : variant(eof) {}

    struct printVisitor {
        void operator()( Eof eof ) {
            std::cout << "Eof" << std::endl;
        }
        void operator()( auto value ) {
            std::cout << value << std::endl;
        }
    };

    struct expectNumVisitor {
        auto operator()( Num n ) -> std::expected<Num, Str> {
            return std::expected<Num, Str>(n);
        }
        auto operator()( auto unexpected ) -> std::expected<Num, Str> {
            return std::unexpected("expected Num!");
        }
    };

    struct expectOperatorVisitor {
        auto operator()( Operator op ) -> std::expected<Operator, Str> {
            return std::expected<Operator, Str>(op);
        }
        auto operator()( auto unexpected ) -> std::expected<Operator, Str> {
            return std::unexpected("expected Operator!");
        }
    };

    //no need to get Eof, only to check for it
    struct isEofVisitor {
        auto operator()( Eof eof ) -> bool {
            return true;
        }
        auto operator()( auto other ) -> bool {
            return false;
        }
    };

    template <class Visitor>
    friend constexpr auto std::visit(Visitor&& v, Token token);

    private:
    const std::variant<Num, Operator, Eof> variant;
};

namespace std {
    //no trailing return type so both void and non-void can be automatically deduced
    template <class Visitor>
    constexpr auto visit(Visitor&& v, Token token) {
        return std::visit( v, token.variant );
    }
}
