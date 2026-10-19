#ifndef DUMPASTVISITOR_H
#define DUMPASTVISITOR_H

#include "core/ast/ASTVisitor.h"
#include <iostream>

class DumpASTVisitor : public ASTVisitor {
public:
    explicit DumpASTVisitor(std::ostream& os = std::cout) : out(os) {}

    void visit(const LiteralExprASTNode& node) override;
    void visit(const BinaryExprASTNode& node) override;
    void visit(const UnaryExprASTNode& node) override;
    void visit(const VariableExprASTNode& node) override;
    void visit(const ArrayExprASTNode& node) override;
    void visit(const CodeBlockASTNode& node) override;
    void visit(const ProgramASTNode& node) override;
    void visit(const FunctionExprASTNode& node) override;
    void visit(const CallExprASTNode& node) override;
    void visit(const OptionASTNode& node) override;
    void visit(const LoopASTNode& node) override;
    void visit(const ForEachASTNode& node) override;
    void visit(const ConditionalASTNode& node) override;
    void visit(const ReturnASTNode& node) override;
    void visit(const BreakASTNode& node) override;
    void visit(const ErrorASTNode& node) override;

private:
    unsigned indentLevel = 0;
    std::ostream& out;
    void printPrefix(ASTNode::SourceLocation loc);
};

#endif