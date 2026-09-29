#ifndef PARSER_H
#define PARSER_H

#include "tokenizer/tokenizer.h"
#include "ast/ASTNode.h"

class Parser {
public:
    Parser() = default;

    std::unique_ptr<ASTNode> parse(const std::vector<Token>& tokens);
};

#endif