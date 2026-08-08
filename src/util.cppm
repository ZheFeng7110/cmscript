/**
 * @file util.cppm
 * @brief
 */

module;

export module cms.util;

import std;
import ccc.pipe_operator_helper;

export namespace cms::util {

struct EqualIgnoreCase {
    inline bool operator()(const std::string_view lhs, const std::string_view rhs) const noexcept
    {
        return std::ranges::equal(lhs, rhs, [](const unsigned char c1, const unsigned char c2) {
            return std::tolower(c1) == std::tolower(c2);
        });
    }
};

struct StringIgnoreCaseHash {
    inline std::size_t operator()(const std::string_view sv) const
    {
        std::string lower(sv);
        std::ranges::transform(lower.begin(), lower.end(), lower.begin(), [](const unsigned char c) {
            return std::tolower(c);
        });
        return std::hash<std::string>{}(lower);
    }
};

struct ToUpper : public ccc::pipe_operator_helper::pipe_operator<ToUpper, 1> {
    using ccc::pipe_operator_helper::pipe_operator<ToUpper, 1>::operator();

    inline const char* operator()(char* str, const std::size_t length) const
    {
        std::ranges::transform(str, str + length, str, [](const unsigned char c) { return std::toupper(c); });
        return str;
    }
    inline const char* operator()(char* str) const
    {
        return this->operator()(str, std::strlen(str));
    }

    inline std::string operator()(std::string str) const
    {
        std::ranges::transform(str.begin(), str.end(), str.begin(), [](const unsigned char c) {
            return std::toupper(c);
        });
        return str;
    }

    inline char operator()(const char ch) const
    {
        using namespace ccc::pipe_operator_helper;
        return std::toupper(ch > cast_to<const unsigned char>()) > cast_to<char>();
    }
} inline constexpr toUpper{};

struct ToLower : public ccc::pipe_operator_helper::pipe_operator<ToLower, 1> {
    using ccc::pipe_operator_helper::pipe_operator<ToLower, 1>::operator();

    inline const char* operator()(char* str, const std::size_t length) const
    {
        std::ranges::transform(str, str + length, str, [](const unsigned char c) { return std::tolower(c); });
        return str;
    }
    inline const char* operator()(char* str) const
    {
        return this->operator()(str, std::strlen(str));
    }

    inline std::string operator()(std::string str) const
    {
        std::ranges::transform(str.begin(), str.end(), str.begin(), [](const unsigned char c) {
            return std::tolower(c);
        });
        return str;
    }

    inline char operator()(const char ch) const
    {
        using namespace ccc::pipe_operator_helper;
        return std::tolower(ch > cast_to<const unsigned char>()) > cast_to<char>();
    }
} inline constexpr toLower{};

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
