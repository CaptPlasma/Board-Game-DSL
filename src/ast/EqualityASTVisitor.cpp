#include "ast/EqualityASTVisitor.h"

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

void EqualityASTVisitor::visit(const CodeBlockASTNode& node) {}

void EqualityASTVisitor::visit(const ProgramASTNode& node) {
    if (const ProgramASTNode* rhs = dynamic_cast<const ProgramASTNode*>(&target)) {
    std::cout<<1<<std::endl;
        if (node.getLocation().line == rhs->getLocation().line
            && node.getLocation().column == rhs->getLocation().column
        ) {
    std::cout<<2<<std::endl;
            is_equal = node.getBody() == rhs->getBody();
            std::cout<<(*node.getBody()[0].get()==*rhs->getBody()[0].get())<<std::endl;
        }
        else {
    std::cout<<3<<std::endl;
            is_equal = false;
        }
    }
    else {
    std::cout<<4<<std::endl;
        is_equal = false;
    }
}

void EqualityASTVisitor::visit(const FunctionExprASTNode& node) {}
void EqualityASTVisitor::visit(const CallExprASTNode& node) {}
void EqualityASTVisitor::visit(const OptionASTNode& node) {}
void EqualityASTVisitor::visit(const LoopASTNode& node) {}
void EqualityASTVisitor::visit(const ConditionalASTNode& node) {}
void EqualityASTVisitor::visit(const ReturnASTNode& node) {}
void EqualityASTVisitor::visit(const BreakASTNode& node) {}
