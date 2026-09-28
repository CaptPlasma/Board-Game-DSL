#include "ast_convertor/DumpASTVisitor.h"
#include <iostream>

void DumpASTVisitor::printIndent() {
    for (int i = 0; i < indentLevel; i++)
        out << "\t";
}

void DumpASTVisitor::visit(LiteralExprASTNode& node) {
    printIndent();
    out << "LiteralExpr: ";

    if (node.getLiteralType() == LiteralExprASTNode::Type::String) {
        out << "\"" << node.getValue() << "\"\n";
    } else {
        out << node.getValue() << '\n';
    }

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}

// helper for BinaryExpr
namespace {
std::string binaryOpToString(BinaryExprASTNode::Operation op) {
    switch (op) {
        case BinaryExprASTNode::Operation::Add: return "+";
        case BinaryExprASTNode::Operation::Sub: return "-";
        case BinaryExprASTNode::Operation::Mul: return "*";
        case BinaryExprASTNode::Operation::Div: return "/";
        case BinaryExprASTNode::Operation::Assign: return "=";
        case BinaryExprASTNode::Operation::EQ: return "==";
        case BinaryExprASTNode::Operation::GT: return ">";
        case BinaryExprASTNode::Operation::LT: return "<";
        case BinaryExprASTNode::Operation::GTE: return ">=";
        case BinaryExprASTNode::Operation::LTE: return "<=";
        case BinaryExprASTNode::Operation::And: return "&&";
        case BinaryExprASTNode::Operation::Or: return "||";
    }
    return "Unknown operation";
}
}

void DumpASTVisitor::visit(BinaryExprASTNode& node) {
    printIndent();

    out << "BinaryExpr [" << binaryOpToString(node.getOperation()) << "]\n";

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}

// helper for UnaryExpr
namespace {
std::string unaryOpToString(UnaryExprASTNode::Operation op) {
    switch (op) {
        case UnaryExprASTNode::Operation::Not: return "!";
        case UnaryExprASTNode::Operation::Neg: return "-";
    }
    return "Unknown operation";
}
}

void DumpASTVisitor::visit(UnaryExprASTNode& node) {
    printIndent();

    out << "UnaryExpr [" << unaryOpToString(node.getOperation()) << "]\n";

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}

void DumpASTVisitor::visit(VariableExprASTNode& node) {
    printIndent();

    out << "VariableExpr: " << node.getName() << '\n';

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}
