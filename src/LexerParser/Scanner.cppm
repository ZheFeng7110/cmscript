/**
 * @file Scanner.cppm
 * @brief
 */

module;

#include <cassert>

export module cms.lexer_parser.scanner;

import std;
import cms.config;
import cms.util;
import cms.lexer_parser.token;
import ccc.pipe_operator_helper;

namespace {
using namespace ccc::pipe_operator_helper;
}

export namespace cms::lexer_parser {

class ScanFailedException : public std::exception
{
public:
    [[nodiscard]] inline const char* what() const noexcept override
    {
        return "ScanFailedException";
    }
};

class Scanner
{
private:
    using CodeIterator_ = std::span<const char>::iterator;

    std::size_t line_ = 1;
    std::size_t col_ = 1;

    std::vector<Token> tokens_;
    std::vector<std::string> errors_;

    inline void switchToNextLine_() noexcept
    {
        ++line_;
        col_ = 1;
    }

    struct AddTokenCursorOverride_ {
        std::size_t line;
        std::size_t col;
    };

    inline void addToken_(const TokenType type,
                          Token::LiteralValue&& literal_value = nullptr,
                          const std::optional<AddTokenCursorOverride_> cursor_override = std::nullopt)
    {
        const auto [l, c] = cursor_override.value_or({
            .line = line_,
            .col = col_,
        });
        tokens_.emplace_back(type, std::move(literal_value), l, c);
    }

    static inline bool isIdentifierChar_(const CodeIterator_ c) noexcept
    {
        return std::isalnum(*c) || *c == '_' || *c == '-';
    }

    static inline bool isParenChar_(const CodeIterator_ c) noexcept
    {
        return *c == '(' || *c == ')';
    }

    static inline int isNewlineChar_(const CodeIterator_ c, const CodeIterator_ end) noexcept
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

    bool scanMulChars_()
    {
        const auto isIdentifier = [this](const CodeIterator_ c) {
            return (isIdentifierChar_(c) || isInParen_()) && *c != ' ' && !isParenChar_(c);
        };

        if (!isIdentifier(current_)) {
            return false;
        }

        AddTokenCursorOverride_ cursor_override{line_, col_};

        std::string str;
        str.reserve(4);

        for (; current_ != end_ && isIdentifier(current_); incraceCurrent_()) {
            str += *current_;
        }

        Token::paseKeyWords(str)
            .and_then([this, cursor_override](const TokenType type) -> std::optional<TokenType> {
                addToken_(type, nullptr, cursor_override);
                return type;
            })
            .or_else([this, cursor_override, &str] -> std::optional<TokenType> {
                if (std::ranges::all_of(str, [](const char c) { return std::isdigit(c); })) {
                    addToken_(TokenType::Number, std::stoi(str), cursor_override);
                }
                else {
                    addToken_(TokenType::Identifier, std::move(str), cursor_override);
                }
                return std::nullopt;
            });

        return true;
    }

    bool scanRawString_(bool is_comment)
    {
        if (*current_ != '[') {
            return false;
        }
        AddTokenCursorOverride_ cursor_override{line_, col_};
        incraceCurrent_();

        int l_equals_operator_count = 0;
        for (; current_ != end_ && *current_ == '='; incraceCurrent_()) {
            ++l_equals_operator_count;
        }

        if (current_ == end_) {
            errors_.emplace_back(
                std::format("Code Error: Unexpected end of code while scanning raw string at {}:{}. Expected '['",
                            line_,
                            col_));
            throw ScanFailedException();
        }
        if (*current_ != '[') {
            errors_.emplace_back(
                std::format("Code Error: Unexpected end of code while scanning raw string at {}:{}. Expected '['",
                            line_,
                            col_));
            throw ScanFailedException();
        }
        incraceCurrent_();

        const auto scanRightBracket = [this, l_equals_operator_count](std::string* content) {
            using namespace std::string_view_literals;
            using namespace cms::util;

            while (current_ != end_) {
                if (*current_ == ']') {
                    const auto start = current_;
                    incraceCurrent_();

                    int r_equals_operator_count = 0;
                    for (; current_ != end_ && *current_ == '='; incraceCurrent_()) {
                        ++r_equals_operator_count;
                    }

                    if (current_ == end_) {
                        errors_.emplace_back(
                            std::format("Code Error: Unexpected end of code while scanning raw string at {}:{}. "
                                        "Expected \"]{}]\"",
                                        line_,
                                        col_,
                                        "="sv * l_equals_operator_count));
                        throw ScanFailedException();
                    }

                    if (*current_ == ']') {
                        if (l_equals_operator_count == r_equals_operator_count) {
                            incraceCurrent_();
                            return true;
                        }

                        if (content != nullptr) {
                            content->append(start, current_ + 1);
                        }
                    }

                    incraceCurrent_();
                }
                else if (const auto step = isNewlineChar_(current_, end_); step > 0) {
                    switchToNextLine_();

                    if (content != nullptr) {
                        content->append(current_, current_ + step);
                    }

                    incraceCurrent_(step);
                }
                else {
                    if (content != nullptr) {
                        content->push_back(*current_);
                    }
                    incraceCurrent_();
                }
            }

            errors_.emplace_back(
                std::format("Code Error: Unexpected end of code while scanning raw string at {}:{}. Expected \"]{}]\"",
                            line_,
                            col_,
                            "="sv * l_equals_operator_count));
            throw ScanFailedException();
        };

        if (is_comment) {
            return scanRightBracket(nullptr);
        }

        std::string content;
        content.reserve(16);
        const auto ret = scanRightBracket(&content);
        addToken_(TokenType::RawStringLiteral, std::move(content), cursor_override);
        return ret;
    }

    bool scanComments_()
    {
        if (*current_ != '#') {
            return false;
        }
        incraceCurrent_();

        if (scanRawString_(true)) {
            return true;
        }

        while (current_ != end_) {
            if (const auto step = isNewlineChar_(current_, end_); step > 0) {
                switchToNextLine_();
                incraceCurrent_(step);
                break;
            }
            incraceCurrent_();
        }
        return true;
    }

    bool scanString_()
    {
        if (*current_ != '\"') {
            return false;
        }
        AddTokenCursorOverride_ cursor_override{line_, col_};
        incraceCurrent_();

        std::string content;
        content.reserve(16);

        for (; current_ != end_ && *current_ != '\"' && !isNewlineChar_(current_, end_); incraceCurrent_()) {
            if (*current_ == '\\' && (current_ + 1 != end_)) {
                if (const auto next = current_ + 1; *next == '\"') {
                    content.push_back('\"');
                    incraceCurrent_();
                }
                else if (*next == 'n' || *next == 't' || *next == 'r' || *next == ';' || *next == '$') {
                    content.push_back(*current_);
                    incraceCurrent_();
                    content.push_back(*current_);
                }
                else if (std::isalnum(*next)) {
                    content.push_back(*next);
                    incraceCurrent_();
                }
                else if (const auto step = isNewlineChar_(next, end_); step > 0) {
                    switchToNextLine_();
                    incraceCurrent_(step);
                }
                else if (*next == ' ') {
                    for (; current_ != end_ && *current_ == ' '; incraceCurrent_()) {
                        // do nothing, just skip space
                    }
                    if (current_ == end_) {
                        errors_.emplace_back(
                            std::format("Code Error: Unexpected end of code while scanning string literal at {}:{}. "
                                        "Expected '\"'",
                                        line_,
                                        col_));
                        throw ScanFailedException();
                    }
                    if (const auto step2 = isNewlineChar_(current_, end_)) {
                        if (cms::config.strict_mode) {
                            errors_.emplace_back(
                                std::format("Code Error[--strict]: Should not leave spaces after character \'\\\' in "
                                            "strict mode."));
                        }
                        switchToNextLine_();
                        incraceCurrent_(step2);
                    }
                    else {
                        errors_.emplace_back(
                            std::format("Code Error: Invalid escape sequence '\\{}' at {}:{}", *current_, line_, col_));
                        incraceCurrent_();
                    }
                }
                else {
                    errors_.emplace_back(
                        std::format("Code Error: Invalid escape sequence '\\{}' at {}:{}", *next, line_, col_));
                    incraceCurrent_();
                }

                // then `++current` in the for statement
            }
            else {
                content.push_back(*current_);
            }
        }
        if (current_ == end_) {
            errors_.emplace_back(
                std::format("Code Error: Unexpected end of code while scanning string literal at {}:{}. Expected '\"'",
                            line_,
                            col_));
            throw ScanFailedException();
        }
        if (*current_ == '\"') {
            incraceCurrent_();
            addToken_(TokenType::StringLiteral, std::move(content), cursor_override);
            return true;
        }

        errors_.emplace_back(
            std::format("Code Error: Unexpected end of code while scanning string literal at {}:{}. Expected '\"'. "
                        "If you want to split string on multiple lines, use the backslash character '\\'.",
                        line_,
                        col_));
        throw ScanFailedException();
    }

    int paren_depth_ = 0;

    [[nodiscard]] bool isInParen_() const noexcept
    {
        return paren_depth_ > 0;
    }

private:
    CodeIterator_ current_;
    CodeIterator_ end_;

    void incraceCurrent_(std::size_t step = 1) noexcept
    {
        current_ += step;
        col_ += step;
    }

public:
    void scan(const std::span<const char> code)
    {
        current_ = code.begin();
        end_ = code.end();

        while (current_ != end_) {
            switch (*current_) {
                // clang-format off
            case ' ': goto sigle_char_fin;
            case '(': addToken_(TokenType::LeftParen); ++paren_depth_; goto sigle_char_fin;
            case ')': addToken_(TokenType::RightParen); --paren_depth_; goto sigle_char_fin;
            case '{': addToken_(TokenType::LeftBrace); goto sigle_char_fin;
            case '}': addToken_(TokenType::RightBrace); goto sigle_char_fin;
            case '$': addToken_(TokenType::Dollar);
                // clang-format on

            sigle_char_fin:
                incraceCurrent_();
                break;
            default:
                if (const auto step = isNewlineChar_(current_, code.cend()); step > 0) {
                    if (!isInParen_()) {
                        addToken_(TokenType::EndLine);
                    }

                    switchToNextLine_();
                    incraceCurrent_(step);
                    break;
                }

                if (scanComments_()) {
                    break;
                }
                if (scanRawString_(false)) {
                    break;
                }
                if (scanString_()) {
                    break;
                }
                if (scanMulChars_()) {
                    break;
                }

                assert(current_ != code.cend());
                errors_.emplace_back(
                    std::format("Code Error: Invalid character '{}' at {}:{}", *current_, line_, col_));
                incraceCurrent_();
                break;
            }
        }

        addToken_(TokenType::Eof);
    }

    [[nodiscard]] inline const std::vector<Token>& tokens() const noexcept
    {
        return tokens_;
    }
    [[nodiscard]] inline std::vector<Token>&& tokens() && noexcept
    {
        return tokens_ > move_to();
    }

    [[nodiscard]] inline std::span<const std::string> errors() const noexcept
    {
        return errors_;
    }

    [[nodiscard]] inline bool hasErrors() const noexcept
    {
        return !errors_.empty();
    }

    inline Scanner()  // NOLINT(*-use-equals-default, *-pro-type-member-init)
    {
        tokens_.reserve(512);
        errors_.reserve(4);
    }
};

}  // namespace cms::lexer_parser
