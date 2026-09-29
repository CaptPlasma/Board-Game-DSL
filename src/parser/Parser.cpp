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

    return nullptr;
}

std::unique_ptr<ExprASTNode> parseExprStatement(TokenStream& stream) {
    if (stream.isAtEnd()) return nullptr;

    // TODO: case for each expr-related token
    switch (stream.peek().type) {
        // identifiers
        case TokenType::KW_SETTINGS:
        case TokenType::KW_BOARD:
        case TokenType::KW_GAMELOOP:
        case TokenType::KW_OPTIONS:
        case TokenType::KW_TITLE:
        case TokenType::KW_MIN_PLAYERS:
        case TokenType::KW_MAX_PLAYERS:
        case TokenType::KW_NUM_TILES:
        case TokenType::KW_TILES:
        case TokenType::KW_DEFAULT_PLAYER:
        case TokenType::KW_DEFAULT_TILE:
        case TokenType::KW_ON_LAND:
        case TokenType::KW_ADVANCE:
        case TokenType::KW_ENDTURN:
        case TokenType::KW_WIN:
            // Location loc = stream.peek().location;
            // std::unique_ptr<VariableExprASTNode> idNode = std::make_unique<VariableExprASTNode>(stream.peek().text, stream.consume().location);

            // // if not fn call
            // if (stream.peek().type != TokenType::LPAREN) {
            //     return idNode;
            // }

            // // if fn call
            // Location codeBlockLoc = stream.peek().location;
            // return std::make_unique<CallExprASTNode>(
            //     idNode,
            //     std::make_unique<CodeBlockASTNode>(codeBlock, codeBlockLoc),
            //     loc
            // );
        default:
            return nullptr; // TODO: add error
    }

    return nullptr;
}
