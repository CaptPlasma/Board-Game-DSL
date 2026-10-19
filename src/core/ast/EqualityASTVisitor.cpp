#include "core/ast/EqualityASTVisitor.h"

#include <iostream>

void EqualityASTVisitor::visit(const LiteralExprASTNode& node) {
    if (const LiteralExprASTNode* rhs = dynamic_cast<const LiteralExprASTNode*>(&target)) {
        if (node.getLiteralType() == rhs->getLiteralType()
            && node.getValue() == rhs->getValue()
            && node.getLocation().line == rhs->getLocation().line
            && node.getLocation().column == rhs->getLocation().column
        ) {
            is_equal = true;
        }
        else {
            is_equal = false;
        }
    }
    else {
        is_equal = false;
    }
}

void EqualityASTVisitor::visit(const BinaryExprASTNode& node) {
    if (const BinaryExprASTNode* rhs = dynamic_cast<const BinaryExprASTNode*>(&target)) {
        if (node.getOperation() == rhs->getOperation()
            && node.getLocation().line == rhs->getLocation().line
            && node.getLocation().column == rhs->getLocation().column
        ) {
            is_equal = (*node.getLeft() == *rhs->getLeft()) && (*node.getRight() == *rhs->getRight());
        }
        else {
            is_equal = false;
        }
    }
    else {
        is_equal = false;
    }
}

void EqualityASTVisitor::visit(const UnaryExprASTNode& node) {
    if (const UnaryExprASTNode* rhs = dynamic_cast<const UnaryExprASTNode*>(&target)) {
        if (node.getOperation() == rhs->getOperation()
            && node.getLocation().line == rhs->getLocation().line
            && node.getLocation().column == rhs->getLocation().column
        ) {
            is_equal = *node.getChild() == *rhs->getChild();
        }
        else {
            is_equal = false;
        }
    }
    else {
        is_equal = false;
    }
}

void EqualityASTVisitor::visit(const VariableExprASTNode& node) {
    if (const VariableExprASTNode* rhs = dynamic_cast<const VariableExprASTNode*>(&target)) {
        if (node.getName() == rhs->getName()
            && node.getLocation().line == rhs->getLocation().line
            && node.getLocation().column == rhs->getLocation().column
        ) {
            is_equal = true;
        }
        else {
            is_equal = false;
        }
    }
    else {
        is_equal = false;
    }
}

void EqualityASTVisitor::visit(const ArrayExprASTNode& node) {
    if (const ArrayExprASTNode* rhs = dynamic_cast<const ArrayExprASTNode*>(&target)) {
        if (node.getLocation().line == rhs->getLocation().line
            && node.getLocation().column == rhs->getLocation().column
        ) {
            is_equal = (node.getMembers().size() == rhs->getMembers().size())
                && std::equal(node.getMembers().begin(), node.getMembers().end(), rhs->getMembers().begin(), [](const std::unique_ptr<ExprASTNode>& a, const std::unique_ptr<ExprASTNode>& b) {
                    return *a.get() == *b.get();
                });
        }
        else {
            is_equal = false;
        }
    }
    else {
        is_equal = false;
    }
}

void EqualityASTVisitor::visit(const CodeBlockASTNode& node) {
    if (const CodeBlockASTNode* rhs = dynamic_cast<const CodeBlockASTNode*>(&target)) {
        if (node.getLocation().line == rhs->getLocation().line
            && node.getLocation().column == rhs->getLocation().column
        ) {
            is_equal = (node.getBody().size() == rhs->getBody().size())
                && std::equal(node.getBody().begin(), node.getBody().end(), rhs->getBody().begin(), [](const std::unique_ptr<ASTNode>& a, const std::unique_ptr<ASTNode>& b) {
                    return *a.get() == *b.get();
                });
        }
        else {
            is_equal = false;
        }
    }
    else {
        is_equal = false;
    }
}

void EqualityASTVisitor::visit(const ProgramASTNode& node) {
    if (const ProgramASTNode* rhs = dynamic_cast<const ProgramASTNode*>(&target)) {
        if (node.getLocation().line == rhs->getLocation().line
            && node.getLocation().column == rhs->getLocation().column
        ) {
            is_equal = (node.getBody().size() == rhs->getBody().size())
                && std::equal(node.getBody().begin(), node.getBody().end(), rhs->getBody().begin(), [](const std::unique_ptr<ASTNode>& a, const std::unique_ptr<ASTNode>& b) {
                    return *a.get() == *b.get();
                });
        }
        else {
            is_equal = false;
        }
    }
    else {
        is_equal = false;
    }
}

void EqualityASTVisitor::visit(const FunctionExprASTNode& node) {
    if (const FunctionExprASTNode* rhs = dynamic_cast<const FunctionExprASTNode*>(&target)) {
        if (node.getLocation().line == rhs->getLocation().line
            && node.getLocation().column == rhs->getLocation().column
        ) {
            is_equal = (node.getParams().size() == rhs->getParams().size())
                && std::equal(node.getParams().begin(), node.getParams().end(), rhs->getParams().begin(), [](const std::unique_ptr<ExprASTNode>& a, const std::unique_ptr<ExprASTNode>& b) {
                    return *a.get() == *b.get();
                })
                && (*node.getBody() == *rhs->getBody());
        }
        else {
            is_equal = false;
        }
    }
    else {
        is_equal = false;
    }
}

void EqualityASTVisitor::visit(const CallExprASTNode& node) {
    if (const CallExprASTNode* rhs = dynamic_cast<const CallExprASTNode*>(&target)) {
        if (node.getLocation().line == rhs->getLocation().line
            && node.getLocation().column == rhs->getLocation().column
        ) {
            is_equal = (*node.getFn() == *rhs->getFn())
                && (node.getParams().size() == rhs->getParams().size())
                && std::equal(node.getParams().begin(), node.getParams().end(), rhs->getParams().begin(), [](const std::unique_ptr<ExprASTNode>& a, const std::unique_ptr<ExprASTNode>& b) {
                    return *a.get() == *b.get();
                });
        }
        else {
            is_equal = false;
        }
    }
    else {
        is_equal = false;
    }
}

void EqualityASTVisitor::visit(const OptionASTNode& node) {}
void EqualityASTVisitor::visit(const LoopASTNode& node) {
    if (const LoopASTNode* rhs = dynamic_cast<const LoopASTNode*>(&target)) {
        if (node.getLocation().line == rhs->getLocation().line
            && node.getLocation().column == rhs->getLocation().column
        ) {
            is_equal = (*node.getCondition() == *rhs->getCondition())
                && (*node.getBody() == *rhs->getBody());
        }
        else {
            is_equal = false;
        }
    }
    else {
        is_equal = false;
    }
}

void EqualityASTVisitor::visit(const ForEachASTNode& node) {
    if (const ForEachASTNode* rhs = dynamic_cast<const ForEachASTNode*>(&target)) {
        if (node.getLocation().line == rhs->getLocation().line
            && node.getLocation().column == rhs->getLocation().column
        ) {
            is_equal = (*node.getVariable() == *rhs->getVariable())
                && (*node.getIterable() == *rhs->getIterable())
                && (*node.getBody() == *rhs->getBody());
        }
        else {
            is_equal = false;
        }
    }
    else {
        is_equal = false;
    }
}

void EqualityASTVisitor::visit(const ConditionalASTNode& node) {
    if (const ConditionalASTNode* rhs = dynamic_cast<const ConditionalASTNode*>(&target)) {
        if (node.getLocation().line == rhs->getLocation().line
            && node.getLocation().column == rhs->getLocation().column
        ) {
            is_equal = (*node.getCondition() == *rhs->getCondition())
                && (*node.getBody() == *rhs->getBody())
                && (*node.getAlternative() == *rhs->getAlternative());
        }
        else {
            is_equal = false;
        }
    }
    else {
        is_equal = false;
    }
}

void EqualityASTVisitor::visit(const ReturnASTNode& node) {
    if (const ReturnASTNode* rhs = dynamic_cast<const ReturnASTNode*>(&target)) {
        if (node.getLocation().line == rhs->getLocation().line
            && node.getLocation().column == rhs->getLocation().column
        ) {
            const ExprASTNode* lhs_value = node.getValue();
            const ExprASTNode* rhs_value = rhs->getValue();
            is_equal = (lhs_value == nullptr && rhs_value == nullptr) 
                || (lhs_value != nullptr && rhs_value != nullptr && *lhs_value == *rhs_value);
        }
        else {
            is_equal = false;
        }
    }
    else {
        is_equal = false;
    }
}

void EqualityASTVisitor::visit(const BreakASTNode& node) {
    if (const BreakASTNode* rhs = dynamic_cast<const BreakASTNode*>(&target)) {
        if (node.getLocation().line == rhs->getLocation().line
            && node.getLocation().column == rhs->getLocation().column
        ) {
            is_equal = true;
        }
        else {
            is_equal = false;
        }
    }
    else {
        is_equal = false;
    }
}

void EqualityASTVisitor::visit(const ErrorASTNode& node) {
    if (const ErrorASTNode* rhs = dynamic_cast<const ErrorASTNode*>(&target)) {
        if (node.getLocation().line == rhs->getLocation().line
            && node.getLocation().column == rhs->getLocation().column
        ) {
            is_equal = node.getMessage() == rhs->getMessage();
        }
        else {
            is_equal = false;
        }
    }
    else {
        is_equal = false;
    }
}
