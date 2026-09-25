#ifndef ASTNODE_H
#define ASTNODE_H

#include <vector>
#include <string>
#include <memory>

class ASTVisitor;

class ASTNode {
public:
    struct SourceLocation {
        size_t line = 0;
        size_t column = 0;
    };

    explicit ASTNode(SourceLocation loc = {}) : location(loc) {}
    virtual ~ASTNode() = default;

    virtual void accept(ASTVisitor& visitor) = 0;

    SourceLocation getLocation() const {return location;}

private:
    SourceLocation location;
};

class ExprASTNode : public ASTNode {
    using ASTNode::ASTNode;
};

class LiteralExprASTNode : public ExprASTNode {
public:
    enum class Type {Number, Boolean, String};

    LiteralExprASTNode(Type t, std::string val, SourceLocation loc)
        : ExprASTNode(loc), literalType(t), value(std::move(val)) {}

    Type getLiteralType() const {return literalType;}
    std::string_view getValue() const {return value;}

    void accept(ASTVisitor& visitor) override;

private:
    Type literalType;
    std::string value;
};

class BinaryExprASTNode : public ExprASTNode {
public:
    enum class Operation {Add, Subtract, Multiply, Divide, Assign, EQ, GT, LT, GTE, LTE, AND, OR, XOR};

    BinaryExprASTNode(Operation operation, std::unique_ptr<ExprASTNode> left, std::unique_ptr<ExprASTNode> right, SourceLocation loc = {})
        : ExprASTNode(loc), operation(operation), left(std::move(left)), right(std::move(right)) {}

    Operation getOperation() const {return operation;}
    ExprASTNode* getLeft() const {return left.get();}
    ExprASTNode* getRight() const {return right.get();}

    void accept(ASTVisitor& visitor) override;

private:
    Operation operation;
    std::unique_ptr<ExprASTNode> left;
    std::unique_ptr<ExprASTNode> right;
};

class UnaryExprASTNode : public ExprASTNode {
public:
    enum class Operation {NOT, NEGATIVE};

    UnaryExprASTNode(Operation operation, std::unique_ptr<ExprASTNode> child, SourceLocation loc = {})
        : ExprASTNode(loc), operation(operation), child(std::move(child)) {}

    Operation getOperation() const {return operation;}
    ExprASTNode* getChild() const {return child.get();}

    void accept(ASTVisitor& visitor) override;

private:
    Operation operation;
    std::unique_ptr<ExprASTNode> child;
};

class VariableExprASTNode : public ExprASTNode {
public:
    VariableExprASTNode(std::string name, SourceLocation loc = {})
        : ExprASTNode(loc), name(name) {}
    
    std::string_view getName() const {return name;}

    void accept(ASTVisitor& visitor) override;

private:
    std::string name;
};

#endif