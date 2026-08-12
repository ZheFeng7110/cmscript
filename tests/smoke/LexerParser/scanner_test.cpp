/**
 * @file scanner_test.cpp
 * @brief
 */

#include "assert_support.hpp"

import std;
import cms.lexer_parser.scanner;
import cms.lexer_parser.token;

using namespace std::string_view_literals;

// To avoid pass '\0' into scanner, use string_view here
constexpr auto script = R"*****(cmake_minimum_required(VERSION 3.28...4.0.0)

set(var1 hello 123)
set(var2 "world")
set (v3 ${var2})
message(STATUS "${var1} ${var2}!")
)*****"sv;

int main()
{
    auto scanner = std::make_unique<cms::lexer_parser::Scanner>();

    scanner->scan({script.cbegin(), script.cend()});

    std::string result;
    for (const auto& e : scanner->tokens()) {
        result += std::format("{}\n", e);
    }
    if (scanner->hasErrors()) {
        std::println("Errors:");
        std::println("{}", scanner->errors());
        return 1;
    }

    std::puts(result.c_str());
    constexpr auto expected_result = R"**(Token[Type = CmakeMinimumRequired, Value = null, Line:Col = 1:1]
Token[Type = LeftParen, Value = null, Line:Col = 1:23]
Token[Type = Identifier, Value = "VERSION", Line:Col = 1:24]
Token[Type = Identifier, Value = "3.28...4.0.0", Line:Col = 1:32]
Token[Type = RightParen, Value = null, Line:Col = 1:44]
Token[Type = EndLine, Value = null, Line:Col = 1:45]
Token[Type = EndLine, Value = null, Line:Col = 2:2]
Token[Type = Set, Value = null, Line:Col = 3:2]
Token[Type = LeftParen, Value = null, Line:Col = 3:5]
Token[Type = Identifier, Value = "var1", Line:Col = 3:6]
Token[Type = Identifier, Value = "hello", Line:Col = 3:11]
Token[Type = Number, Value = 123, Line:Col = 3:17]
Token[Type = RightParen, Value = null, Line:Col = 3:20]
Token[Type = EndLine, Value = null, Line:Col = 3:21]
Token[Type = Set, Value = null, Line:Col = 4:2]
Token[Type = LeftParen, Value = null, Line:Col = 4:5]
Token[Type = Identifier, Value = "var2", Line:Col = 4:6]
Token[Type = StringLiteral, Value = "world", Line:Col = 4:11]
Token[Type = RightParen, Value = null, Line:Col = 4:18]
Token[Type = EndLine, Value = null, Line:Col = 4:19]
Token[Type = Set, Value = null, Line:Col = 5:2]
Token[Type = LeftParen, Value = null, Line:Col = 5:6]
Token[Type = Identifier, Value = "v3", Line:Col = 5:7]
Token[Type = Dollar, Value = null, Line:Col = 5:10]
Token[Type = LeftBrace, Value = null, Line:Col = 5:11]
Token[Type = Identifier, Value = "var2}", Line:Col = 5:12]
Token[Type = RightParen, Value = null, Line:Col = 5:17]
Token[Type = EndLine, Value = null, Line:Col = 5:18]
Token[Type = Message, Value = null, Line:Col = 6:2]
Token[Type = LeftParen, Value = null, Line:Col = 6:9]
Token[Type = Identifier, Value = "STATUS", Line:Col = 6:10]
Token[Type = StringLiteral, Value = "${var1} ${var2}!", Line:Col = 6:17]
Token[Type = RightParen, Value = null, Line:Col = 6:35]
Token[Type = EndLine, Value = null, Line:Col = 6:36]
Token[Type = Eof, Value = null, Line:Col = 7:2]
)**";
    assert(result == expected_result);
}
