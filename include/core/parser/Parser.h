#ifndef PARSER_H
#define PARSER_H

#include "core/tokenizer/tokenizer.h"
#include "core/ast/ASTNode.h"

class Parser {
public:
    Parser() = default;

    std::unique_ptr<ProgramASTNode> parse(const std::vector<Token>& tokens);
};

#endif