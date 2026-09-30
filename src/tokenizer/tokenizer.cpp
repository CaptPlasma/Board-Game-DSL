#include "tokenizer.h"

#include <unordered_map>
#include <cctype>

std::vector<Token> tokenize(const std::string& rawtext) {

    size_t pos = 0;         // 0 based
    int line = 1, col = 1;  // 1 based
 
    std::vector<Token> tokens;

    std::vector<int> indentStack{0};
    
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
        {"true", TokenType::TOKEN_BOOL},   
        {"false", TokenType::TOKEN_BOOL},
        {"and", TokenType::OP_AND},        
        {"or", TokenType::OP_OR},
        {"not", TokenType::OP_NOT},
        {"in", TokenType::TOKEN_IN},
        {"continue", TokenType::TOKEN_CONTINUE}
    };

    // HELPERS

    // returns what char is read
    auto peek = [&]() { return pos < rawtext.size() ? rawtext[pos] : '\0'; };

    // returns what char is read
    // advances pointer
    // warning: never use without checking pos < rawtext.size()
    auto advance = [&]() {
        char c = rawtext[pos++];
        if (c == '\n') { line++; col = 1; } else { col++; }
        return c;
    };

    // add token to the output
    auto add = [&](TokenType t, size_t start, Location loc) {
        tokens.push_back(Token{t, std::string_view(rawtext).substr(start, pos - start), loc});
    };

    // blacklist
    auto isDelimiter = [](char c) {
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
    };

    while (pos < rawtext.size()) {

        size_t start = pos;
        Location loc{line, col};
        char currchar = advance();

        switch (currchar) {
            case '(': add(TokenType::LPAREN, start, loc); break;
            case ')': add(TokenType::RPAREN, start, loc); break;
            case '{': add(TokenType::LBRACE, start, loc); break;
            case '}': add(TokenType::RBRACE, start, loc); break;
            case '[': add(TokenType::LBRACK, start, loc); break;
            case ']': add(TokenType::RBRACK, start, loc); break;
            case ':': add(TokenType::COLON,  start, loc); break;
            case '.': add(TokenType::DOT,    start, loc); break;
            case ',': add(TokenType::COMMA,  start, loc); break;
            case '+': add(TokenType::OP_PLUS, start, loc); break;
            case '-': add(TokenType::OP_MINUS, start, loc); break;
            case '*': add(TokenType::OP_MUL, start, loc); break;
            case '/': add(TokenType::OP_DIV, start, loc); break;
            case '%': add(TokenType::OP_MOD, start, loc); break;

            case ' ': case '\t': case '\r':
                break;
            
            case '=':
                if (peek() == '=') { advance(); add(TokenType::OP_EQUALS, start, loc); }
                else add(TokenType::KW_ASSIGN, start, loc);
                break;

            case '!':
                if (peek() == '=') { advance(); add(TokenType::OP_NOT_EQUALS, start, loc); }
                else add(TokenType::OP_NOT, start, loc);
                break;

            case '<':
                if (peek() == '=') { advance(); add(TokenType::OP_LESS_EQUALS, start, loc); }
                else add(TokenType::OP_LESS, start, loc);
                break;

            case '>':
                if (peek() == '=') { advance(); add(TokenType::OP_GREATER_EQUALS, start, loc); }
                else add(TokenType::OP_GREATER, start, loc);
                break;

            case '&':
                if (peek() == '&') { advance(); add(TokenType::OP_AND, start, loc); }
                else add(TokenType::TOKEN_ERROR, start, loc);
                break;

            case '|':
                if (peek() == '|') { advance(); add(TokenType::OP_OR, start, loc); }
                else add(TokenType::TOKEN_ERROR, start, loc);
                break;


            case '"':
                while (peek() != '"' && peek() != '\n' && peek() != '\0') advance();
                if (peek() == '"') { advance(); add(TokenType::TOKEN_STRING, start, loc); } 
                else add(TokenType::TOKEN_ERROR, start, loc);   // unterminated string
                break;
            


            case '\n': {
                // NEWLINE only if the line had a token (skips blank lines)
                if (!tokens.empty() && tokens.back().type != TokenType::NEWLINE
                    && tokens.back().type != TokenType::INDENT && tokens.back().type != TokenType::DEDENT)
                    add(TokenType::NEWLINE, start, loc);

                // measure the next line's indentation
                int width = 0;
                while (peek() == ' ' || peek() == '\t') { width += (peek() == '\t') ? 4 : 1; advance(); }
                if (peek() == '\n' || peek() == '\r' || peek() == '\0') break;   // blank line: ignore

                Location here{line, col};

                if (width > indentStack.back()) {
                    indentStack.push_back(width);
                    tokens.push_back(Token{TokenType::INDENT, {}, here});
                } else {
                    while (width < indentStack.back()) {
                        indentStack.pop_back();
                        tokens.push_back(Token{TokenType::DEDENT, {}, here});
                    }
                    if (width != indentStack.back())
                        tokens.push_back(Token{TokenType::TOKEN_ERROR, {}, here});   // inconsistent indent
                }
                break;

            }
            
            default:
                if (std::isdigit(static_cast<unsigned char>(currchar))) {

                    // integers
                    while (std::isdigit(static_cast<unsigned char>(peek()))) advance();

                    // decimal
                    if (peek() == '.' && pos + 1 < rawtext.size() && std::isdigit(static_cast<unsigned char>(rawtext[pos + 1]))) {
                        advance();
                        while (std::isdigit(static_cast<unsigned char>(peek()))) advance();
                    }

                    // a number must end at a delimiter: "12abc" is an error
                    if (!isDelimiter(peek())) {
                        while (!isDelimiter(peek())) advance();
                        add(TokenType::TOKEN_ERROR, start, loc);
                    } else {
                        add(TokenType::TOKEN_NUMBER, start, loc);
                    }
                
                } else if (!isDelimiter(currchar)) {
                    // permitted identifier
                    while (!isDelimiter(peek())) advance();
                    std::string_view word(rawtext.data() + start, pos - start);
                    auto it = keywords.find(word);
                    add(it != keywords.end() ? it->second : TokenType::IDENTIFIER, start, loc);
                } else {
                    add(TokenType::TOKEN_ERROR, start, loc);
            
                } break;
        }
    }
    
    if (!tokens.empty() && tokens.back().type != TokenType::NEWLINE
        && tokens.back().type != TokenType::INDENT && tokens.back().type != TokenType::DEDENT)
        tokens.push_back(Token{TokenType::NEWLINE, {}, Location{line, col}});
    while (indentStack.size() > 1) {
        indentStack.pop_back();
        tokens.push_back(Token{TokenType::DEDENT, {}, Location{line, col}});
    }

    // List ends with TOKEN_EOF.
    tokens.push_back(Token{TokenType::TOKEN_EOF, {}, Location{line, col}});
 
    return tokens;
}