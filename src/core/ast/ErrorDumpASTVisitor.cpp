#include "core/ast/ErrorDumpASTVisitor.h"

void ErrorDumpASTVisitor::visit(const ErrorASTNode& node) {
    out << "[line " << node.getLocation().line << ", column " << node.getLocation().column << "] " << node.getMessage() << '\n';

    ASTVisitor::visit(node);
}
