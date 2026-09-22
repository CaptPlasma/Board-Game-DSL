#ifndef ASTNODE_H
#define ASTNODE_H

#include <vector>
#include <string>
#include <memory>

class ASTNode {
public:
    struct SourceLocation {
        size_t line = 0;
        size_t column = 0;
    };

    explicit ASTNode(SourceLocation loc = {}) : location(loc) {}
    virtual ~ASTNode() = default;

private:
    SourceLocation location;
};

// TODO: concrete node types (wait for tokenizer header completion)

class LiteralASTNode : public ASTNode {
public:
    enum class Type {Number, Boolean, String};

    LiteralASTNode(Type t, std::string val, SourceLocation loc)
        : ASTNode(loc), literalType(t), value(std::move(val)) {}

    Type getLiteralType() const {return literalType;}
    std::string_view getValue() const {return value;}

private:
    Type literalType;
    std::string value;
};

class BinaryExprASTNode : public ASTNode {
public:
    enum class Operation {Add, Subtract, Multiply, Divide, Assign, EQ, GT, LT, GTE, LTE, AND, OR, XOR};

    BinaryExprASTNode(Operation operation, std::unique_ptr<ASTNode> left, std::unique_ptr<ASTNode> right, SourceLocation loc = {})
        : ASTNode(loc), operation(operation), left(std::move(left)), right(std::move(right)) {}

    Operation getOperation() const {return operation;}
    ASTNode* getLeft() const {return left.get();}
    ASTNode* getRight() const {return right.get();}

private:
    Operation operation;
    std::unique_ptr<ASTNode> left;
    std::unique_ptr<ASTNode> right;
};

#endif