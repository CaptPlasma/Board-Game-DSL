#ifndef TOKENIZER_H
#define TOKENIZER_H

#include <string>
#include <string_view>
#include <vector>

enum class TokenType {
    INDENT, DEDENT,

    COLON,
    NEWLINE,

    LBRACE, RBRACE,
    LBRACK, RBRACK,
    LPAREN, RPAREN,
    DOT, COMMA,

    // control flow
    TOKEN_IF, TOKEN_ELSE,
    TOKEN_WHILE, TOKEN_FOREACH, 
    TOKEN_IN, TOKEN_CONTINUE,
    TOKEN_RETURN, TOKEN_BREAK, 

    IDENTIFIER,

    TOKEN_FUNC,

    // literals
    TOKEN_NUMBER,
    TOKEN_STRING,
    TOKEN_BOOL,
    TOKEN_NONE,

    // operations
    OP_PLUS, OP_MINUS, 
    OP_MUL, OP_DIV, OP_MOD,
    OP_EQUALS, OP_NOT_EQUALS, 
    OP_LESS, OP_LESS_EQUALS, 
    OP_GREATER, OP_GREATER_EQUALS,
    OP_AND, OP_OR, OP_NOT,
    KW_ASSIGN,

    // sugar
    KW_SET, KW_TO,
    
    TOKEN_EOF, TOKEN_ERROR,

    OPTIONS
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

class Tokenizer {
public: 
    static Tokenizer& instance() {
        static Tokenizer tokenizer;
        return tokenizer;
    }

    std::vector<Token> tokenize(const std::string_view& rawtext);
    
    struct Buffer {
        const std::string_view &rawtext;

        size_t pos = 0;         // 0 based
        int line = 1, col = 1;  // 1 based
 
        std::vector<Token> tokens;

        std::vector<int> indentStack{0};

        size_t start = 0;
        Location loc{1,1};
    };

private:
    
};


#endif