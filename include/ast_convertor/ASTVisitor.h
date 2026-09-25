#ifndef ASTVISITOR_H
#define ASTVISITOR_H

#include "ast_convertor/ASTNode.h"

class ASTVisitor {
public:
    virtual ~ASTVisitor() = default;

    virtual void visit(LiteralExprASTNode& node);
    virtual void visit(BinaryExprASTNode& node);
    virtual void visit(UnaryExprASTNode& node);
    virtual void visit(VariableExprASTNode& node);
};

#endif