#include "core/ast/ASTNode.h"

void BinaryExprASTNode::setRight(std::unique_ptr<ExprASTNode> right) {
    this->right = std::move(right);
}

void BinaryExprASTNode::setLeft(std::unique_ptr<ExprASTNode> left) {
    this->left = std::move(left);
}

void UnaryExprASTNode::setChild(std::unique_ptr<ExprASTNode> child) {
    this->child = std::move(child);
}

void CallExprASTNode::setFn(std::unique_ptr<ExprASTNode> fn) {
    this->fn = std::move(fn);
}
