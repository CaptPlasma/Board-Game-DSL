#include "core/ast/ASTNode.h"
#include "core/ast/ASTVisitor.h"
#include "core/ast/DumpASTVisitor.h"
#include "core/ast/EqualityASTVisitor.h"

std::ostream& operator<<(std::ostream& os, const ASTNode& node) {
    DumpASTVisitor visitor(os);
    const_cast<ASTNode&>(node).accept(visitor); 
    return os;
}

bool operator==(const ASTNode& lhs, const ASTNode& rhs) {
    EqualityASTVisitor visitor(rhs);
    const_cast<ASTNode&>(lhs).accept(visitor);
    return visitor.result();
}

void BinaryExprASTNode::rotateRight(std::unique_ptr<BinaryExprASTNode> newRight) {
    newRight->left = std::move(this->right);
    this->right = std::move(newRight);
}

void BinaryExprASTNode::rotateRight(std::unique_ptr<UnaryExprASTNode> newRight) {
    newRight->setChild(std::move(this->right));
    this->right = std::move(newRight);
}

void BinaryExprASTNode::rotateRight(std::unique_ptr<CallExprASTNode> newRight) {
    newRight->setFn(std::move(this->right));
    this->right = std::move(newRight);
}

void UnaryExprASTNode::rotateChild(std::unique_ptr<BinaryExprASTNode> newChild) {
    newChild->setLeft(std::move(this->child));
    this->child = std::move(newChild);
}

void UnaryExprASTNode::rotateChild(std::unique_ptr<CallExprASTNode> newChild) {
    newChild->setFn(std::move(this->child));
    this->child = std::move(newChild);
}
