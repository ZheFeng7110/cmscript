/**
 * @file Scanner.cppm
 * @brief
 */

module;

#include <cstddef>
#include <cctype>
#include <cassert>

#include <algorithm>
#include <span>
#include <string>
#include <vector>
#include <variant>
#include <format>
#include <utility>
#include <exception>

export module cms.lexer_parser.scanner;

import cms.config;
import cms.util;
import cms.lexer_parser.token;

export namespace cms::lexer_parser {

class ScanFailedException : public std::exception
{
public:
    [[nodiscard]] const char* what() const noexcept override
    {
        return "ScanFailedException";
    }
};

class Scanner
{
public:
    using CodeIterator_ = std::span<const char>::iterator;

private:
    std::size_t line_ = 1;

    std::vector<Token> tokens_;
    std::vector<std::string> errors_;

    void addToken_(const TokenType type, Token::LiteralValue&& literal_value = nullptr)
    {
        tokens_.emplace_back(type, std::move(literal_value));
    }

    static bool isIdentifierChar_(const CodeIterator_ c) noexcept
    {
        return std::isalnum(*c) || *c == '_' || *c == '-';
    }

    static bool isParenChar_(const CodeIterator_ c) noexcept
    {
        return *c == '(' || *c == ')';
    }

    static int isNewlineChar_(const CodeIterator_ c, const CodeIterator_ end) noexcept
    {
        const bool is_cr = (*c == '\r');
        const bool is_lf = (*c == '\n');
        if (is_cr || is_lf) {
            return 1;
        }

        if (c + 1 == end) {
            return 0;
        }

        const bool is_cr_lf = (*c == '\r' && *(c + 1) == '\n');
        const bool is_lf_cr = (*c == '\n' && *(c + 1) == '\r');
        if (is_cr_lf || is_lf_cr) {
            return 2;
        }
        return 0;
    }

    bool scanMulChars_(CodeIterator_& current, const CodeIterator_ end)
    {
        const auto isIdentifier = [this](const CodeIterator_ c) {
            return (isIdentifierChar_(c) || isInParen_()) && *c != ' ' && !isParenChar_(c);
        };

        if (!isIdentifier(current)) {
            return false;
        }

        std::string str;
        str.reserve(4);

        for (; current != end && isIdentifier(current); ++current) {
            str += *current;
        }

        Token::paseKeyWords(str)
            .and_then([this](const TokenType type) -> std::optional<TokenType> {
                addToken_(type);
                return type;
            })
            .or_else([this, &str] -> std::optional<TokenType> {
                if (std::ranges::all_of(str, [](const char c) { return std::isdigit(c); })) {
                    addToken_(TokenType::Number, std::stoi(str));
                }
                else {
                    addToken_(TokenType::Identifier, std::move(str));
                }
                return std::nullopt;
            });

        return true;
    }

    bool scanRawString_(CodeIterator_& current, const CodeIterator_ end, bool is_comment)
    {
        if (*current != '[') {
            return false;
        }
        ++current;

        int l_equals_operator_count = 0;
        for (; current != end && *current == '='; ++current) {
            ++l_equals_operator_count;
        }

        if (current == end) {
            errors_.emplace_back(
                std::format("Code Error: Unexpected end of code while scanning raw string at line {}. Expected '['",
                            line_));
            throw ScanFailedException();
        }
        if (*current != '[') {
            errors_.emplace_back(
                "Code Error: Unexpected end of code while scanning raw string at line {}. Expected '['",
                line_);
            throw ScanFailedException();
        }
        ++current;

        const auto scanRightBracket = [this, &current, end, l_equals_operator_count](std::string* content) {
            using namespace std::string_view_literals;
            using namespace cms::util;

            while (current != end) {
                if (*current == ']') {
                    const auto start = current;
                    ++current;

                    int r_equals_operator_count = 0;
                    for (; current != end && *current == '='; ++current) {
                        ++r_equals_operator_count;
                    }

                    if (current == end) {
                        errors_.emplace_back(
                            std::format("Code Error: Unexpected end of code while scanning raw string at line {}. "
                                        "Expected \"]{}]\"",
                                        line_,
                                        "="sv * l_equals_operator_count));
                        throw ScanFailedException();
                    }

                    if (*current == ']') {
                        if (l_equals_operator_count == r_equals_operator_count) {
                            ++current;
                            return true;
                        }

                        if (content != nullptr) {
                            content->append(start, current + 1);
                        }
                    }

                    ++current;
                }
                else if (const auto step = isNewlineChar_(current, end); step > 0) {
                    ++line_;

                    if (content != nullptr) {
                        content->append(current, current + step);
                    }

                    current += step;
                }
                else {
                    if (content != nullptr) {
                        content->push_back(*current);
                    }
                    ++current;
                }
            }

            errors_.emplace_back(std::format(
                "Code Error: Unexpected end of code while scanning raw string at line {}. Expected \"]{}]\"",
                line_,
                "="sv * l_equals_operator_count));
            throw ScanFailedException();
        };

        if (is_comment) {
            return scanRightBracket(nullptr);
        }

        std::string content;
        content.reserve(16);
        const auto ret = scanRightBracket(&content);
        addToken_(TokenType::RawStringLiteral, std::move(content));
        return ret;
    }

    bool scanComments_(CodeIterator_& current, const CodeIterator_ end)
    {
        if (*current != '#') {
            return false;
        }
        ++current;

        if (scanRawString_(current, end, true)) {
            return true;
        }

        while (current != end) {
            if (const auto step = isNewlineChar_(current, end); step > 0) {
                ++line_;
                current += step;
                break;
            }
            ++current;
        }
        return true;
    }

    bool scanString_(CodeIterator_& current, const CodeIterator_ end)
    {
        if (*current != '\"') {
            return false;
        }
        ++current;

        std::string content;
        content.reserve(16);

        for (; current != end && *current != '\"' && !isNewlineChar_(current, end); ++current) {
            if (*current == '\\' && (current + 1 != end)) {
                if (const auto next = current + 1; *next == '\"') {
                    content.push_back('\"');
                    ++current;
                }
                else if (*next == 'n' || *next == 't' || *next == 'r' || *next == ';' || *next == '$') {
                    content.push_back(*current);
                    ++current;
                    content.push_back(*current);
                }
                else if (std::isalnum(*next)) {
                    content.push_back(*next);
                    ++current;
                }
                else if (const auto step = isNewlineChar_(next, end); step > 0) {
                    ++line_;
                    current += step;
                }
                else if (*next == ' ') {
                    for (; current != end && *current == ' '; ++current) {
                        // do nothing, just skip space
                    }
                    if (current == end) {
                        errors_.emplace_back(
                            std::format("Code Error: Unexpected end of code while scanning string literal at line {}. "
                                        "Expected '\"'",
                                        line_));
                        throw ScanFailedException();
                    }
                    if (const auto step2 = isNewlineChar_(current, end)) {
                        if (cms::config.strict_mode) {
                            errors_.emplace_back(
                                std::format("Code Error[--strict]: Should not leave spaces after character \'\\\' in "
                                            "strict mode."));
                        }
                        ++line_;
                        current += step2;
                    }
                    else {
                        errors_.emplace_back(
                            std::format("Code Error: Invalid escape sequence '\\{}' at line {}", *current, line_));
                        ++current;
                    }
                }
                else {
                    errors_.emplace_back(
                        std::format("Code Error: Invalid escape sequence '\\{}' at line {}", *next, line_));
                    ++current;
                }

                // then `++current` in the for statement
            }
            else {
                content.push_back(*current);
            }
        }
        if (current == end) {
            errors_.emplace_back(std::format(
                "Code Error: Unexpected end of code while scanning string literal at line {}. Expected '\"'",
                line_));
            throw ScanFailedException();
        }
        if (*current == '\"') {
            ++current;
            addToken_(TokenType::StringLiteral, std::move(content));
            return true;
        }

        errors_.emplace_back(
            std::format("Code Error: Unexpected end of code while scanning string literal at line {}. Expected '\"'. "
                        "If you want to split string on multiple lines, use the backslash character '\\'.",
                        line_));
        throw ScanFailedException();
    }

    int paren_depth_ = 0;

    [[nodiscard]] bool isInParen_() const noexcept
    {
        return paren_depth_ > 0;
    }

public:
    void scan(const std::span<const char> code)
    {
        for (auto it = code.cbegin(); it != code.cend();) {
            switch (*it) {
                // clang-format off
            case ' ': goto sigle_char_fin;
            case '(': addToken_(TokenType::LeftParen); ++paren_depth_; goto sigle_char_fin;
            case ')': addToken_(TokenType::RightParen); --paren_depth_; goto sigle_char_fin;
            case '{': addToken_(TokenType::LeftBrace); goto sigle_char_fin;
            case '}': addToken_(TokenType::RightBrace); goto sigle_char_fin;
            case '$': addToken_(TokenType::Dollar);
                // clang-format on

            sigle_char_fin:
                ++it;
                break;
            default:
                if (const auto step = isNewlineChar_(it, code.cend()); step > 0) {
                    ++line_;
                    it += step;
                    if (!isInParen_()) {
                        addToken_(TokenType::EndLine);
                    }
                    break;
                }

                if (scanComments_(it, code.cend())) {
                    break;
                }
                if (scanRawString_(it, code.cend(), false)) {
                    break;
                }
                if (scanString_(it, code.cend())) {
                    break;
                }
                if (scanMulChars_(it, code.cend())) {
                    break;
                }

                assert(it != code.cend());
                errors_.emplace_back(std::format("Code Error: Invalid character '{}' at line {}", *it, line_));
                ++it;
                break;
            }
        }

        addToken_(TokenType::Eof);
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
        return !errors_.empty();
    }

    Scanner()  // NOLINT(*-use-equals-default, *-pro-type-member-init)
    {
        tokens_.reserve(512);
        errors_.reserve(4);
    }
};

}  // namespace cms::lexer_parser
