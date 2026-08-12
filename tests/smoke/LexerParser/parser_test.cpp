/**
 * @file scanner_test.cpp
 * @brief
 */

#include "assert_support.hpp"

import std;
import cms.lexer_parser;

auto scanFromScript(const std::string_view sc)
{
    auto scanner = std::make_unique<cms::lexer_parser::Scanner>();
    try {
        scanner->scan({sc.cbegin(), sc.cend()});
    }
    catch (const cms::lexer_parser::ScanFailedException&) {
        std::println("Scan Failed with exception:");
        std::println("{}", scanner->errors());
        std::exit(1);
    }
    if (scanner->hasErrors()) {
        std::println("Scan Failed:");
        std::println("{}", scanner->errors());
        std::exit(1);
    }

    return std::move(std::move(*scanner).tokens());
}

int cnt = 1;

std::string ifParseTest(std::string_view sv)
{
    auto parser = std::make_unique<cms::lexer_parser::IfParser>(scanFromScript(sv));
    try {
        parser->parse();
    }
    catch (const cms::lexer_parser::ParseFailedException&) {
        std::println("Parse Failed with exception: {}", parser->errors());
        std::println("Tokens: {}", parser->tokens());
        std::exit(1);
    }
    if (parser->hasError()) {
        std::println("Parse Failed: {}", parser->errors());
        std::println("Tokens: {}", parser->tokens());
        std::exit(1);
    }
    std::println("{} ->", cnt);
    // std::println("Tokens: {}", parser->tokens());

    auto result = parser->astRoot()->to_string();
    std::println("Parsed result: {}", result);
    ++cnt;
    return result;
}

int main()
{
    using namespace std::string_view_literals;

    assert(ifParseTest(R"**(var1 AND varbb)**"sv) == R"(And( "var1", "varbb" ))");
    assert(ifParseTest(R"**(a AND b AND c AND d)**"sv) == R"(And( And( And( "a", "b" ), "c" ), "d" ))");
    assert(ifParseTest(R"**(NOT a AND EXISTS b OR c EQUAL e AND f)**"sv) ==
           R"(And( Or( And( Not( "a" ), Exists( "b" ) ), Equal( "c", "e" ) ), "f" ))");
    assert(ifParseTest(R"**(NOT ((var1 AND c) OR (varbb STREQUAL "cc")  AND EXISTS "vafsdg"))**"sv) ==
           R"(Not( <Paren>( <Paren>( And( "var1", "c" ) ) ) ))");
}
