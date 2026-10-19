#include "core/ast/ASTNode.h"
#include "core/ast/ASTVisitor.h"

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

void ArrayExprASTNode::accept(ASTVisitor& visitor) const {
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

void ForEachASTNode::accept(ASTVisitor& visitor) const {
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

void ErrorASTNode::accept(ASTVisitor& visitor) const {
    visitor.visit(*this);
}
