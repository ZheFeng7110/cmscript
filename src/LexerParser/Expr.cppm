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

export namespace cms::lexer_parser {

class Expr
{
public:
    virtual ~Expr() = default;
};

class BinaryExpr final : public Expr
{
public:
    inline BinaryExpr(std::unique_ptr<Expr> left, std::unique_ptr<Token> token, std::unique_ptr<Expr> right) noexcept
        : left_(left > move_to()), operator_(token > move_to()), right_(right > move_to())
    {
    }

    ~BinaryExpr() override = default;

private:
    std::unique_ptr<Expr> left_;
    std::unique_ptr<Token> operator_;
    std::unique_ptr<Expr> right_;
};

class UnaryExpr final : public Expr
{
public:
    inline UnaryExpr(std::unique_ptr<Token> token, std::unique_ptr<Expr> value) noexcept
        : token_(token > move_to()), value_(value > move_to())
    {
    }

    ~UnaryExpr() override = default;

private:
    std::unique_ptr<Token> token_;
    std::unique_ptr<Expr> value_;
};

class ParenExpr final : public Expr
{
public:
    explicit inline ParenExpr(std::unique_ptr<Expr> value) noexcept : value_(value > move_to()) {}

    ~ParenExpr() override = default;

private:
    std::unique_ptr<Expr> value_;
};

class ValueExpr final : public Expr
{
public:
    explicit inline ValueExpr(std::unique_ptr<Token> value) noexcept : value_(value > move_to()) {}

    ~ValueExpr() override = default;

private:
    std::unique_ptr<Token> value_;
};

}  // namespace cms::lexer_parser
