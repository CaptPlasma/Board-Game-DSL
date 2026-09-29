#include "ast/ASTNode.h"
#include "ast/ASTVisitor.h"
#include "ast/DumpASTVisitor.h"

std::ostream& operator<<(std::ostream& os, const ASTNode& node) {
    DumpASTVisitor visitor(os);
    const_cast<ASTNode&>(node).accept(visitor); 
    return os;
}

void LiteralExprASTNode::accept(ASTVisitor& visitor) const {
    visitor.visit(*this);
}

void BinaryExprASTNode::accept(ASTVisitor& visitor) const {
    visitor.visit(*this);
}

void UnaryExprASTNode::accept(ASTVisitor& visitor) const {
    visitor.visit(*this);
}

void VariableExprASTNode::accept(ASTVisitor& visitor) const {
    visitor.visit(*this);
}

void CodeBlockASTNode::accept(ASTVisitor& visitor) const {
    visitor.visit(*this);
}

void ProgramASTNode::accept(ASTVisitor& visitor) const {
    visitor.visit(*this);
}

void FunctionExprASTNode::accept(ASTVisitor& visitor) const {
    visitor.visit(*this);
}

void CallExprASTNode::accept(ASTVisitor& visitor) const {
    visitor.visit(*this);
}

void OptionASTNode::accept(ASTVisitor& visitor) const {
    visitor.visit(*this);
}

void LoopASTNode::accept(ASTVisitor& visitor) const {
    visitor.visit(*this);
}

void ConditionalASTNode::accept(ASTVisitor& visitor) const {
    visitor.visit(*this);
}

void ReturnASTNode::accept(ASTVisitor& visitor) const {
    visitor.visit(*this);
}

void BreakASTNode::accept(ASTVisitor& visitor) const {
    visitor.visit(*this);
}
