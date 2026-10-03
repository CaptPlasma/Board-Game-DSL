#include "core/ast/DumpASTVisitor.h"
#include <iostream>

void DumpASTVisitor::printIndent() {
    for (int i = 0; i < indentLevel; i++)
        out << "\t";
}

void DumpASTVisitor::visit(const LiteralExprASTNode& node) {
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
        case BinaryExprASTNode::Operation::Index: return "[]";
        case BinaryExprASTNode::Operation::Field: return ".";
    }
    return "Unknown operation";
}
}

void DumpASTVisitor::visit(const BinaryExprASTNode& node) {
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
        case UnaryExprASTNode::Operation::Pos: return "+";
    }
    return "Unknown operation";
}
}

void DumpASTVisitor::visit(const UnaryExprASTNode& node) {
    printIndent();

    out << "UnaryExpr [" << unaryOpToString(node.getOperation()) << "]\n";

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}

void DumpASTVisitor::visit(const VariableExprASTNode& node) {
    printIndent();

    out << "VariableExpr: " << node.getName() << '\n';

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}

void DumpASTVisitor::visit(const CodeBlockASTNode& node) {
    printIndent();

    out << "CodeBlock:\n";

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}

void DumpASTVisitor::visit(const ProgramASTNode& node) {
    printIndent();

    out << "Program:\n";

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}

void DumpASTVisitor::visit(const FunctionExprASTNode& node) {
    printIndent();

    out << "Function:\n";

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}

void DumpASTVisitor::visit(const CallExprASTNode& node) {
    printIndent();

    out << "Call:\n";

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}

void DumpASTVisitor::visit(const OptionASTNode& node) {
    printIndent();

    out << "Options:\n";

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}

void DumpASTVisitor::visit(const LoopASTNode& node) {
    printIndent();

    out << "Loop:\n";

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}

void DumpASTVisitor::visit(const ConditionalASTNode& node) {
    printIndent();

    out << "If/Else:\n";

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}

void DumpASTVisitor::visit(const ReturnASTNode& node) {
    printIndent();

    out << "Return:\n";

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}

void DumpASTVisitor::visit(const BreakASTNode& node) {
    printIndent();

    out << "Break\n";

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}

void DumpASTVisitor::visit(const ErrorASTNode& node) {
    printIndent();

    out << "Error: " << node.getMessage() << '\n';

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}
