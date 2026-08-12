#include "assert_support.hpp"

import std;
import cms.lexer_parser;

using namespace cms::lexer_parser;

Token makeToken(TokenType type, Token::LiteralValue value = nullptr)
{
    return Token{type, std::move(value), 0, 0};
}

int main()
{
    using enum TokenType;

    // EXISTS a
    auto a = std::make_unique<ast::UnaryExpr>(makeToken(Exists),
                                              std::make_unique<ast::ValueExpr>(makeToken(Identifier, "a")));
    ast::Expr* a_ = a.get();
    assert(a->to_string() == a_->to_string());
    std::println("a -> {}", a->to_string());

    // a STREQUAL (("A String") Or [[R String]])
    auto b = std::make_unique<ast::BinaryExpr>(
        std::move(a),
        makeToken(Strequal),
        std::make_unique<ast::ParenExpr>(std::make_unique<ast::BinaryExpr>(
            std::make_unique<ast::ParenExpr>(std::make_unique<ast::ValueExpr>(makeToken(StringLiteral, "A string"))),
            makeToken(Or),
            std::make_unique<ast::ValueExpr>(makeToken(RawStringLiteral, "R String")))));
    ast::Expr* b_ = b.get();
    assert(b->to_string() == b_->to_string());
    std::println("b -> {}", b->to_string());

    // ((((((114514))))))
    auto c = std::make_unique<ast::ParenExpr>(std::make_unique<ast::ParenExpr>(
        std::make_unique<ast::ParenExpr>(std::make_unique<ast::ParenExpr>(std::make_unique<ast::ParenExpr>(
            std::make_unique<ast::ParenExpr>(std::make_unique<ast::ValueExpr>(makeToken(Number, 114514))))))));
    ast::Expr* c_ = c.get();
    assert(c->to_string() == c_->to_string());
    std::println("c -> {}", c->to_string());

    // NOT "OFF" EQUAL "${var}" OR b
    auto d = std::make_unique<ast::BinaryExpr>(
        std::make_unique<ast::BinaryExpr>(
            std::make_unique<ast::UnaryExpr>(makeToken(Not),
                                             std::make_unique<ast::ValueExpr>(makeToken(StringLiteral, "OFF"))),
            makeToken(Equal),
            std::make_unique<ast::ValueExpr>(makeToken(StringLiteral, "${var}"))),
        makeToken(Or),
        std::move(b));
    ast::Expr* d_ = d.get();
    assert(d->to_string() == d_->to_string());
    std::println("d -> {}", d->to_string());
}
