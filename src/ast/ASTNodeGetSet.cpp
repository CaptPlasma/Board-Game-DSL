#include "ast/ASTNode.h"

void BinaryExprASTNode::setRight(std::unique_ptr<ExprASTNode> right) {
    this->right = std::move(right);
}
