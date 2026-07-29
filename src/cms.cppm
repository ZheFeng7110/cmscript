/**
 * @file cms.cppm
 * @brief
 */

module;

#include <format>
#include <print>
#include <string>
#include <string_view>
#include <filesystem>
#include <vector>
#include <span>
#include <optional>
#include <fstream>
#include <memory>

export module cms.app;

import cms.lexer_parser.scanner;
import cms.lexer_parser.token;

export namespace cms {

class Version
{
public:
    std::size_t major = 0;
    std::size_t minor = 0;
    std::size_t patch = 0;

    [[nodiscard]] std::string versionString() const
    {
        return std::format("v{}.{}.{}", major, minor, patch);
    }
} inline constexpr version;

}  // namespace cms

namespace cms::arg_pase {

export enum class ExitCode : int {
    Succeed = 0,
    NoArguments,
    ErrorArgument,
    FileNotFound,
    FileNotOpen,
    InternalError,
};

namespace {

std::string helpString()
{
    using namespace std::string_view_literals;

    const auto title = "cmscript"sv;
    const auto ver = version.versionString();

    const auto help = R"**(
Usage: cmscript [special options...] [variables...] -P <cmake-script-file> [-- <unparsed-options>...]

[special options...]
    on developing

[variables...]
    -D <var>=<value>            Set a cmake variable to cmake script.

-P <cmake-script-file>
    Process the given cmake file as a script written in CMake language. No configuration or build steps
    are performed, and the cache is not modified. If you use -D to define variables, you must do so
    before the -P parameter.

[-- <unparsed-options>...]
    Any subsequent options after `--` will not be parsed by cmscript, but they are still included in the
    `CMAKE_ARGV<n>` variable set passed to the script (including `--` itself)

Other arguments
    help h --help -h -? /help /h /?    Print this help message and exit.
    --version -v                Print version information and exit.
)**"sv;

    const auto result = std::format("{} - {}{}", title, ver, help);
    return result;
}

}  // namespace

export ExitCode runScript(const std::span<const char> code) noexcept
{
    auto scanner = std::make_unique<cms::lexer_parser::Scanner>();

    scanner->scan(code);

    for (const auto& e : scanner->tokens()) {
        std::println("{} ", e);
    }
    return ExitCode::Succeed;
}

export ExitCode runScriptWithFile(const std::string_view script_file_dir_name,
                                  std::optional<std::span<std::string_view>> unparsed_options = std::nullopt)
{
    namespace fs = std::filesystem;

    const fs::path path{script_file_dir_name};
    if (!fs::exists(path)) {
        std::println("Error: File \"{}\" does not exist.", path.generic_string());
        return ExitCode::FileNotFound;
    }
    if (!fs::is_regular_file(path)) {
        std::println("Error: File \"{}\" is not a regular file.", path.generic_string());
        return ExitCode::FileNotFound;
    }

    std::ifstream file{path};
    if (!file.is_open()) {
        std::println("Error: Failed to open file \"{}\"", path.generic_string());
        return ExitCode::FileNotOpen;
    }

    const std::vector<char> code_content{std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>()};
    return runScript(code_content);
}

export ExitCode app_main(const int argc, const char* const argv[])
{
    if (argc == 1) {
        std::println("{}", helpString());
        return ExitCode::NoArguments;
    }

    if (argc < 2) {
        std::println("Internal Error: Invalid value of `argc` (argc = {}).", argc);
        return ExitCode::InternalError;
    }
    if (const std::string_view argv1 = argv[1]; argv1 == "help" || argv1 == "h" || argv1 == "--help" || argv1 == "-h" ||
                                                argv1 == "-?" || argv1 == "/help" || argv1 == "/h" || argv1 == "/?") {
        std::println("{}", helpString());
        return ExitCode::Succeed;
    }
    if (const std::string_view argv1 = argv[1]; argv1 == "--version" || argv1 == "-v") {
        std::println("cmscript - {}", version.versionString());
        return ExitCode::Succeed;
    }

    int current_arg_idx = 1;
    for (; current_arg_idx < argc; ++current_arg_idx) {
        const std::string_view argvi = argv[current_arg_idx];
        if (argvi == "-P") {
            break;
        }
    }

    ++current_arg_idx;
    const std::string_view script_file_dir_name = argv[current_arg_idx];
    ++current_arg_idx;

    if (current_arg_idx >= argc) {
        return runScriptWithFile(script_file_dir_name);
    }
    if (const std::string_view current_arg = argv[current_arg_idx]; current_arg == "--") {
        std::vector<std::string_view> unparsed_options;
        for (; current_arg_idx < argc; ++current_arg_idx) {
            unparsed_options.emplace_back(argv[current_arg_idx]);
        }
        return runScriptWithFile(script_file_dir_name, unparsed_options);
    }

    std::println("Invalid argument to cmscript. Use `cmscript --help` for help.");
    return ExitCode::ErrorArgument;
}

}  // namespace cms::arg_pase
