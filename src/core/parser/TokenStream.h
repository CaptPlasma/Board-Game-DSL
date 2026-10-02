#ifndef TOKENSTREAM_H
#define TOKENSTREAM_H

#include "core/tokenizer/tokenizer.h"

class TokenStream {
public:
    explicit TokenStream(const std::vector<Token> &tokens) : tokens(tokens) {}

    const Token& peek() const {
        if(isAtEnd()) return tokens.back();
        return tokens[index];
    }

    const Token& consume() {
        if (isAtEnd()) return tokens.back();
        return tokens[index++];
    }

    bool isAtEnd() const {
        return index >= tokens.size() || tokens[index].type == TokenType::TOKEN_EOF;
    }

private:
    const std::vector<Token> tokens;
    size_t index = 0;
};

#endif