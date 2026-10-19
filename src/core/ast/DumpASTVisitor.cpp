#include "core/ast/DumpASTVisitor.h"
#include <cmath>

void DumpASTVisitor::printPrefix(ASTNode::SourceLocation loc) {
    out << "[Ln ";
    for (int i = 0; i < 3 - log10(loc.line); i++)
        out << ' ';
    out << loc.line;
    out << ", Col ";
    for (int i = 0; i < 3 - log10(loc.column); i++)
        out << ' ';
    out << loc.column << "] ";
    for (int i = 0; i < indentLevel; i++)
        out << "\t";
}

void DumpASTVisitor::visit(const LiteralExprASTNode& node) {
    printPrefix(node.getLocation());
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
    printPrefix(node.getLocation());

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
    printPrefix(node.getLocation());

    out << "UnaryExpr [" << unaryOpToString(node.getOperation()) << "]\n";

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}

void DumpASTVisitor::visit(const VariableExprASTNode& node) {
    printPrefix(node.getLocation());

    out << "VariableExpr: " << node.getName() << '\n';

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}

void DumpASTVisitor::visit(const ArrayExprASTNode& node) {
    printPrefix(node.getLocation());

    out << "ArrayExpr:\n";

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}

void DumpASTVisitor::visit(const CodeBlockASTNode& node) {
    printPrefix(node.getLocation());

    out << "CodeBlock:\n";

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}

void DumpASTVisitor::visit(const ProgramASTNode& node) {
    out << '\n';

    printPrefix(node.getLocation());

    out << "Program:\n";

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}

void DumpASTVisitor::visit(const FunctionExprASTNode& node) {
    printPrefix(node.getLocation());

    out << "Function:\n";

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}

void DumpASTVisitor::visit(const CallExprASTNode& node) {
    printPrefix(node.getLocation());

    out << "Call:\n";

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}

void DumpASTVisitor::visit(const OptionASTNode& node) {
    printPrefix(node.getLocation());

    out << "Options:\n";

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}

void DumpASTVisitor::visit(const LoopASTNode& node) {
    printPrefix(node.getLocation());

    out << "Loop:\n";

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}

void DumpASTVisitor::visit(const ForEachASTNode& node) {
    printPrefix(node.getLocation());

    out << "ForEach:\n";

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}

void DumpASTVisitor::visit(const ConditionalASTNode& node) {
    printPrefix(node.getLocation());

    out << "If/Else:\n";

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}

void DumpASTVisitor::visit(const ReturnASTNode& node) {
    printPrefix(node.getLocation());

    out << "Return:\n";

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}

void DumpASTVisitor::visit(const BreakASTNode& node) {
    printPrefix(node.getLocation());

    out << "Break\n";

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}

void DumpASTVisitor::visit(const ErrorASTNode& node) {
    printPrefix(node.getLocation());

    out << "Error: " << node.getMessage() << '\n';

    indentLevel++;
    ASTVisitor::visit(node);
    indentLevel--;
}
