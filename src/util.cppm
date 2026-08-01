/**
 * @file util.cppm
 * @brief
 */

module;

#include <cctype>

#include <string>
#include <algorithm>
#include <ranges>
#include <string_view>

export module cms.util;

export namespace cms::util {

struct EqualIgnoreCase {
    constexpr bool operator()(const std::string_view lhs, const std::string_view rhs) const noexcept
    {
        return std::ranges::equal(lhs, rhs, [](const char c1, const char c2) {
            return std::tolower(c1) == std::tolower(c2);
        });
    }
};

struct StringIgnoreCaseHash {
    std::size_t operator()(const std::string_view sv) const
    {
        std::string lower(sv);
        std::ranges::transform(lower.begin(), lower.end(), lower.begin(), [](const char c) { return std::tolower(c); });
        return std::hash<std::string>{}(lower);
    }
};

template<class... Ts>
struct overloaded : Ts... {
    using Ts::operator()...;
};

inline constexpr std::string operator*(const std::string_view lhs, std::integral auto count)
{
    if (count <= 0) {
        return {};
    }

    std::string result;
    result.reserve(lhs.size() * count);

    for (; count != 0; --count) {
        result.append_range(lhs);
    }

    return result;
}

}  // namespace cms::util
