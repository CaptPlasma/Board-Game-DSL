#ifndef CSTNode_H
#define CSTNode_H

#include <memory>
#include <string>

#include "tokenizer.h"

class CSTNode {
public:
    enum class NodeType {
        Leaf,
        BinaryExpr,
        UnaryExpr,
        // Add more types
    };

    explicit CSTNode(NodeType type, Location loc) : type(type), location(loc) {}
    virtual ~CSTNode() = default;

    NodeType getNodeType() const { return type; }
    Location getLocation() const { return location; }

private:
    NodeType type;
    Location location;
};

class LeafCSTNode : public CSTNode {
public:
    explicit LeafCSTNode(Token token) : CSTNode(NodeType::Leaf, token.location), token(token) {}

    const Token&     getToken()     const { return token; }
    TokenType        getTokenType() const { return token.type; }
    std::string_view getText()      const { return token.text; }

private:
    Token token;
};

class UnaryExprCSTNode : public CSTNode {
public:
    UnaryExprCSTNode(Token operation, std::unique_ptr<CSTNode> child)
        : CSTNode(NodeType::UnaryExpr, operation.location),
          operation(operation), child(std::move(child)) {}

    const Token&   getOperation() const { return operation; }
    const CSTNode* getChild()     const { return child.get(); }

private:
    Token operation;
    std::unique_ptr<CSTNode> child;
};

class BinaryExprCSTNode : public CSTNode {
public:
    BinaryExprCSTNode(Token operation, std::unique_ptr<CSTNode> left, std::unique_ptr<CSTNode> right)
        : CSTNode(NodeType::BinaryExpr, operation.location),
          operation(operation), left(std::move(left)), right(std::move(right)) {}

    const Token&   getOperation() const { return operation; }
    const CSTNode* getLeft()      const { return left.get(); }
    const CSTNode* getRight()     const { return right.get(); }

private:
    Token operation;
    std::unique_ptr<CSTNode> left;
    std::unique_ptr<CSTNode> right;
};

#endif