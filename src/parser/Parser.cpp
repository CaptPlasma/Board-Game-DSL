#include "parser/parser.h"
#include "ast/ASTNode.h"
#include "TokenStream.h"

std::unique_ptr<ASTNode> parseStatement(TokenStream& stream);
std::unique_ptr<ExprASTNode> parseExprStatement(TokenStream& stream);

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
    if (stream.isAtEnd()) return nullptr;

    switch (stream.peek().type) {
        case TokenType::TOKEN_IF:
            // TODO
            break;
        case TokenType::TOKEN_ELSE:
            // TODO
            break;
        case TokenType::TOKEN_WHILE:
            // TODO
            break;
        case TokenType::TOKEN_FOREACH:
            // TODO
            break;
        case TokenType::TOKEN_RETURN:
            // TODO
            break;
        case TokenType::TOKEN_BREAK:
            // TODO
            break;
        default:
            // expression case
            return parseExprStatement(stream);
    }

    return nullptr; // stub
}

std::unique_ptr<ExprASTNode> parseExprStatement(TokenStream& stream) {
    if (stream.isAtEnd()) return nullptr;

    // TODO: case for each expr-related token
    // switch (stream.peek().type) {
        
    // }

    return nullptr; //stub
}
