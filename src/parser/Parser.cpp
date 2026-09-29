#include "parser/parser.h"
#include "ast/ASTNode.h"
#include "TokenStream.h"

std::unique_ptr<ASTNode> parseStatement(TokenStream& stream);

std::unique_ptr<ASTNode> Parser::parse(const std::vector<Token>& tokens) {
    if (tokens.empty()) return nullptr;

    TokenStream ts(tokens);

    std::vector<std::unique_ptr<ASTNode>> topLevelStatements;

    while(!ts.isAtEnd()) {
        std::unique_ptr<ASTNode> stmt = parseStatement(ts);
        if (stmt) {
            topLevelStatements.push_back(std::move(stmt));
        }
    }

    std::unique_ptr<ProgramASTNode> root = std::make_unique<ProgramASTNode>(topLevelStatements);

    return root;
}

std::unique_ptr<ASTNode> parseStatement(TokenStream& stream) {
    // TODO
}
