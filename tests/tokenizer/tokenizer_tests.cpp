#include "Tester.hpp"
#include "core/tokenizer/tokenizer.h"

#include <initializer_list>
#include <ostream>
#include <string>
#include <string_view>
#include <vector>

const std::string TEST_CATEGORY = "Tokenizer";

// ---------- printing, so Tester can show Expected / Got on failure ----------

const char* tokenTypeName(TokenType t) {
    switch (t) {
        case TokenType::INDENT: return "INDENT";
        case TokenType::DEDENT: return "DEDENT";
        case TokenType::COLON: return "COLON";
        case TokenType::NEWLINE: return "NEWLINE";
        case TokenType::LBRACE: return "LBRACE";
        case TokenType::RBRACE: return "RBRACE";
        case TokenType::LBRACK: return "LBRACK";
        case TokenType::RBRACK: return "RBRACK";
        case TokenType::LPAREN: return "LPAREN";
        case TokenType::RPAREN: return "RPAREN";
        case TokenType::DOT: return "DOT";
        case TokenType::COMMA: return "COMMA";
        case TokenType::TOKEN_IF: return "TOKEN_IF";
        case TokenType::TOKEN_ELSE: return "TOKEN_ELSE";
        case TokenType::TOKEN_WHILE: return "TOKEN_WHILE";
        case TokenType::TOKEN_FOREACH: return "TOKEN_FOREACH";
        case TokenType::TOKEN_IN: return "TOKEN_IN";
        case TokenType::TOKEN_CONTINUE: return "TOKEN_CONTINUE";
        case TokenType::TOKEN_RETURN: return "TOKEN_RETURN";
        case TokenType::TOKEN_BREAK: return "TOKEN_BREAK";
        case TokenType::IDENTIFIER: return "IDENTIFIER";
        case TokenType::TOKEN_NUMBER: return "TOKEN_NUMBER";
        case TokenType::TOKEN_STRING: return "TOKEN_STRING";
        case TokenType::TOKEN_BOOL: return "TOKEN_BOOL";
        case TokenType::OP_PLUS: return "OP_PLUS";
        case TokenType::OP_MINUS: return "OP_MINUS";
        case TokenType::OP_MUL: return "OP_MUL";
        case TokenType::OP_DIV: return "OP_DIV";
        case TokenType::OP_MOD: return "OP_MOD";
        case TokenType::OP_EQUALS: return "OP_EQUALS";
        case TokenType::OP_NOT_EQUALS: return "OP_NOT_EQUALS";
        case TokenType::OP_LESS: return "OP_LESS";
        case TokenType::OP_LESS_EQUALS: return "OP_LESS_EQUALS";
        case TokenType::OP_GREATER: return "OP_GREATER";
        case TokenType::OP_GREATER_EQUALS: return "OP_GREATER_EQUALS";
        case TokenType::OP_AND: return "OP_AND";
        case TokenType::OP_OR: return "OP_OR";
        case TokenType::OP_NOT: return "OP_NOT";
        case TokenType::KW_ASSIGN: return "KW_ASSIGN";
        case TokenType::KW_SET: return "KW_SET";
        case TokenType::KW_TO: return "KW_TO";
        case TokenType::TOKEN_FUNC: return "TOKEN_FUNC";
        case TokenType::TOKEN_EOF: return "TOKEN_EOF";
        case TokenType::TOKEN_ERROR: return "TOKEN_ERROR";
    }
    return "?";
}

// Lets Tester print a list of token types: [TOKEN_FUNC, LPAREN, ...]
// Must be in the global namespace (same as TokenType) so Tester's template can find it.
std::ostream& operator<<(std::ostream& os, const std::vector<TokenType>& types) {
    os << '[';
    for (size_t i = 0; i < types.size(); ++i)
        os << (i ? ", " : "") << tokenTypeName(types[i]);
    return os << ']';
}

namespace {

using Types = std::vector<TokenType>;

// Token types produced for src, in order.
Types types(std::string_view src) {
    Types out;
    for (const Token& t : Tokenizer::instance().tokenize(src))
        out.push_back(t.type);
    return out;
}

// Text of every token that has text, joined: "a | >= | b".
// Layout tokens and EOF have no text and are skipped.
std::string texts(std::string_view src) {
    std::string out;
    for (const Token& t : Tokenizer::instance().tokenize(src)) {
        if (t.text.empty() || t.type == TokenType::NEWLINE) continue;
        if (!out.empty()) out += " | ";
        out += t.text;
    }
    return out;
}

// Builds the expected value for texts(): join({"a", ">=", "b"}) -> "a | >= | b"
std::string join(std::initializer_list<std::string_view> parts) {
    std::string out;
    for (std::string_view p : parts) {
        if (!out.empty()) out += " | ";
        out += p;
    }
    return out;
}

// "line:column" of the n-th token.
std::string loc(std::string_view src, size_t n) {
    std::vector<Token> tokens = Tokenizer::instance().tokenize(src);
    if (n >= tokens.size()) return "out of range";
    return std::to_string(tokens[n].location.line) + ":" + std::to_string(tokens[n].location.column);
}

} // namespace

// Argument order matches Tester: expect_equal(category, actual, expected, name)
void run_tokenizer_tests() {
    Tester& tester = Tester::instance();
    using enum TokenType;

    // ---------- basics ----------
    tester.expect_equal(TEST_CATEGORY, types(""), Types{TOKEN_EOF}, "empty input");
    tester.expect_equal(TEST_CATEGORY, types("   \n\n  \n"), Types{TOKEN_EOF}, "whitespace and blank lines only");
    tester.expect_equal(TEST_CATEGORY, types("// nothing here"), Types{TOKEN_EOF}, "comment only");
    tester.expect_equal(TEST_CATEGORY, types("board.num_tiles = 16"),
        Types{IDENTIFIER, DOT, IDENTIFIER, KW_ASSIGN, TOKEN_NUMBER, TOKEN_EOF},
        "assignment");

    // ---------- punctuation and operators ----------
    tester.expect_equal(TEST_CATEGORY, types("( ) { } [ ] : . ,"),
        Types{LPAREN, RPAREN, LBRACE, RBRACE, LBRACK, RBRACK, COLON, DOT, COMMA, TOKEN_EOF},
        "punctuation");
    tester.expect_equal(TEST_CATEGORY, types("+ - * / %"),
        Types{OP_PLUS, OP_MINUS, OP_MUL, OP_DIV, OP_MOD, TOKEN_EOF},
        "arithmetic");
    tester.expect_equal(TEST_CATEGORY, types("== != < <= > >="),
        Types{OP_EQUALS, OP_NOT_EQUALS, OP_LESS, OP_LESS_EQUALS, OP_GREATER, OP_GREATER_EQUALS, TOKEN_EOF},
        "comparison");
    tester.expect_equal(TEST_CATEGORY, types("&& || ! ="),
        Types{OP_AND, OP_OR, OP_NOT, KW_ASSIGN, TOKEN_EOF},
        "logical symbols");
    tester.expect_equal(TEST_CATEGORY, types("and or not"),
        Types{OP_AND, OP_OR, OP_NOT, TOKEN_EOF},
        "logical words");
    tester.expect_equal(TEST_CATEGORY, types("a & b | c"),
        Types{IDENTIFIER, TOKEN_ERROR, IDENTIFIER, TOKEN_ERROR, IDENTIFIER, TOKEN_EOF},
        "lone & and | are errors");
    tester.expect_equal(TEST_CATEGORY, types("x-2"),
        Types{IDENTIFIER, OP_MINUS, TOKEN_NUMBER, TOKEN_EOF},
        "no spaces around minus");
    tester.expect_equal(TEST_CATEGORY, texts("a>=b==c"), join({"a", ">=", "b", "==", "c"}),
        "longest match");
    tester.expect_equal(TEST_CATEGORY, types("x *= 2"),
        Types{IDENTIFIER, OP_MUL, KW_ASSIGN, TOKEN_NUMBER, TOKEN_EOF},
        "compound assignment is not supported");

    // ---------- keywords ----------
    tester.expect_equal(TEST_CATEGORY, types("if else while foreach in continue return break"),
        Types{TOKEN_IF, TOKEN_ELSE, TOKEN_WHILE, TOKEN_FOREACH, TOKEN_IN, TOKEN_CONTINUE,
              TOKEN_RETURN, TOKEN_BREAK, TOKEN_EOF},
        "control keywords");
    tester.expect_equal(TEST_CATEGORY, types("func():"),
        Types{TOKEN_FUNC, LPAREN, RPAREN, COLON, TOKEN_EOF},
        "func keyword");
    tester.expect_equal(TEST_CATEGORY, types("True False"),
        Types{TOKEN_BOOL, TOKEN_BOOL, TOKEN_EOF},
        "booleans are capitalized");
    tester.expect_equal(TEST_CATEGORY, types("true false"),
        Types{IDENTIFIER, IDENTIFIER, TOKEN_EOF},
        "lowercase booleans are identifiers");
    tester.expect_equal(TEST_CATEGORY, types("iffy function settle"),
        Types{IDENTIFIER, IDENTIFIER, IDENTIFIER, TOKEN_EOF},
        "keyword prefix stays identifier");
    tester.expect_equal(TEST_CATEGORY, types("null"),
        Types{IDENTIFIER, TOKEN_EOF},
        "null is an identifier");

    // ---------- identifiers (blacklist rule) ----------
    tester.expect_equal(TEST_CATEGORY, texts("current_player.location"),
        join({"current_player", ".", "location"}),
        "member access");
    tester.expect_equal(TEST_CATEGORY, types("tiles[16].next_tile"),
        Types{IDENTIFIER, LBRACK, TOKEN_NUMBER, RBRACK, DOT, IDENTIFIER, TOKEN_EOF},
        "indexing");
    tester.expect_equal(TEST_CATEGORY, types("advance(random(6))"),
        Types{IDENTIFIER, LPAREN, IDENTIFIER, LPAREN, TOKEN_NUMBER, RPAREN, RPAREN, TOKEN_EOF},
        "function call");
    tester.expect_equal(TEST_CATEGORY, texts("Wallet$ Player#1 @"),
        join({"Wallet$", "Player#1", "@"}),
        "symbols outside the blacklist stay in identifiers");

    // ---------- numbers ----------
    tester.expect_equal(TEST_CATEGORY, texts("300"), join({"300"}), "integer");
    tester.expect_equal(TEST_CATEGORY, texts("3.14"), join({"3.14"}), "decimal");
    tester.expect_equal(TEST_CATEGORY, types("3.Name"),
        Types{TOKEN_NUMBER, DOT, IDENTIFIER, TOKEN_EOF},
        "number then member");
    tester.expect_equal(TEST_CATEGORY, types("3."),
        Types{TOKEN_NUMBER, DOT, TOKEN_EOF},
        "trailing dot");
    tester.expect_equal(TEST_CATEGORY, types("12abc"),
        Types{TOKEN_ERROR, TOKEN_EOF},
        "identifier starting with digit is an error");
    tester.expect_equal(TEST_CATEGORY, texts("12abc"), join({"12abc"}),
        "bad number keeps all its text");

    // ---------- strings ----------
    tester.expect_equal(TEST_CATEGORY, texts("\"4x4 Snakes and Ladders\""),
        join({"\"4x4 Snakes and Ladders\""}),
        "string keeps quotes and is one token");
    tester.expect_equal(TEST_CATEGORY, texts("\"\""), join({"\"\""}), "empty string");
    tester.expect_equal(TEST_CATEGORY, types("\"a\" + \"b\""),
        Types{TOKEN_STRING, OP_PLUS, TOKEN_STRING, TOKEN_EOF},
        "two strings");
    tester.expect_equal(TEST_CATEGORY, types("\"oops\nx = 1"),
        Types{TOKEN_ERROR, NEWLINE, IDENTIFIER, KW_ASSIGN, TOKEN_NUMBER, TOKEN_EOF},
        "unterminated string, lexing continues");

    // ---------- comments ----------
    tester.expect_equal(TEST_CATEGORY, types("x = 10 / 2 // half"),
        Types{IDENTIFIER, KW_ASSIGN, TOKEN_NUMBER, OP_DIV, TOKEN_NUMBER, TOKEN_EOF},
        "trailing comment");
    tester.expect_equal(TEST_CATEGORY,
        types("func():\n"
              "  a\n"
              "// column 0 comment inside the block\n"
              "        // over-indented comment\n"
              "  b\n"),
        Types{TOKEN_FUNC, LPAREN, RPAREN, COLON, NEWLINE,
              INDENT, IDENTIFIER, NEWLINE,
              IDENTIFIER, NEWLINE, TOKEN_EOF},
        "comment lines do not affect indentation");

    // ---------- newlines and indentation (no closing DEDENTs at end of file) ----------
    tester.expect_equal(TEST_CATEGORY, types("if x:\n    y = 1\n"),
        Types{TOKEN_IF, IDENTIFIER, COLON, NEWLINE,
              INDENT, IDENTIFIER, KW_ASSIGN, TOKEN_NUMBER, NEWLINE, TOKEN_EOF},
        "one block");
    tester.expect_equal(TEST_CATEGORY, types("if a:\n    if b:\n        c\nd\n"),
        Types{TOKEN_IF, IDENTIFIER, COLON, NEWLINE,
              INDENT, TOKEN_IF, IDENTIFIER, COLON, NEWLINE,
              INDENT, IDENTIFIER, NEWLINE,
              DEDENT, DEDENT, IDENTIFIER, NEWLINE, TOKEN_EOF},
        "nested blocks, dedent two levels at once");
    tester.expect_equal(TEST_CATEGORY, types("if a:\n    b\n\n    \n    c\n"),
        Types{TOKEN_IF, IDENTIFIER, COLON, NEWLINE,
              INDENT, IDENTIFIER, NEWLINE, IDENTIFIER, NEWLINE, TOKEN_EOF},
        "blank lines inside a block are ignored");
    tester.expect_equal(TEST_CATEGORY, types("if a:\n    b"),
        Types{TOKEN_IF, IDENTIFIER, COLON, NEWLINE, INDENT, IDENTIFIER, TOKEN_EOF},
        "file ends without newline");
    tester.expect_equal(TEST_CATEGORY, types("func():\n\ta"),
        Types{TOKEN_FUNC, LPAREN, RPAREN, COLON, NEWLINE, INDENT, IDENTIFIER, TOKEN_EOF},
        "tab indentation");
    tester.expect_equal(TEST_CATEGORY, types("if a:\n    b\n  c\n"),
        Types{TOKEN_IF, IDENTIFIER, COLON, NEWLINE,
              INDENT, IDENTIFIER, NEWLINE,
              DEDENT, TOKEN_ERROR, IDENTIFIER, NEWLINE, TOKEN_EOF},
        "inconsistent dedent");
    tester.expect_equal(TEST_CATEGORY, types("if a:\r\n    b\r\n"),
        Types{TOKEN_IF, IDENTIFIER, COLON, NEWLINE, INDENT, IDENTIFIER, NEWLINE, TOKEN_EOF},
        "Windows line endings");

    // ---------- locations ----------
    // tokens: x(0) =(1) 10(2) NEWLINE(3) INDENT(4) y(5) EOF(6)
    const std::string_view locSrc = "x = 10\n  y";
    tester.expect_equal(TEST_CATEGORY, loc(locSrc, 0), std::string("1:1"), "location: first token");
    tester.expect_equal(TEST_CATEGORY, loc(locSrc, 2), std::string("1:5"), "location: number");
    tester.expect_equal(TEST_CATEGORY, loc(locSrc, 4), std::string("2:3"), "location: INDENT at first code character");
    tester.expect_equal(TEST_CATEGORY, loc(locSrc, 5), std::string("2:3"), "location: indented identifier");
    tester.expect_equal(TEST_CATEGORY, loc(locSrc, 6), std::string("2:4"), "location: EOF right after last character");

    // ---------- full example program with comments ----------
    tester.expect_equal(TEST_CATEGORY,
        types("settings.title = \"4x4 Snakes and Ladders\"\n"
              "board.num_tiles = 16\n"
              "\n"
              "// test comment1\n"
              "tiles[2].on_land = func():       // test comment2\n"
              "  current_player.location = tiles[7]\n"
              "tiles[16].next_tile = 1\n"
              "\n"
              "gameloop = func():\n"
              "  advance(random(6))\n"
              "  if current_player.location == tiles[16]:\n"
              "    win()\n"),
        Types{
            // settings.title = "4x4 Snakes and Ladders"
            IDENTIFIER, DOT, IDENTIFIER, KW_ASSIGN, TOKEN_STRING, NEWLINE,
            // board.num_tiles = 16
            IDENTIFIER, DOT, IDENTIFIER, KW_ASSIGN, TOKEN_NUMBER, NEWLINE,
            // tiles[2].on_land = func():
            IDENTIFIER, LBRACK, TOKEN_NUMBER, RBRACK, DOT, IDENTIFIER, KW_ASSIGN, TOKEN_FUNC, LPAREN, RPAREN, COLON, NEWLINE,
            //   current_player.location = tiles[7]
            INDENT, IDENTIFIER, DOT, IDENTIFIER, KW_ASSIGN, IDENTIFIER, LBRACK, TOKEN_NUMBER, RBRACK, NEWLINE,
            // tiles[16].next_tile = 1
            DEDENT, IDENTIFIER, LBRACK, TOKEN_NUMBER, RBRACK, DOT, IDENTIFIER, KW_ASSIGN, TOKEN_NUMBER, NEWLINE,
            // gameloop = func():
            IDENTIFIER, KW_ASSIGN, TOKEN_FUNC, LPAREN, RPAREN, COLON, NEWLINE,
            //   advance(random(6))
            INDENT, IDENTIFIER, LPAREN, IDENTIFIER, LPAREN, TOKEN_NUMBER, RPAREN, RPAREN, NEWLINE,
            //   if current_player.location == tiles[16]:
            TOKEN_IF, IDENTIFIER, DOT, IDENTIFIER, OP_EQUALS, IDENTIFIER, LBRACK, TOKEN_NUMBER, RBRACK, COLON, NEWLINE,
            //     win()
            INDENT, IDENTIFIER, LPAREN, RPAREN, NEWLINE,
            TOKEN_EOF},
        "snakes and ladders");
}