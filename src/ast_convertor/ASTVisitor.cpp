#include "ast_convertor/ASTVisitor.h"

void ASTVisitor::visit(LiteralExprASTNode& node) {

}

void ASTVisitor::visit(BinaryExprASTNode& node) {
    if (node.getLeft()) node.getLeft()->accept(*this);
    if (node.getRight()) node.getRight()->accept(*this);
}

void ASTVisitor::visit(UnaryExprASTNode& node) {
    if (node.getChild()) node.getChild()->accept(*this);
}

void ASTVisitor::visit(VariableExprASTNode& node) {

}
