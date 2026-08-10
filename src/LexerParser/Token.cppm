/**
 * @file Token.cppm
 * @brief
 */

module;

export module cms.lexer_parser.token;

import std;
import cms.util;
import magic_enum;

export namespace cms::lexer_parser {

enum class TokenType {
    // clang-format off

    // Operators
    LeftParen, RightParen, Dollar, LeftBrace, RightBrace,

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

    // Keywords for if
    Command, Defined, Diagnostic, Exists, Policy, Target, Test,
    IsReadable, IsWritable, IsExecutable, IsDirectory, IsSymlink, IsAbsolute,
    Matches, Less, Greater, Equal, LessEqual, GreaterEqual, Strless, Strgreater,
    Strequal, StrlessEqual, StrgreaterEqual,
    VersionLess, VersionGreater, VersionEqual, VersionLessEqual, VersionGreaterEqual,
    PathEqual, InList, IsNewerThan,
    Not, And, Or,

    // Special
    Eof, EndLine,

    // clang-format on
};

}  // namespace cms::lexer_parser

export {
    inline std::ostream& operator<<(std::ostream& os, const cms::lexer_parser::TokenType type)
    {
        return os << magic_enum::enum_name(type);
    }

    template<>
    struct std::formatter<cms::lexer_parser::TokenType> {
        inline constexpr auto parse(std::format_parse_context& ctx)
        {
            auto it = ctx.begin();
            if (it != ctx.end() && *it != '}') {
                throw std::format_error("invalid format for TokenType");
            }
            return it;
        }

        template<typename FormatContext>
        inline auto format(const cms::lexer_parser::TokenType& t, FormatContext& ctx) const
        {
            return std::format_to(ctx.out(), "{}", magic_enum::enum_name(t));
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
    std::size_t line_;
    std::size_t col_;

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

                // Keywords for if
                {"command", TokenType::Command},
                {"defined", TokenType::Defined},
                {"diagnostic", TokenType::Diagnostic},
                {"exists", TokenType::Exists},
                {"policy", TokenType::Policy},
                {"target", TokenType::Target},
                {"test", TokenType::Test},
                {"is_readable", TokenType::IsReadable},
                {"is_writable", TokenType::IsWritable},
                {"is_executable", TokenType::IsExecutable},
                {"is_directory", TokenType::IsDirectory},
                {"is_symlink", TokenType::IsSymlink},
                {"is_absolute", TokenType::IsAbsolute},
                {"matches", TokenType::Matches},
                {"less", TokenType::Less},
                {"greater", TokenType::Greater},
                {"equal", TokenType::Equal},
                {"less_equal", TokenType::LessEqual},
                {"greater_equal", TokenType::GreaterEqual},
                {"strless", TokenType::Strless},
                {"strgreater", TokenType::Strgreater},
                {"strequal", TokenType::Strequal},
                {"strless_equal", TokenType::StrlessEqual},
                {"strgreater_equal", TokenType::StrgreaterEqual},
                {"version_less", TokenType::VersionLess},
                {"version_greater", TokenType::VersionGreater},
                {"version_equal", TokenType::VersionEqual},
                {"version_less_equal", TokenType::VersionLessEqual},
                {"version_greater_equal", TokenType::VersionGreaterEqual},
                {"path_equal", TokenType::PathEqual},
                {"in_list", TokenType::InList},
                {"is_newer_than", TokenType::IsNewerThan},
                {"not", TokenType::Not},
                {"and", TokenType::And},
                {"or", TokenType::Or},
            };

public:
    inline Token(const TokenType type, LiteralValue&& value, const std::size_t line, const std::size_t col)
        : type_(type), value_(std::move(value)), line_(line), col_(col)
    {
    }

    inline Token(const Token&) = default;

    inline Token(Token&& other) noexcept
        : type_(std::move(other.type_)),
          value_(std::move(other.value_)),
          line_(std::move(other.line_)),
          col_(std::move(other.col_))
    {
    }

    [[nodiscard]] inline TokenType type() const noexcept
    {
        return type_;
    }

    [[nodiscard]] inline const LiteralValue& value() const noexcept
    {
        return value_;
    }

    [[nodiscard]] inline std::size_t line() const noexcept
    {
        return line_;
    }

    [[nodiscard]] inline std::size_t col() const noexcept
    {
        return col_;
    }

    static inline std::optional<TokenType> paseKeyWords(const std::string_view str)
    {
        if (const auto it = keywords_map_.find(str); it != keywords_map_.end()) {
            return it->second;
        }
        return std::nullopt;
    }

    friend inline std::ostream& operator<<(std::ostream& os, const Token& t)
    {
        std::visit(cms::util::overloaded{
                       [&os, &t](const std::nullptr_t&) {
                           os << "Token[Type = " << t.type_ << ", Line:Col = " << t.line_ << ':' << t.col_ << "]";
                       },
                       [&os, &t](const int& i) {
                           os << "Token[Type = " << t.type_ << ", Value = " << i << ", Line:Col = " << t.line_ << ':'
                              << t.col_ << "]";
                       },
                       [&os, &t](const std::string& s) {
                           os << "Token[Type = " << t.type_ << ", Value = \"" << s << ", Line:Col = " << t.line_ << ':'
                              << t.col_ << "\"]";
                       },
                   },
                   t.value_);
        return os;
    }
};

}  // namespace cms::lexer_parser

export {
    template<>
    struct std::formatter<cms::lexer_parser::Token> {
        inline constexpr auto parse(std::format_parse_context& ctx)
        {
            auto it = ctx.begin();
            if (it != ctx.end() && *it != '}') {
                throw std::format_error("invalid format for Token");
            }
            return it;
        }

        template<typename FormatContext>
        inline auto format(const cms::lexer_parser::Token& t, FormatContext& ctx) const
        {
            return std::visit(cms::util::overloaded{
                                  [&t, &ctx](const std::nullptr_t&) {
                                      return std::format_to(ctx.out(),
                                                            "Token[Type = {}, Line:Col = {}:{}]",
                                                            t.type_,
                                                            t.line_,
                                                            t.col_);
                                  },
                                  [&t, &ctx](const int& i) {
                                      return std::format_to(ctx.out(),
                                                            "Token[Type = {}, Value = {}, Line:Col = {}:{}]",
                                                            t.type_,
                                                            i,
                                                            t.line_,
                                                            t.col_);
                                  },
                                  [&t, &ctx](const std::string& s) {
                                      return std::format_to(ctx.out(),
                                                            "Token[Type = {}, Value = \"{}\", Line:Col = {}:{}]",
                                                            t.type_,
                                                            s,
                                                            t.line_,
                                                            t.col_);
                                  },
                              },
                              t.value_);
        }
    };
}
