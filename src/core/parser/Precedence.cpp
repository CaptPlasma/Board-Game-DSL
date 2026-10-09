#include "core/parser/Parser.h"
#include "core/ast/ASTNode.h"
#include "TokenStream.h"

#include <stdexcept>

/***
 * Get operator precedence based on ExprASTNode np
 * see documentation for precedence table
 * returns -1 if given nullptr
 */
int getPrecedence(const ExprASTNode* np) {
    if (np == nullptr) {
        return 0;
    }
    else if (const LiteralExprASTNode* _ = dynamic_cast<const LiteralExprASTNode*>(np)) {
        return 0;
    }
    else if (const VariableExprASTNode* _ = dynamic_cast<const VariableExprASTNode*>(np)) {
        return 0;
    }
    else if (const CallExprASTNode* _ = dynamic_cast<const CallExprASTNode*>(np)) {
        return 1;
    }
    else if (const UnaryExprASTNode* n = dynamic_cast<const UnaryExprASTNode*>(np)) {
        return 2;
    }
    else if (const BinaryExprASTNode* n = dynamic_cast<const BinaryExprASTNode*>(np)) {
        switch (n->getOperation()) {
            case BinaryExprASTNode::Operation::Index:
            case BinaryExprASTNode::Operation::Field:
                return 1;
            case BinaryExprASTNode::Operation::Mul:
            case BinaryExprASTNode::Operation::Div:
            case BinaryExprASTNode::Operation::Mod:
                return 3;
            case BinaryExprASTNode::Operation::Add:
            case BinaryExprASTNode::Operation::Sub:
                return 4;
            case BinaryExprASTNode::Operation::EQ:
            case BinaryExprASTNode::Operation::DNE:
            case BinaryExprASTNode::Operation::LT:
            case BinaryExprASTNode::Operation::GT:
            case BinaryExprASTNode::Operation::LTE:
            case BinaryExprASTNode::Operation::GTE:
                return 5;
            case BinaryExprASTNode::Operation::And:
                return 6;
            case BinaryExprASTNode::Operation::Or:
                return 7;
            case BinaryExprASTNode::Operation::Assign:
                return 8;
        }
        throw std::runtime_error("Parser.cpp getPrecedence() called on BinaryExprASTNode with unsupported operation");
    }
    throw std::runtime_error("Parser.cpp getPrecedence() called on ExprASTNode of unsupported type");
}

/***
 * Get operator precedence based on TokenType tt
 * see documentation for precedence table
 */
int binaryTokenTypeToPrecedence(TokenType tt) {
    switch (tt) {
        case TokenType::DOT:
            return 1;
        case TokenType::OP_MUL:
        case TokenType::OP_DIV:
        case TokenType::OP_MOD:
            return 3;

        case TokenType::OP_PLUS:
        case TokenType::OP_MINUS:
            return 4;

        case TokenType::OP_EQUALS:
        case TokenType::OP_NOT_EQUALS:
        case TokenType::OP_LESS:
        case TokenType::OP_LESS_EQUALS:
        case TokenType::OP_GREATER:
        case TokenType::OP_GREATER_EQUALS:
            return 5;

        case TokenType::OP_AND:
            return 6;

        case TokenType::OP_OR:
            return 7;

        case TokenType::KW_ASSIGN:
            return 8;
    }
    throw std::runtime_error("Parser.cpp binaryTokenTypeToPrecedence() called on unsupported token");
}

/***
 * precond: root is root of expression statement
 * Return the rightmost child node that is a parent of a node with higher (lesser) precedence
 * Returns nullptr if root is of higher precedence
 */
const ExprASTNode* findLocationByPrecedence(const ExprASTNode* root, unsigned precedence) {
    if (root == nullptr) throw std::runtime_error("Parser.cpp findLocationByPrecedence() called on nullptr");
    const ExprASTNode* parent = nullptr;
    while (precedence < getPrecedence(root)) {
        if (root->isParenClauseRoot()) {
            break;
        }
        else if (const UnaryExprASTNode* n = dynamic_cast<const UnaryExprASTNode*>(root)) {
            parent = root;
            root = n->getChild();
        }
        else if (const BinaryExprASTNode* n = dynamic_cast<const BinaryExprASTNode*>(root)) {
            parent = root;
            root = n->getRight();
        }
        else break;
    }
    return parent;
}

void placeLtRNodeByPrecedence(std::unique_ptr<ExprASTNode>& root, std::unique_ptr<ExprASTNode> node, unsigned precedence, bool is_val_or_rtl) {
    if (root == nullptr) {
        if (is_val_or_rtl) root = std::move(node);
        else if (const UnaryExprASTNode* _ = dynamic_cast<const UnaryExprASTNode*>(node.get())) root = std::move(node);
        else if (BinaryExprASTNode* n = dynamic_cast<BinaryExprASTNode*>(node.get())) {
            n->setLeft(std::make_unique<ExprErrorASTNode>("Expression started with invalid token", node->getLocation()));
            root = std::move(node);
        }
        else root = std::make_unique<ExprErrorASTNode>("Expression started with invalid token", node->getLocation());
        return;
    }

    ExprASTNode* np = const_cast<ExprASTNode*>(findLocationByPrecedence(root.get(), precedence));
    
    if (np == nullptr && !is_val_or_rtl) {
        if (BinaryExprASTNode* n = dynamic_cast<BinaryExprASTNode*>(node.get())) {
            n->setLeft(std::move(root));
            root = std::move(node);
            return;
        }
        throw std::runtime_error("Parser.cpp placeLtRNodeByPrecedence attempting to rotate root node when processing non-binary node");
    }
    
    if (BinaryExprASTNode* n = dynamic_cast<BinaryExprASTNode*>(np)) {
        if (is_val_or_rtl) {
            if (n->getRight() != nullptr) throw std::runtime_error("Parser.cpp placeLtrNodeByPrecedence found unexpected node");
            n->setRight(std::move(node));
        }
        else {
            if (n->getRight() == nullptr) throw std::runtime_error("Parser.cpp placeLtrNodeByPrecedence expected node but no node exists");
            else if (BinaryExprASTNode* raw_bp = dynamic_cast<BinaryExprASTNode*>(node.get())) {
                node.release();
                std::unique_ptr<BinaryExprASTNode> bp(raw_bp);
                n->rotateRight(std::move(bp));
            }
            else if (CallExprASTNode* raw_cp = dynamic_cast<CallExprASTNode*>(node.get())) {
                node.release();
                std::unique_ptr<CallExprASTNode> cp(raw_cp);
                n->rotateRight(std::move(cp));
            }
            else throw std::runtime_error("Parser.cpp placeLtrNodeByPrecedence got non-value and non-rtl node that is neither binary expr nor call expr");
        }
    }
    else if (UnaryExprASTNode* n = dynamic_cast<UnaryExprASTNode*>(np)) {
        if (is_val_or_rtl) {
            if (n->getChild() != nullptr) throw std::runtime_error("Parser.cpp placeLtrNodeByPrecedence found unexpected node");
            n->setChild(std::move(node));
        }
        if (!is_val_or_rtl) {
            if (n->getChild() == nullptr) throw std::runtime_error("Parser.cpp placeLtrNodeByPrecedence expected node but no node exists");
            else if (BinaryExprASTNode* raw_bp = dynamic_cast<BinaryExprASTNode*>(node.get())) {
                node.release();
                std::unique_ptr<BinaryExprASTNode> bp(raw_bp);
                n->rotateChild(std::move(bp));
            }
            else if (CallExprASTNode* raw_cp = dynamic_cast<CallExprASTNode*>(node.get())) {
                node.release();
                std::unique_ptr<CallExprASTNode> cp(raw_cp);
                n->rotateChild(std::move(cp));
            }
            else throw std::runtime_error("Parser.cpp placeLtrNodeByPrecedence got non-value and non-rtl node that is neither binary expr nor call expr");
        }
        n->setChild(std::move(node));
    }
    else {
        throw std::runtime_error("Parser.cpp placeLtRNodeByPrecedence found lower precedence expression that is non-binary and non-unary");
    }
}
