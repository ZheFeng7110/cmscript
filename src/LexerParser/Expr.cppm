/**
 * @file Expr.cppm
 * @brief
 */

module;

export module cms.lexer_parser.expr;

import std;
import cms.lexer_parser.token;
import ccc.pipe_operator_helper;

namespace {
using namespace ccc::pipe_operator_helper;
}

export namespace cms::lexer_parser::ast {

class Expr
{
public:
    virtual ~Expr() = default;
};

class UnaryExpr final : public Expr
{
public:
    inline UnaryExpr(Token&& token, std::unique_ptr<Expr> value) noexcept
        : token_(token > move_to()), value_(value > move_to())
    {
    }

    ~UnaryExpr() override = default;

private:
    Token token_;
    std::unique_ptr<Expr> value_;
};

class BinaryExpr final : public Expr
{
public:
    inline BinaryExpr(std::unique_ptr<Expr> left, Token&& token, std::unique_ptr<Expr> right) noexcept
        : left_(left > move_to()), operator_(token > move_to()), right_(right > move_to())
    {
    }

    ~BinaryExpr() override = default;

private:
    std::unique_ptr<Expr> left_;
    Token operator_;
    std::unique_ptr<Expr> right_;
};

class ParenExpr final : public Expr
{
public:
    explicit inline ParenExpr(std::unique_ptr<Expr> expr) noexcept : expr_(expr > move_to()) {}

    ~ParenExpr() override = default;

private:
    std::unique_ptr<Expr> expr_;
};

class ValueExpr final : public Expr
{
public:
    explicit inline ValueExpr(Token&& value) noexcept : value_(value > move_to()) {}

    ~ValueExpr() override = default;

private:
    Token value_;
};

}  // namespace cms::lexer_parser::ast
