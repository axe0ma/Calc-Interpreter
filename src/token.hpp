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

    template <class T>
    auto get(Token token) -> T;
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

    Token(const Token& other) noexcept = default;
    Token& operator=(const Token& other) noexcept  = delete;

    Token(Token&& other) noexcept = delete;
    Token& operator=(Token&& other) noexcept  = delete;

    struct printVisitor {
        void operator()( Eof eof ) {
            std::cout << "Eof" << std::endl;
        }
        void operator()( auto value ) {
            std::cout << value << std::endl;
        }
    };

    enum struct Type : std::size_t {
        Num = 0,
        Operator = 1,
        EndOfFile = 2
    };

    auto match() const -> Type {
        return Type{variant.index()};
    }

    template <class Visitor>
    friend constexpr auto std::visit(Visitor&& v, Token token);
    template <class T>
    friend auto std::get(Token token) -> T;

    private:
    const std::variant<Num, Operator, Eof> variant;
};

namespace std {
    //no trailing return type so both void and non-void can be automatically deduced
    template <class Visitor>
    constexpr auto visit(Visitor&& v, Token token) {
        return std::visit( v, token.variant );
    }

    template <class T>
    auto get(Token token) -> T {
        return get<T>(token.variant);
    }
}
