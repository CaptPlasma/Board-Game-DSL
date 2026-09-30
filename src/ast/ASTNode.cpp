#include "ast/ASTNode.h"
#include "ast/ASTVisitor.h"
#include "ast/DumpASTVisitor.h"

std::ostream& operator<<(std::ostream& os, const ASTNode& node) {
    DumpASTVisitor visitor(os);
    const_cast<ASTNode&>(node).accept(visitor); 
    return os;
}

void BinaryExprASTNode::rotateRight(std::unique_ptr<BinaryExprASTNode> newRight) {
    newRight->left = std::move(this->right);
    this->right = std::move(newRight);
}

void BinaryExprASTNode::rotateRight(std::unique_ptr<UnaryExprASTNode> newRight) {
    newRight->setChild(std::move(this->right));
    this->right = std::move(newRight);
}
