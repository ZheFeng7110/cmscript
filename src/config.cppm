/**
 * @file config.cppm
 * @brief
 */

module;

#include <string>
#include <format>

export module cms.config;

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

}  // namespace cms
