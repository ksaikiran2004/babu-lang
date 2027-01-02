#include <cstdlib>
#include <iostream>
#include <string>

#define main babu_interpreter_main
#include "../src/main.cpp"
#undef main

namespace {

void expect(bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(1);
    }
}

void expectToken(Lex& lexer, TT type, const std::string& text,
                 std::size_t line, std::size_t column,
                 const std::string& message) {
    const Tok token = lexer.next();
    if (token.t != type || token.text != text ||
        token.line != line || token.column != column) {
        std::cerr << "FAIL: " << message
                  << " actual=(" << static_cast<int>(token.t)
                  << ",\"" << token.text << "\"," << token.line
                  << "," << token.column << ")"
                  << " expected=(" << static_cast<int>(type)
                  << ",\"" << text << "\"," << line << "," << column
                  << ")\n";
        std::exit(1);
    }
}

void expectBlockCommentError(const std::string& source) {
    Lex lexer(source);
    try {
        lexer.next();
    } catch (const Err& error) {
        expect(error.code == "BL1007",
               "unterminated block comment diagnostic");
        return;
    }
    std::exit(1);
}

} // namespace

int main() {
    {
        std::string source = "// before code\nankhe x = 7;";
        Lex lexer(source);
        expectToken(lexer, TT::Id, "ankhe", 2, 1,
                    "comment before code");
        expectToken(lexer, TT::Id, "x", 2, 7,
                    "comment before code identifier");
    }
    {
        std::string source = "ankhe x = 7; // after code\nchupi(x);";
        Lex lexer(source);
        expectToken(lexer, TT::Id, "ankhe", 1, 1,
                    "comment after code first token");
        expectToken(lexer, TT::Id, "x", 1, 7,
                    "comment after code identifier");
        expectToken(lexer, TT::Equal, "=", 1, 9,
                    "comment after code equal");
        expectToken(lexer, TT::Num, "7", 1, 11,
                    "comment after code number");
        expectToken(lexer, TT::Semi, ";", 1, 12,
                    "comment after code semicolon");
        expectToken(lexer, TT::Id, "chupi", 2, 1,
                    "comment after code next line");
    }
    {
        std::string source = "// empty comment line\n\nankhe x = 7;";
        Lex lexer(source);
        expectToken(lexer, TT::Id, "ankhe", 3, 1,
                    "comment on otherwise empty line");
    }
    {
        std::string source =
            "// Interior pillars and broken walls.\nankhe x = 7;";
        Lex lexer(source);
        expectToken(lexer, TT::Id, "ankhe", 2, 1,
                    "comment text containing and");
    }
    {
        std::string source = "// comment at EOF";
        Lex lexer(source);
        expectToken(lexer, TT::End, "", 1, 18,
                    "comment at EOF end");
    }
    {
        std::string source = "/* before code */\nankhe x = 7;";
        Lex lexer(source);
        expectToken(lexer, TT::Id, "ankhe", 2, 1,
                    "block comment before code");
    }
    {
        std::string source =
            "ankhe x = 7; /* after code */\nchupi(x);";
        Lex lexer(source);
        expectToken(lexer, TT::Id, "ankhe", 1, 1,
                    "block comment after code first token");
        expectToken(lexer, TT::Id, "x", 1, 7,
                    "block comment after code identifier");
        expectToken(lexer, TT::Equal, "=", 1, 9,
                    "block comment after code equal");
        expectToken(lexer, TT::Num, "7", 1, 11,
                    "block comment after code number");
        expectToken(lexer, TT::Semi, ";", 1, 12,
                    "block comment after code semicolon");
        expectToken(lexer, TT::Id, "chupi", 2, 1,
                    "block comment after code next line");
    }
    {
        std::string source =
            "/* comment across\nlines */\nankhe x = 7;";
        Lex lexer(source);
        expectToken(lexer, TT::Id, "ankhe", 3, 1,
                    "multiline block comment");
    }
    {
        std::string source = "/* unterminated";
        expectBlockCommentError(source);
    }
    std::cout << "All lexer comment tests passed.\n";
    return 0;
}
