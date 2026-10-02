#include "core/tokenizer/tokenizer.h"

#include <unordered_map>
#include <cctype>

#include <iostream>

// helpers
char peek(Tokenizer::Buffer& buffer);
char newbiePeek(Tokenizer::Buffer& buffer);
char advance(Tokenizer::Buffer& buffer);
void addToken(Tokenizer::Buffer& buffer, TokenType t);
bool isDelimiter(char c);

std::vector<Token> Tokenizer::tokenize(const std::string_view& rawtext) {
    
    Buffer buffer = Buffer(rawtext);

    // dict
    static const std::unordered_map<std::string_view, TokenType> keywords = {
        {"if", TokenType::TOKEN_IF},       
        {"else", TokenType::TOKEN_ELSE},
        {"while", TokenType::TOKEN_WHILE}, 
        {"foreach", TokenType::TOKEN_FOREACH},
        {"return", TokenType::TOKEN_RETURN}, 
        {"break", TokenType::TOKEN_BREAK},
        {"set", TokenType::KW_SET},        
        {"to", TokenType::KW_TO},
        {"True", TokenType::TOKEN_BOOL},   
        {"False", TokenType::TOKEN_BOOL},
        {"and", TokenType::OP_AND},        
        {"or", TokenType::OP_OR},
        {"not", TokenType::OP_NOT},
        {"in", TokenType::TOKEN_IN},
        {"continue", TokenType::TOKEN_CONTINUE},
        {"func", TokenType::TOKEN_FUNC}
    };

    while (buffer.pos < rawtext.size()) {

        buffer.start = buffer.pos;
        buffer.loc = {buffer.line, buffer.col};
        char currchar = advance(buffer);

        switch (currchar) {
            case '(': addToken(buffer, TokenType::LPAREN); break;
            case ')': addToken(buffer, TokenType::RPAREN); break;
            case '{': addToken(buffer, TokenType::LBRACE); break;
            case '}': addToken(buffer, TokenType::RBRACE); break;
            case '[': addToken(buffer, TokenType::LBRACK); break;
            case ']': addToken(buffer, TokenType::RBRACK); break;
            case ':': addToken(buffer, TokenType::COLON); break;
            case '.': addToken(buffer, TokenType::DOT); break;
            case ',': addToken(buffer, TokenType::COMMA); break;
            case '+': addToken(buffer, TokenType::OP_PLUS); break;
            case '-': addToken(buffer, TokenType::OP_MINUS); break;
            case '*': addToken(buffer, TokenType::OP_MUL); break;
            case '%': addToken(buffer, TokenType::OP_MOD); break;

            case '/':
                if (peek(buffer) == '/') {
                    // comment: skip to end of line
                    while (peek(buffer) != '\n' && peek(buffer) != '\0') advance(buffer);
                } else {
                    addToken(buffer, TokenType::OP_DIV);
                }
                break;

            case ' ': case '\t': case '\r':
                break;
            
            case '=':
                if (peek(buffer) == '=') { advance(buffer); addToken(buffer, TokenType::OP_EQUALS); }
                else addToken(buffer, TokenType::KW_ASSIGN);
                break;

            case '!':
                if (peek(buffer) == '=') { advance(buffer); addToken(buffer, TokenType::OP_NOT_EQUALS); }
                else addToken(buffer, TokenType::OP_NOT);
                break;

            case '<':
                if (peek(buffer) == '=') { advance(buffer); addToken(buffer, TokenType::OP_LESS_EQUALS); }
                else addToken(buffer, TokenType::OP_LESS);
                break;

            case '>':
                if (peek(buffer) == '=') { advance(buffer); addToken(buffer, TokenType::OP_GREATER_EQUALS); }
                else addToken(buffer, TokenType::OP_GREATER);
                break;

            case '&':
                if (peek(buffer) == '&') { advance(buffer); addToken(buffer, TokenType::OP_AND); }
                else addToken(buffer, TokenType::TOKEN_ERROR);
                break;

            case '|':
                if (peek(buffer) == '|') { advance(buffer); addToken(buffer, TokenType::OP_OR); }
                else addToken(buffer, TokenType::TOKEN_ERROR);
                break;


            case '"':
                while (peek(buffer) != '"' && peek(buffer) != '\n' && peek(buffer) != '\0') advance(buffer);
                if (peek(buffer) == '"') { advance(buffer); addToken(buffer, TokenType::TOKEN_STRING); } 
                else addToken(buffer, TokenType::TOKEN_ERROR);   // unterminated string
                break;
            


            case '\n': {
                // NEWLINE only if the line had a token (skips blank lines)
                if (!buffer.tokens.empty() && buffer.tokens.back().type != TokenType::NEWLINE
                    && buffer.tokens.back().type != TokenType::INDENT && buffer.tokens.back().type != TokenType::DEDENT)
                    addToken(buffer, TokenType::NEWLINE);

                // measure the next line's indentation
                int width = 0;
                while (peek(buffer) == ' ' || peek(buffer) == '\t') { width += (peek(buffer) == '\t') ? 4 : 1; advance(buffer); }

                if (peek(buffer) == '\n' || peek(buffer) == '\r' || peek(buffer) == '\0') break;    // blank line: ignore
                if (peek(buffer) == '/' && newbiePeek(buffer) == '/') break;                          // comment-only line: ignore

                Location here{buffer.line, buffer.col};

                if (width > buffer.indentStack.back()) {
                    buffer.indentStack.push_back(width);
                    buffer.tokens.push_back(Token{TokenType::INDENT, {}, here});
                } else {
                    while (width < buffer.indentStack.back()) {
                        buffer.indentStack.pop_back();
                        buffer.tokens.push_back(Token{TokenType::DEDENT, {}, here});
                    }
                    if (width != buffer.indentStack.back())
                        buffer.tokens.push_back(Token{TokenType::TOKEN_ERROR, {}, here});   // inconsistent indent
                }
                break;

            }
            
            default:
                if (std::isdigit(static_cast<unsigned char>(currchar))) {

                    // integers
                    while (std::isdigit(static_cast<unsigned char>(peek(buffer)))) advance(buffer);

                    // decimal
                    if (peek(buffer) == '.' && buffer.pos + 1 < rawtext.size() && std::isdigit(static_cast<unsigned char>(rawtext[buffer.pos + 1]))) {
                        advance(buffer);
                        while (std::isdigit(static_cast<unsigned char>(peek(buffer)))) advance(buffer);
                    }

                    // a number must end at a delimiter: "12abc" is an error
                    if (!isDelimiter(peek(buffer))) {
                        while (!isDelimiter(peek(buffer))) advance(buffer);
                        addToken(buffer, TokenType::TOKEN_ERROR);
                    } else {
                        addToken(buffer, TokenType::TOKEN_NUMBER);
                    }
                
                } else if (!isDelimiter(currchar)) {
                    // permitted identifier
                    while (!isDelimiter(peek(buffer))) advance(buffer);
                    std::string_view word(rawtext.data() + buffer.start, buffer.pos - buffer.start);
                    auto it = keywords.find(word);
                    addToken(buffer, it != keywords.end() ? it->second : TokenType::IDENTIFIER);
                } else {
                    addToken(buffer, TokenType::TOKEN_ERROR);
            
                } break;
        }
    }
    
    // if (!buffer.tokens.empty() && buffer.tokens.back().type != TokenType::NEWLINE
    //     && buffer.tokens.back().type != TokenType::INDENT && buffer.tokens.back().type != TokenType::DEDENT)
    //     buffer.tokens.push_back(Token{TokenType::NEWLINE, {}, Location{buffer.line, buffer.col}});
    // while (buffer.indentStack.size() > 1) {
    //     buffer.indentStack.pop_back();
    //     buffer.tokens.push_back(Token{TokenType::DEDENT, {}, Location{buffer.line, buffer.col}});
    // }

    // List ends with TOKEN_EOF.
    buffer.tokens.push_back(Token{TokenType::TOKEN_EOF, {}, Location{buffer.line, buffer.col}});

    // for(Token t : buffer.tokens)std::cout<<static_cast<int>(t.type)<<std::endl;
    return buffer.tokens;
}

// HELPERS

// returns what char is read
char peek(Tokenizer::Buffer& buffer) { return buffer.pos < buffer.rawtext.size() ? buffer.rawtext[buffer.pos] : '\0'; };

// returns what char is read
// advances pointer
// warning: never use without checking pos < rawtext.size()
char advance(Tokenizer::Buffer& buffer) {
    char c = buffer.rawtext[buffer.pos++];
    if (c == '\n') { buffer.line++; buffer.col = 1; } else { buffer.col++; }
    return c;
};

// returns what char is read next
char newbiePeek(Tokenizer::Buffer& buffer) {
    return buffer.pos + 1 < buffer.rawtext.size() ? buffer.rawtext[buffer.pos + 1] : '\0';
}

// add token to the output
void addToken(Tokenizer::Buffer& buffer, TokenType t) {
    buffer.tokens.push_back(Token{t, std::string_view(buffer.rawtext).substr(buffer.start, buffer.pos - buffer.start), buffer.loc});
}

// blacklist
bool isDelimiter(char c) {
    switch (c) {
        // whitespace
        case ' ': case '\t': case '\r': case '\n': case '\0':
        
        case '"': case '\'':
        
        case '(': case ')': case '{': case '}': case '[': case ']':
        case ':': case '.': case ',':
        
        case '+': case '-': case '*': case '/': case '%':
        case '=': case '!': case '<': case '>': case '&': case '|':
            return true;
        default:
            return false;
    }
}
