#include "core/ast/ASTVisitor.h"

void ASTVisitor::visit(const LiteralExprASTNode& node) {

}

void ASTVisitor::visit(const BinaryExprASTNode& node) {
    node.getLeft()->accept(*this);
    node.getRight()->accept(*this);
}

void ASTVisitor::visit(const UnaryExprASTNode& node) {
    node.getChild()->accept(*this);
}

void ASTVisitor::visit(const VariableExprASTNode& node) {

}

void ASTVisitor::visit(const ArrayExprASTNode& node) {
    for (const std::unique_ptr<ExprASTNode>& node : node.getMembers())
        node->accept(*this);
}

void ASTVisitor::visit(const CodeBlockASTNode& node) {
    for (const std::unique_ptr<ASTNode>& node : node.getBody())
        node->accept(*this);
}

void ASTVisitor::visit(const ProgramASTNode& node) {
    for (const std::unique_ptr<ASTNode>& node : node.getBody())
        node->accept(*this);
}

void ASTVisitor::visit(const FunctionExprASTNode& node) {
    for (const std::unique_ptr<ExprASTNode>& node : node.getParams())
        node->accept(*this);
    node.getBody()->accept(*this);
}

void ASTVisitor::visit(const CallExprASTNode& node) {
    node.getFn()->accept(*this);
    for (const std::unique_ptr<ExprASTNode>& node : node.getParams())
        node->accept(*this);
}

void ASTVisitor::visit(const OptionASTNode& node) {
    node.getTarget()->accept(*this);
    node.getPrompt()->accept(*this);
    for (const std::unique_ptr<LiteralExprASTNode>& node : node.getOptions())
        node->accept(*this);
    for (const std::unique_ptr<CodeBlockASTNode>& node : node.getBodies())
        node->accept(*this);
}

void ASTVisitor::visit(const LoopASTNode& node) {
    node.getCondition()->accept(*this);
    node.getBody()->accept(*this);
}

void ASTVisitor::visit(const ForEachASTNode& node) {
    node.getVariable()->accept(*this);
    node.getIterable()->accept(*this);
    node.getBody()->accept(*this);
}

void ASTVisitor::visit(const ConditionalASTNode& node) {
    node.getCondition()->accept(*this);
    node.getBody()->accept(*this);
    node.getAlternative()->accept(*this);
}

void ASTVisitor::visit(const ReturnASTNode& node) {
    if (node.getValue()) node.getValue()->accept(*this);
}

void ASTVisitor::visit(const BreakASTNode& node) {
    
}

void ASTVisitor::visit(const ErrorASTNode& node) {
    
}
