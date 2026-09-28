#include "ASTNode.h"
#include "ASTVisitor.h"

void LiteralExprASTNode::accept(ASTVisitor& visitor) {
    visitor.visit(*this);
}

void BinaryExprASTNode::accept(ASTVisitor& visitor) {
    visitor.visit(*this);
}

void UnaryExprASTNode::accept(ASTVisitor& visitor) {
    visitor.visit(*this);
}

void VariableExprASTNode::accept(ASTVisitor& visitor) {
    visitor.visit(*this);
}
