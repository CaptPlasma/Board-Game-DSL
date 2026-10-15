#ifndef ERRORDUMPASTVISITOR_H
#define ERRORDUMPASTVISITOR_H

#include "core/ast/ASTVisitor.h"
#include <iostream>

class ErrorDumpASTVisitor : public ASTVisitor {
public:
    explicit ErrorDumpASTVisitor(std::ostream& os = std::cout) : out(os) {}

    void visit(const ErrorASTNode& node) override;

private:
    std::ostream& out;
};

#endif