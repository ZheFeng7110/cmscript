/**
 * @file Expr.cppm
 * @brief
 */

module;

export module cms.lexer_parser.expr;

import std;
import cms.lexer_parser.token;
import cms.config;
import ccc.pipe_operator_helper;
import magic_enum;

namespace {
using namespace ccc::pipe_operator_helper;
}

export namespace cms::lexer_parser::ast {

enum class PrintStyle {
    CFunctionCall,
    Lisp,
    OperatorInfix,
    // Tree,
};

class Expr
{
public:
    virtual ~Expr() = default;

    virtual std::string to_string(const PrintStyle = PrintStyle::CFunctionCall) const = 0;
};

class UnaryExpr final : public Expr
{
public:
    inline UnaryExpr(Token&& token, std::unique_ptr<Expr> value) noexcept
        : token_(token > move_to()), value_(value > move_to())
    {
    }

    ~UnaryExpr() override = default;

    std::string to_string(const PrintStyle style = PrintStyle::CFunctionCall) const override
    {
        using enum PrintStyle;
        switch (style) {
        case CFunctionCall:
            return std::format("{}( {} )", magic_enum::enum_name(token_.type()), value_->to_string());
            break;
        default:
            cms::TODO();
        }
    }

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

    std::string to_string(const PrintStyle style = PrintStyle::CFunctionCall) const override
    {
        using enum PrintStyle;
        switch (style) {
        case CFunctionCall:
            return std::format("{}( {}, {} )",
                               magic_enum::enum_name(operator_.type()),
                               left_->to_string(),
                               right_->to_string());
            break;
        default:
            cms::TODO();
        }
    }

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

    std::string to_string(const PrintStyle style = PrintStyle::CFunctionCall) const override
    {
        using enum PrintStyle;
        switch (style) {
        case CFunctionCall:
            return std::format("<Paren>( {} )", expr_->to_string());
            break;
        default:
            cms::TODO();
        }
    }

private:
    std::unique_ptr<Expr> expr_;
};

class ValueExpr final : public Expr
{
public:
    explicit inline ValueExpr(Token&& value) noexcept : value_(value > move_to()) {}

    ~ValueExpr() override = default;

    std::string to_string(const PrintStyle style = PrintStyle::CFunctionCall) const override
    {
        return std::format("{}", value_.value());
    }

private:
    Token value_;
};

}  // namespace cms::lexer_parser::ast
