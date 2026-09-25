#ifndef ASTVISITOR_H
#define ASTVISITOR_H

#include "ASTNode.h"

class ASTVisitor {
public:
    virtual ~ASTVisitor() = default;

    virtual void visit(LiteralExprASTNode& node);
    virtual void visit(BinaryExprASTNode& node);
    virtual void visit(UnaryExprASTNode& node);
    virtual void visit(VariableExprASTNode& node);
};

class DumpASTVisitor : public ASTVisitor {
public:
    void visit(LiteralExprASTNode& node) override;
    void visit(BinaryExprASTNode& node) override;
    void visit(UnaryExprASTNode& node) override;
    void visit(VariableExprASTNode& node) override;
};

#endif