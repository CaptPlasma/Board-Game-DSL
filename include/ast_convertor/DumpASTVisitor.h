#ifndef DUMPASTVISITOR_H
#define DUMPASTVISITOR_H

#include "ast_convertor/ASTVisitor.h"
#include <iostream>

class DumpASTVisitor : public ASTVisitor {
public:
    explicit DumpASTVisitor(std::ostream& os = std::cout) : out(os) {}

    void visit(LiteralExprASTNode& node) override;
    void visit(BinaryExprASTNode& node) override;
    void visit(UnaryExprASTNode& node) override;
    void visit(VariableExprASTNode& node) override;

private:
    unsigned indentLevel = 0;
    std::ostream& out;
    void printIndent();
};

#endif