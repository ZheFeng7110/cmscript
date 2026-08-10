module;

export module cms.lexer_parser.parser;

import std;
import cms.lexer_parser.expr;
import cms.lexer_parser.token;
import ccc.pipe_operator_helper;

namespace {
using namespace ccc::pipe_operator_helper;
}

export namespace cms::lexer_parser {

class ParseFailedException : public std::exception
{
public:
    inline const char* what() const noexcept override
    {
        return "ParseFailedException";
    }
};

class Parser
{
private:
    std::vector<Token> tokens_;
    std::vector<Token>::iterator current_;

protected:
    std::vector<std::string> errors_;

    std::unique_ptr<ast::Expr> ast_root_;

private:
    inline void initBlock_()
    {
        current_ = tokens_.begin();
        errors_.reserve(4);
    }

protected:
    inline Parser(const std::vector<Token>& tokens) : tokens_(tokens)
    {
        initBlock_();
    }
    inline Parser(std::vector<Token>&& tokens) noexcept : tokens_(tokens > move_to())
    {
        initBlock_();
    }

    inline std::vector<Token>::const_iterator endIt() const noexcept
    {
        return tokens_.cend();
    }

    inline bool atEnd() const noexcept
    {
        return tokens_.cend() == current_;
    }

    inline const Token& previous() const noexcept
    {
        return *(current_ - 1);
    }

    inline const Token& peek() const noexcept
    {
        return *current_;
    }

    inline void advance() noexcept
    {
        if (!atEnd()) {
            ++current_;
        }
    }

    inline bool check(const TokenType token_type) const noexcept
    {
        return atEnd() ? false : (peek().type() == token_type);
    }

    inline bool match(const std::initializer_list<TokenType> token_types) noexcept
    {
        for (const auto e : token_types) {
            if (check(e)) {
                advance();
                return true;
            }
        }
        return false;
    }

    inline bool match(const std::unordered_set<TokenType>& token_set) noexcept
    {
        if (!atEnd() && token_set.contains(peek().type())) {
            advance();
            return true;
        }
        return false;
    }

public:
    template<typename Self>
    inline void parse(this Self&& self)
    {
        std::forward<Self>(self).parseImpl();
    }

    inline bool hasError() const noexcept
    {
        return !errors_.empty();
    }

    inline std::span<const std::string> errors() const noexcept
    {
        return errors_;
    }

    inline std::unique_ptr<ast::Expr>& astRoot() noexcept
    {
        return ast_root_;
    }

    inline const std::vector<Token>& tokens() const noexcept
    {
        return tokens_;
    }
};

class IfParser final : public Parser
{
public:
    friend class Parser;

    inline IfParser(const std::vector<Token>& tokens) : Parser(tokens) {}
    inline IfParser(std::vector<Token>&& tokens) noexcept : Parser(tokens > move_to()) {}

private:
    std::unique_ptr<ast::Expr> expression()
    {
        return binaryLogic();
    }

    std::unique_ptr<ast::Expr> binaryLogic()
    {
        auto expr = unaryLogic();

        while (match({TokenType::And, TokenType::Or})) {
            Token operator_token = previous();
            auto right = unaryLogic();
            expr = std::make_unique<ast::BinaryExpr>(expr > move_to(), operator_token > move_to(), right > move_to());
        }

        return expr > move_to();
    }

    std::unique_ptr<ast::Expr> unaryLogic()
    {
        if (match({TokenType::Not})) {
            Token operator_token = previous();
            auto expr = unaryLogic();
            return std::make_unique<ast::UnaryExpr>(operator_token > move_to(), expr > move_to());
        }

        return binaryTest();
    }

    std::unique_ptr<ast::Expr> binaryTest()
    {
        auto expr = unaryTest();

        using enum TokenType;
        static const std::unordered_set<TokenType> matches_token_types{
            Matches,        Less,         Greater,          Equal,
            LessEqual,      GreaterEqual, Strless,          Strgreater,
            Strequal,       StrlessEqual, StrgreaterEqual,  VersionLess,
            VersionGreater, VersionEqual, VersionLessEqual, VersionGreaterEqual,
            PathEqual,      InList,       IsNewerThan,
        };
        while (match(matches_token_types)) {
            Token operator_token = previous();
            auto right = unaryTest();
            expr = std::make_unique<ast::BinaryExpr>(expr > move_to(), operator_token > move_to(), right > move_to());
        }

        return expr > move_to();
    }

    std::unique_ptr<ast::Expr> unaryTest()
    {
        using enum TokenType;
        static const std::unordered_set<TokenType> matches_types{
            Command,
            Defined,
            Diagnostic,
            Exists,
            Policy,
            Target,
            Test,
            IsReadable,
            IsWritable,
            IsExecutable,
            IsDirectory,
            IsSymlink,
            IsAbsolute,
        };
        if (match(matches_types)) {
            auto operator_token = previous();
            auto right = unaryTest();
            return std::make_unique<ast::UnaryExpr>(operator_token > move_to(), right > move_to());
        }

        return primary();
    }

    std::unique_ptr<ast::Expr> primary()
    {
        if (match({TokenType::Identifier, TokenType::StringLiteral, TokenType::RawStringLiteral, TokenType::Number})) {
            Token tk = previous();
            return std::make_unique<ast::ValueExpr>(tk > move_to());
        }

        // todo : ${} token

        if (match({TokenType::LeftParen})) {
            auto expr = expression();
            if (peek().type() != TokenType::RightParen) {
                errors_.emplace_back(
                    std::format("Syntax Error: Paren un matched, expect ')' at {}:{}", peek().line(), peek().col()));
                throw ParseFailedException();
            }
            return std::make_unique<ast::ParenExpr>(expr > move_to());
        }

        errors_.emplace_back(std::format("Syntax Error: Unkown token at {}:{}", peek().line(), peek().col()));
        throw ParseFailedException();
    }

    void parseImpl()
    {
        ast_root_ = expression();
    }
};

}  // namespace cms::lexer_parser
