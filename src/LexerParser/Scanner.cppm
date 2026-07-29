/**
 * @file Scanner.cppm
 * @brief
 */

module;


#include <cstddef>
#include <cctype>

#include <algorithm>
#include <span>
#include <string>
#include <vector>

export module cms.lexer_parser.scanner;

import cms.lexer_parser.token;

export namespace cms::lexer_parser {

class Scanner
{
public:
    using CodeIterator_ = std::span<const char>::iterator;

private:
    std::size_t line_ = 0;

    std::vector<Token> tokens_;
    std::vector<std::string> errors_;

    void addToken_(const TokenType type, Token::LiteralValue&& literal_value = nullptr)
    {
        tokens_.emplace_back(type, std::move(literal_value));
    }

    static bool isIdentifierChar(const CodeIterator_ c) noexcept
    {
        return std::isalnum(*c) || *c == '_' || *c == '-';
    }

    static bool isNewlineChar(const CodeIterator_ c) noexcept
    {
        const bool is_cr = (*c == '\r');
        const bool is_lf = (*c == '\n');
        const bool is_cr_lf = (*c == '\r' && *(c + 1) == '\n');
        const bool is_lf_cr = (*c == '\n' && *(c + 1) == '\r');
        return is_lf || is_cr_lf || is_cr || is_lf_cr;
    }

    void scanMulChars_(CodeIterator_& current, const CodeIterator_ end)
    {
        const CodeIterator_ start = current;

        std::string str;
        str.reserve(4);

        for (; current != end; ++current) {
            if (isIdentifierChar(current)) {
                str += *current;
            }
        }

        Token::paseKeyWords(str).and_then([this](const TokenType type) { addToken_(type); });
        if (std::ranges::all_of(str, [](const char c) { return std::isdigit(c); })) {
            addToken_(TokenType::Number, std::stoi(str));
        } else {
            addToken_(TokenType::Identifier, std::move(str));
        }
    }

    int paren_depth_ = 0;

    [[nodiscard]] bool isInParen() const noexcept
    {
        return paren_depth_ > 0;
    }

public:
    void scan(const std::span<const char> code)
    {
        for (auto it = code.cbegin(); it != code.cend(); ++it) {
            switch (*it) {
                // clang-format off
            case ' ': goto sigle_char_fin;
            case '(': addToken_(TokenType::LeftParen); ++paren_depth_; goto sigle_char_fin;
            case ')': addToken_(TokenType::RightParen); --paren_depth_; goto sigle_char_fin;
            case '{': addToken_(TokenType::LeftBrace); goto sigle_char_fin;
            case '}': addToken_(TokenType::RightBrace); goto sigle_char_fin;
            case '$': addToken_(TokenType::Hash);
                // clang-format on

            sigle_char_fin:
                ++it;
                break;
            default:
                scanMulChars_(it, code.cend());
                break;
            }
        }
    }

    [[nodiscard]] std::span<const Token> tokens() const noexcept
    {
        return tokens_;
    }

    [[nodiscard]] std::span<const std::string> errors() const noexcept
    {
        return errors_;
    }

    [[nodiscard]] bool hasErrors() const noexcept
    {
        return errors_.empty();
    }

    Scanner()  // NOLINT(*-use-equals-default, *-pro-type-member-init)
    {
        tokens_.reserve(512);
        errors_.reserve(4);
    }
};

}  // namespace cms::lexer_parser
