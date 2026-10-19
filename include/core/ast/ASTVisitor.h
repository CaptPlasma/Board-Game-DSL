#ifndef ASTVISITOR_H
#define ASTVISITOR_H

#include "core/ast/ASTNode.h"

class ASTVisitor {
public:
    virtual ~ASTVisitor() = default;

    virtual void visit(const LiteralExprASTNode& node);
    virtual void visit(const BinaryExprASTNode& node);
    virtual void visit(const UnaryExprASTNode& node);
    virtual void visit(const VariableExprASTNode& node);
    virtual void visit(const ArrayExprASTNode& node);
    virtual void visit(const CodeBlockASTNode& node);
    virtual void visit(const ProgramASTNode& node);
    virtual void visit(const FunctionExprASTNode& node);
    virtual void visit(const CallExprASTNode& node);
    virtual void visit(const OptionASTNode& node);
    virtual void visit(const LoopASTNode& node);
    virtual void visit(const ForEachASTNode& node);
    virtual void visit(const ConditionalASTNode& node);
    virtual void visit(const ReturnASTNode& node);
    virtual void visit(const BreakASTNode& node);
    virtual void visit(const ErrorASTNode& node);
};

#endif