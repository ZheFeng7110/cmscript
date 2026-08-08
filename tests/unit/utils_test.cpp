/**
 * @file utils_test.cpp
 * @brief
 */

import std;
import boost.ut;
import cms.util;
import ccc.pipe_operator_helper;

int main()
{
    using namespace std::string_view_literals;
    using namespace boost::ext::ut;
    using namespace cms::util;
    using namespace ccc::pipe_operator_helper;

    suite<"EqualIgnoreCase Test"> EqualIgnoreCaseTest = [] {
        "same case equal"_test = [] {
            expect(EqualIgnoreCase{}("abc", "abc"));
            expect(EqualIgnoreCase{}("ABC", "ABC"));
        };
        "different case equal"_test = [] {
            expect(EqualIgnoreCase{}("abc", "AbC"));
            expect(EqualIgnoreCase{}("HeLLo", "hElLo"));
            expect(EqualIgnoreCase{}("ABC123", "abc123"));
            expect(EqualIgnoreCase{}(std::string{"Hello"}, std::string_view{"hELLO"}));
        };
        "both empty equal"_test = [] {
            expect(EqualIgnoreCase{}("", ""));
        };
        "different content"_test = [] {
            expect(!EqualIgnoreCase{}("abc", "abd"));
            expect(!EqualIgnoreCase{}("abc", "abcd"));
            expect(!EqualIgnoreCase{}("abc", ""));
        };
    };

    suite<"StringIgnoreCaseHash Test"> StringIgnoreCaseHashTest = [] {
        "case insensitive hash"_test = [] {
            expect(StringIgnoreCaseHash{}("abc") == StringIgnoreCaseHash{}("AbC"));
            expect(StringIgnoreCaseHash{}("HeLLo") == StringIgnoreCaseHash{}("hello"));
        };
        "different strings hash differently"_test = [] {
            expect(StringIgnoreCaseHash{}("abc") != StringIgnoreCaseHash{}("abd"));
            expect(StringIgnoreCaseHash{}("") != StringIgnoreCaseHash{}("a"));
        };
        "unordered set integration"_test = [] {
            std::unordered_set<std::string, StringIgnoreCaseHash, EqualIgnoreCase> set;
            set.insert("Hello");
            expect(set.size() == 1);
            expect(set.contains("HELLO"));
            expect(set.contains("hello"));
            expect(!set.contains("world"));
        };
    };

    suite<"ToUpper Test"> ToUpperTest = [] {
        "std::string"_test = [] {
            expect(toUpper(std::string{"aBcDeF"}) == "ABCDEF");
            expect(toUpper(std::string{"123!@#"}) == "123!@#");
            expect(toUpper(std::string{}) == "");
        };
        "char"_test = [] {
            expect(toUpper('a') == 'A');
            expect(toUpper('z') == 'Z');
            expect(toUpper('A') == 'A');
            expect(toUpper('1') == '1');
        };
        "char* null terminated"_test = [] {
            char str[] = "AbCdEf";
            expect(toUpper(str) == str);
            expect(std::string_view(str) == "ABCDEF");
        };
        "char* with length"_test = [] {
            char str[] = "aBcDeF";
            expect(toUpper(str, 3) == str);
            expect(std::string_view(str) == "ABCDeF");
        };
        "pipe operator"_test = [] {
            expect(('a' | toUpper()) == 'A');
            expect((std::string{"MiXeD"} | toUpper()) == "MIXED");
            char str[] = "hello";
            str | toUpper();
            expect(std::string_view(str) == "HELLO");
        };
        "chained pipe operator"_test = [] {
            expect(('a' | toUpper() | toLower()) == 'a');
            expect((std::string{"aBc"} | toUpper() | toLower()) == "abc");
        };
        "is pipe operator"_test = [] {
            expect(is_pipe_operator_v<ToUpper>);
        };
    };

    suite<"ToLower Test"> ToLowerTest = [] {
        "std::string"_test = [] {
            expect(toLower(std::string{"aBcDeF"}) == "abcdef");
            expect(toLower(std::string{"123!@#"}) == "123!@#");
            expect(toLower(std::string{}) == "");
        };
        "char"_test = [] {
            expect(toLower('A') == 'a');
            expect(toLower('Z') == 'z');
            expect(toLower('a') == 'a');
            expect(toLower('1') == '1');
        };
        "char* null terminated"_test = [] {
            char str[] = "AbCdEf";
            expect(toLower(str) == str);
            expect(std::string_view(str) == "abcdef");
        };
        "char* with length"_test = [] {
            char str[] = "aBcDeF";
            expect(toLower(str, 3) == str);
            expect(std::string_view(str) == "abcDeF");
        };
        "pipe operator"_test = [] {
            expect(('A' | toLower()) == 'a');
            expect((std::string{"MiXeD"} | toLower()) == "mixed");
            char str[] = "HELLO";
            str | toLower();
            expect(std::string_view(str) == "hello");
        };
        "chained pipe operator"_test = [] {
            expect(('A' | toLower() | toUpper()) == 'A');
            expect((std::string{"aBc"} | toLower() | toUpper()) == "ABC");
        };
        "is pipe operator"_test = [] {
            expect(is_pipe_operator_v<ToLower>);
        };
    };

    suite<"overloaded Test"> OverloadedTest = [] {
        "visit variant"_test = [] {
            const std::variant<int, std::string> v{42};
            const auto result = std::visit(overloaded{
                [](const int i) { return static_cast<std::size_t>(i); },
                [](const std::string& s) { return s.size(); },
            }, v);
            expect(result == 42);
        };
        "string alternative"_test = [] {
            const std::variant<int, std::string> v{std::in_place_type<std::string>, "hello"};
            const auto result = std::visit(overloaded{
                [](const int i) { return static_cast<std::size_t>(i); },
                [](const std::string& s) { return s.size(); },
            }, v);
            expect(result == 5);
        };
    };

    suite<"String Repeat Test"> StringRepeatTest = [] {
        "repeat multiple times"_test = [] {
            expect("ab"sv * 3 == "ababab");
            expect("ab"sv * 1 == "ab");
            expect("a"sv * 2 == "aa");
        };
        "zero or negative count"_test = [] {
            expect("ab"sv * 0 == "");
            expect("ab"sv * -3 == "");
        };
        "empty string"_test = [] {
            expect(""sv * 3 == "");
        };
        "constexpr"_test = [] {
            constexpr auto s = "ab"sv * 2;
            expect(s == "abab");
        };
    };
}
