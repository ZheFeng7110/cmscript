/**
 * @file config.cppm
 * @brief
 */

module;

export module cms.config;

import std;

export namespace cms {

class Version
{
public:
    std::size_t major;
    std::size_t minor;
    std::size_t patch;

    [[nodiscard]] std::string versionString() const
    {
        return std::format("v{}.{}.{}", major, minor, patch);
    }
} inline constexpr version{0, 0, 0};

struct Config {
    bool strict_mode = false;

    [[nodiscard]] std::string to_string() const
    {
        return std::format("Config{{ strict_mode={} }}", strict_mode);
    }
} inline config{};

enum class ExitCode : int {
    Succeed = 0,

    NoArguments,
    ErrorArgument,

    FileNotFound,
    FileNotOpen,

    ScannerError,

    InternalError,
};

class TodoException : public std::exception
{
private:
    std::string msg_;

public:
    explicit TodoException(std::string str) : msg_(str) {}

    const char* what() const noexcept override
    {
        return msg_.c_str();
    }
};

template<typename... Ts>
[[noreturn]] inline void TODO(const std::format_string<Ts...> fmt, Ts&&... args)
{
    throw TodoException(std::format(fmt, std::forward<Ts>(args)...));
}

[[noreturn]] inline void TODO()
{
    throw TodoException("TodoException");
}

}  // namespace cms
