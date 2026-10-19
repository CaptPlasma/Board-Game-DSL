#include "core/parser/Parser.h"
#include "core/ast/ASTNode.h"
#include "TokenStream.h"

#include <stdexcept>

ASTNode::SourceLocation::SourceLocation(Location loc)
    : line(loc.line), column(loc.column) {}

TokenType getClosingTokenType(TokenType tt) {
    switch (tt) {
        case TokenType::LBRACE:
            return TokenType::RBRACE;
        case TokenType::LBRACK:
            return TokenType::RBRACK;
        case TokenType::LPAREN:
            return TokenType::RPAREN;
    }
    throw std::runtime_error("Parser.cpp getClosingToken() called on unsupported token type");
}

void ignoreSpacing(TokenStream& stream) {
    while (stream.peek().type == TokenType::NEWLINE
        || stream.peek().type == TokenType::INDENT
        || stream.peek().type == TokenType::DEDENT) {
        stream.consume();
    }
}

BinaryExprASTNode::Operation getBinaryOperationFromTokenType(TokenType tt) {
    switch (tt) {
        case TokenType::OP_MUL:
            return BinaryExprASTNode::Operation::Mul;
        case TokenType::OP_DIV:
            return BinaryExprASTNode::Operation::Div;
        case TokenType::OP_MOD:
            return BinaryExprASTNode::Operation::Mod;
        case TokenType::OP_PLUS:
            return BinaryExprASTNode::Operation::Add;
        case TokenType::OP_MINUS:
            return BinaryExprASTNode::Operation::Sub;
        case TokenType::OP_EQUALS:
            return BinaryExprASTNode::Operation::EQ;
        case TokenType::OP_NOT_EQUALS:
            return BinaryExprASTNode::Operation::DNE;
        case TokenType::OP_LESS:
            return BinaryExprASTNode::Operation::LT;
        case TokenType::OP_LESS_EQUALS:
            return BinaryExprASTNode::Operation::LTE;
        case TokenType::OP_GREATER:
            return BinaryExprASTNode::Operation::GT;
        case TokenType::OP_GREATER_EQUALS:
            return BinaryExprASTNode::Operation::GTE;
        case TokenType::OP_AND:
            return BinaryExprASTNode::Operation::And;
        case TokenType::OP_OR:
            return BinaryExprASTNode::Operation::Or;
        case TokenType::KW_ASSIGN:
            return BinaryExprASTNode::Operation::Assign;
        case TokenType::DOT:
            return BinaryExprASTNode::Operation::Field;
    }
    throw std::runtime_error("Parser.cpp getBinaryOperationFromTokenType() called on unsupported token type");
}

std::unique_ptr<ExprASTNode> createIdLiteralNode(TokenStream& stream) {
    std::string_view text = stream.peek().text;
    switch (stream.peek().type) {
        case TokenType::IDENTIFIER:
            return std::make_unique<VariableExprASTNode>(text, stream.consume().location);
        case TokenType::TOKEN_NUMBER:
            return std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Number, text, stream.consume().location);
        case TokenType::TOKEN_STRING:
            if (stream.peek().text.front() == '\"' && stream.peek().text.back() == '\"') {
                text = std::string_view(text.substr(1, text.length() - 2));
                return std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::String, text, stream.consume().location);
            }
            else {
                throw std::runtime_error("Parser.cpp createIdLiteralNode() called on string token without opening and closing dquotes");
            }
        case TokenType::TOKEN_BOOL:
            return std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Boolean, text, stream.consume().location);
        case TokenType::TOKEN_NONE:
            return std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::None, text, stream.consume().location);
    }
    throw std::runtime_error("Parser.cpp createIdLiteralNode() called on unsupported token type");
}
