/**
 * @file Token.cppm
 * @brief
 */

module;

#include <algorithm>
#include <unordered_map>
#include <optional>
#include <string_view>
#include <utility>
#include <variant>
#include <string>
#include <format>
#include <iostream>

export module cms.lexer_parser.token;

import cms.util;

export namespace cms::lexer_parser {

enum class TokenType {
    // clang-format off

    // Operators
    LeftParen, RightParen, Hash, LeftBrace, RightBrace,

    // Literals.
    Identifier, StringLiteral, RawStringLiteral, Number,

    // Keywords
    Set, Unset,
    If, Else, Elseif, Endif,
    While, Endwhile,
    Foreach, Endforeach,
    Break, Continue, Return,
    Function, Endfunction,
    Macro, Endmacro,
    Block, Endblock,
    Include, IncludeGuard,
    String, List,
    Message,
    Math,
    Option,
    CmakeLanguage,

    CmakeDiagnostic,
    CmakeHostSystemInformation,
    CmakeMinimumRequired,
    CmakeParseArguments,
    CmakePath,
    CmakePkgConfig,
    CmakePolicy,
    ConfigureFile,
    ExecuteProcess,
    FindFile, FindLibrary, FindPackage, FindPath, FindProgram,
    GetCmakeProperty, GetDirectoryProperty,
    GetFilenameComponent, GetProperty,
    LoadCache,
    MarkAsAdvanced,
    SeparateArguments,
    SetDirectoryProperties, SetProperty,
    SiteName,
    VariableWatch,

    // Special
    Eof, EndLine,

    // clang-format on
};

}  // namespace cms::lexer_parser

export std::ostream& operator<<(std::ostream& os, cms::lexer_parser::TokenType type)
{
    return os << (int)type;
}

export {
    template<>
    struct std::formatter<cms::lexer_parser::TokenType> {
    private:
        //std::formatter<int> int_formatter;

    public:
        constexpr auto parse(std::format_parse_context& ctx)
        {
            auto it = ctx.begin();
            if (it != ctx.end() && *it != '}') {
                throw std::format_error("invalid format for Point");
            }
            return it;
        }

        template<typename FormatContext>
        decltype(auto) format(const cms::lexer_parser::TokenType& t, FormatContext& ctx)
        {
            return std::format_to(ctx.out(), "TokenType[{}]", static_cast<int>(t));
        }
    };
}

export namespace cms::lexer_parser {

class Token
{
public:
    friend struct std::formatter<cms::lexer_parser::Token>;

    using LiteralValue = std::variant<std::nullptr_t, int, std::string>;

private:
    TokenType type_;
    LiteralValue value_;

    static inline const std::
        unordered_map<std::string_view, TokenType, util::StringIgnoreCaseHash, util::EqualIgnoreCase>
            keywords_map_{
                {"set", TokenType::Set},
                {"unset", TokenType::Unset},
                {"if", TokenType::If},
                {"else", TokenType::Else},
                {"elseif", TokenType::Elseif},
                {"endif", TokenType::Endif},
                {"while", TokenType::While},
                {"endwhile", TokenType::Endwhile},
                {"foreach", TokenType::Foreach},
                {"endforeach", TokenType::Endforeach},
                {"break", TokenType::Break},
                {"continue", TokenType::Continue},
                {"return", TokenType::Return},
                {"function", TokenType::Function},
                {"endfunction", TokenType::Endfunction},
                {"macro", TokenType::Macro},
                {"endmacro", TokenType::Endmacro},
                {"block", TokenType::Block},
                {"endblock", TokenType::Endblock},
                {"include", TokenType::Include},
                {"include_guard", TokenType::IncludeGuard},
                {"string", TokenType::String},
                {"list", TokenType::List},
                {"message", TokenType::Message},
                {"math", TokenType::Math},
                {"option", TokenType::Option},
                {"cmake_language", TokenType::CmakeLanguage},
                {"cmake_diagnostic", TokenType::CmakeDiagnostic},
                {"cmake_host_system_information", TokenType::CmakeHostSystemInformation},
                {"cmake_minimum_required", TokenType::CmakeMinimumRequired},
                {"cmake_parse_arguments", TokenType::CmakeParseArguments},
                {"cmake_path", TokenType::CmakePath},
                {"cmake_pkg_config", TokenType::CmakePkgConfig},
                {"cmake_policy", TokenType::CmakePolicy},
                {"configure_file", TokenType::ConfigureFile},
                {"execute_process", TokenType::ExecuteProcess},
                {"find_file", TokenType::FindFile},
                {"find_library", TokenType::FindLibrary},
                {"find_package", TokenType::FindPackage},
                {"find_path", TokenType::FindPath},
                {"find_program", TokenType::FindProgram},
                {"get_cmake_property", TokenType::GetCmakeProperty},
                {"get_directory_property", TokenType::GetDirectoryProperty},
                {"get_filename_component", TokenType::GetFilenameComponent},
                {"get_property", TokenType::GetProperty},
                {"load_cache", TokenType::LoadCache},
                {"mark_as_advanced", TokenType::MarkAsAdvanced},
                {"separate_arguments", TokenType::SeparateArguments},
                {"set_directory_properties", TokenType::SetDirectoryProperties},
                {"set_property", TokenType::SetProperty},
                {"site_name", TokenType::SiteName},
                {"variable_watch", TokenType::VariableWatch},
            };

public:
    Token(const TokenType type, LiteralValue&& value) : type_(type), value_(std::move(value)) {}

    [[nodiscard]] TokenType type() const noexcept
    {
        return type_;
    }

    [[nodiscard]] const LiteralValue& value() const noexcept
    {
        return value_;
    }

    static std::optional<TokenType> paseKeyWords(const std::string_view str)
    {
        if (const auto it = keywords_map_.find(str); it != keywords_map_.end()) {
            return it->second;
        }
        return std::nullopt;
    }

    friend std::ostream& operator<<(std::ostream& os, const Token& t)
    {
        std::visit(
            cms::util::overloaded{
                [&os, &t](const std::nullptr_t&) { os << "Token[Type = " << t.type_ << "]"; },
                [&os, &t](const int& i) { os << "Token[Type = " << t.type_ << ", Value = " << i << "]"; },
                [&os, &t](const std::string& s) { os << "Token[Type = " << t.type_ << ", Value = \"" << s << "\"]"; },
            },
            t.value_);
        return os;
    }
};

}  // namespace cms::lexer_parser

export {
    template<>
    struct std::formatter<cms::lexer_parser::Token> {
    private:
        //std::formatter<int> int_formatter;

    public:
        constexpr auto parse(std::format_parse_context& ctx)
        {
            auto it = ctx.begin();
            if (it != ctx.end() && *it != '}') {
                throw std::format_error("invalid format for Point");
            }
            return it;
        }

        template<typename FormatContext>
        decltype(auto) format(const cms::lexer_parser::Token& t, FormatContext& ctx)
        {
            return std::visit<decltype(ctx.out())>(
                cms::util::overloaded{
                    [&t, &ctx](const std::nullptr_t&) {
                        return std::vformat_to(ctx.out(), "Token[Type = {}]", std::make_format_args(t.type_));
                    },
                    [&t, &ctx](const int& i) {
                        return std::vformat_to(ctx.out(),
                                               "Token[Type = {}, Value = {}]",
                                               std::make_format_args(t.type_, i));
                    },
                    [&t, &ctx](const std::string& s) {
                        return std::vformat_to(ctx.out(),
                                               "Token[Type = {}, Value = \"{}\"]",
                                               std::make_format_args(t.type_, s));
                    },
                },
                t.value_);
        }
    };
}
