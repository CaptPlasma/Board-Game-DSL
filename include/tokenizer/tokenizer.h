#include <string>
#include <string_view>
#include <vector>

enum class TokenType {
    // TODO
    INDENT, DEDENT,
    COLON,
    NEWLINE,
    SETTER,
    LBRACE, RBRACE, 
    LPARAM, RPARAM, DOT,

    KW_SETTINGS, KW_TILE_OVERRIDES, KW_BOARD, KW_GAMELOOP, 
    KW_TITLE, KW_MIN_PLAYERS, KW_MAX_PLAYERS,
    KW_NUM_TILES, KW_TILES, 
    KW_DEFAULT_PLAYER, KW_DEFAULT_TILE,
    KW_TO, KW_ON_LAND, KW_OPTIONS, KW_CURRENT_PLAYER, KW_ADVANCE,
    KW_ENDTURN, KW_WIN,

    KW_RANDOM,

    TOKEN_IF, TOKEN_ELSE,
    TOKEN_WHILE, TOKEN_FOREACH, 
    TOKEN_RETURN, TOKEN_BREAK,

    IDENTIFIER,

    TOKEN_NUMBER,
    TOKEN_STRING,
    TOKEN_BOOL,

    OP_PLUS, OP_MINUS, OP_MUL, OP_DIV, OP_MOD,
    OP_EQUALS, OP_NOT_EQUALS, OP_LESS, OP_LESS_EQUALS, OP_GREATER, OP_GREATER_EQUALS,
    OP_AND, OP_OR, OP_NOT,
    OP_PLUS_ASSIGN, OP_MINUS_ASSIGN,
    
    TOKEN_EOF, TOKEN_ERROR
};

struct Location {
    int line;
    int column;
};

struct Token {
    TokenType        type;
    std::string_view text;
    Location         location;
};

std::vector<Token> tokenize(const std::string& rawtext);
