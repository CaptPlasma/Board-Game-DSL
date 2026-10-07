#include "core/parser/Parser.h"
#include "core/ast/ASTNode.h"
#include "TokenStream.h"
#include <queue>

#include <iostream>

std::unique_ptr<ASTNode> parseStatement(TokenStream& stream);
std::unique_ptr<ExprASTNode> parseExprStatement(TokenStream& stream, bool insideParentheses = false, bool singleExpr = false);
int getPrecedence(const ExprASTNode* np);
int binaryTokenTypeToPrecedence(TokenType tt);
const ExprASTNode* findLocationByPrecedence(const ExprASTNode* root, unsigned precedence);
void placeLtRNodeByPrecedence(std::unique_ptr<ExprASTNode>& root, std::unique_ptr<ExprASTNode> node, unsigned precedence, bool is_val_or_rtl);
std::unique_ptr<ExprASTNode> parseParenthesesExprStatement(TokenStream& stream);
std::vector<std::unique_ptr<ExprASTNode>>& parseParams(TokenStream& stream, std::vector<std::unique_ptr<ExprASTNode>>& params);
TokenType getClosingTokenType(TokenType tt);
void ignoreSpacing(TokenStream& stream);
std::unique_ptr<CodeBlockASTNode> parseCodeBlock(TokenStream& stream);
std::unique_ptr<ConditionalASTNode> parseConditionalStatement(TokenStream& stream);
std::unique_ptr<ExprASTNode> createIdLiteralNode(TokenStream& stream);
BinaryExprASTNode::Operation getBinaryOperationFromTokenType(TokenType tt);
std::unique_ptr<FunctionExprASTNode> parseFuncExpr(TokenStream& stream);

ASTNode::SourceLocation::SourceLocation(Location loc)
    : line(loc.line), column(loc.column) {}

std::unique_ptr<ProgramASTNode> Parser::parse(const std::vector<Token>& tokens) {
    TokenStream ts(tokens);

    std::vector<std::unique_ptr<ASTNode>> topLevelStatements;

    while(!ts.isAtEnd()) {
        std::unique_ptr<ASTNode> stmt = parseStatement(ts);
        if (stmt) {
            topLevelStatements.push_back(std::move(stmt));
        }
    }

    std::unique_ptr<ProgramASTNode> root = std::make_unique<ProgramASTNode>(std::move(topLevelStatements), Location(1, 1));

    return root;
}

std::unique_ptr<ASTNode> parseStatement(TokenStream& stream) {
    if (stream.isAtEnd()) throw std::runtime_error("Parser.cpp parseStatement() called on empty stream");

    switch (stream.peek().type) {
        // control flow cases
        case TokenType::TOKEN_IF:
            return parseConditionalStatement(stream);
        case TokenType::TOKEN_WHILE:
            // TODO
            return std::make_unique<ErrorASTNode>("'while' not implemented", stream.consume().location);
            break;
        case TokenType::TOKEN_FOREACH:
            // TODO
            return std::make_unique<ErrorASTNode>("'foreach' not implemented", stream.consume().location);
            break;
        case TokenType::TOKEN_RETURN:
            // TODO
            return std::make_unique<ErrorASTNode>("'return' not implemented", stream.consume().location);
            break;
        case TokenType::TOKEN_BREAK:
            // TODO
            return std::make_unique<ErrorASTNode>("'break' not implemented", stream.consume().location);
            break;
        case TokenType::NEWLINE:
            stream.consume();
            break;
        default:
            // expression case
            return parseExprStatement(stream);
    }

    return nullptr;
}

/*
A code block is in the form:
INDENT
    List of ASTNodes separated by newline
DEDENT
*/
std::unique_ptr<CodeBlockASTNode> parseCodeBlock(TokenStream& stream) {
    if (stream.isAtEnd()) throw std::runtime_error("Parser.cpp parseCodeBlock() called on empty stream");

    std::vector<std::unique_ptr<ASTNode>> body;
    
    if (stream.consume().type != TokenType::INDENT) {
        body.push_back(std::make_unique<ErrorASTNode>("expected indent", stream.peek().location));
    }

    Location loc = stream.peek().location;

    while (!stream.isAtEnd() && stream.peek().type != TokenType::DEDENT) {

        const Token* lineStart = &stream.peek();
        std::unique_ptr<ASTNode> line = parseStatement(stream);
        if (!stream.isAtEnd() && stream.peek().type == TokenType::NEWLINE) stream.consume();
        if (&stream.peek() == lineStart) {
            body.push_back(std::make_unique<ErrorASTNode>("error @ Parser.cpp line 116", stream.consume().location)); // todo
            return std::make_unique<CodeBlockASTNode>(std::move(body), loc);
        }

        if (line) body.push_back(std::move(line));

    }

    if (stream.peek().type == TokenType::DEDENT) stream.consume();

    return std::make_unique<CodeBlockASTNode>(std::move(body), loc);
}

/*
A conditional is in the form:
TOKEN_IF ExprStatement COLON
CodeBlock

(Optional)

TOKEN_ELSE COLON
CodeBlock
*/
std::unique_ptr<ConditionalASTNode> parseConditionalStatement(TokenStream& stream) {
    if (stream.isAtEnd()) throw std::runtime_error("Parser.cpp parseConditionalStatement() called on empty stream");
    Location loc = stream.consume().location;

    std::unique_ptr<ConditionalASTNode> root = std::make_unique<ConditionalASTNode>(
        nullptr, nullptr, nullptr, loc
    );

    root->setCondition(std::move(parseExprStatement(stream)));
    if (stream.isAtEnd() || stream.consume().type != TokenType::COLON) return nullptr; // TODO: Exception handling

    if (stream.consume().type != TokenType::NEWLINE) return nullptr; // TODO: add error

    root->setBody(std::move(parseCodeBlock(stream)));

    if (stream.isAtEnd() || stream.peek().type != TokenType::TOKEN_ELSE) {
        std::vector<std::unique_ptr<ASTNode>> vec;
        root->setAlternative(std::make_unique<CodeBlockASTNode>(std::move(vec), loc));
        return root;
    };
    stream.consume();
    if (stream.isAtEnd() || stream.consume().type != TokenType::COLON) return nullptr; // TODO: Exception handling
    if (stream.consume().type != TokenType::NEWLINE) return nullptr; // TODO: add error

    root->setAlternative(std::move(parseCodeBlock(stream)));
    
    return root;
}

/***
 * parses 1 whole expression group and returns the expression root
 * i.e. 1 + fn(2, 3) * (4 + 5)
 * insideParentheses toggles skipping newlines and indents (for multiline)
 * singleExpr toggle only parsing the first identifier, literal, unary operation, or parenthesized expression
 */
std::unique_ptr<ExprASTNode> parseExprStatement(TokenStream& stream, bool insideParentheses, bool singleExpr) {
    if (stream.isAtEnd()) throw std::runtime_error("Parser.cpp parseExprStatement() called on empty stream");

    std::unique_ptr<ExprASTNode> root = nullptr;

    // start of expression
    switch (stream.peek().type) {
        case TokenType::IDENTIFIER:
        case TokenType::TOKEN_NUMBER:
        case TokenType::TOKEN_STRING:
        case TokenType::TOKEN_BOOL:
            root = createIdLiteralNode(stream);
            break;
            
        case TokenType::TOKEN_FUNC: {
            return parseFuncExpr(stream);
        }

        case TokenType::OP_NOT:
        case TokenType::OP_PLUS:
        case TokenType::OP_MINUS: {
            UnaryExprASTNode::Operation op;
            switch (stream.peek().type) {
                case TokenType::OP_NOT: op = UnaryExprASTNode::Operation::Not; break;
                case TokenType::OP_PLUS: op = UnaryExprASTNode::Operation::Pos; break;
                case TokenType::OP_MINUS: op = UnaryExprASTNode::Operation::Neg; break;
            }
            Location loc = stream.consume().location;
            std::unique_ptr<ExprASTNode> child = parseExprStatement(stream, false, true);
            root = std::make_unique<UnaryExprASTNode>(
                op,
                std::move(child),
                loc
            );
            break;
        }
            
        case TokenType::KW_SET: {
            Location loc = stream.consume().location;

            std::unique_ptr<ExprASTNode> leftChild = parseExprStatement(stream);

            if (stream.consume().type != TokenType::KW_TO) return nullptr; // TODO: throw error

            root = std::make_unique<BinaryExprASTNode>(
                BinaryExprASTNode::Operation::Assign,
                std::move(leftChild),
                parseExprStatement(stream),
                loc);
            
            break;
        }

        case TokenType::LPAREN:
            return parseParenthesesExprStatement(stream);

        case TokenType::INDENT:
        case TokenType::DEDENT:
        case TokenType::NEWLINE:
            if (insideParentheses) ignoreSpacing(stream);
            else return std::make_unique<ExprErrorASTNode>("unexpected newline", stream.consume().location);

        default:
            return std::make_unique<ExprErrorASTNode>("unexpected token", stream.consume().location);
    }

    if (singleExpr) return root;

    while (!stream.isAtEnd()) {
        switch (stream.peek().type) {
            // only allowed when rightmost leaf is nullptr
            case TokenType::IDENTIFIER:
            case TokenType::TOKEN_NUMBER:
            case TokenType::TOKEN_STRING:
            case TokenType::TOKEN_BOOL:
                placeLtRNodeByPrecedence(root, createIdLiteralNode(stream), 0, true);
                break;

            case TokenType::TOKEN_FUNC: {
                placeLtRNodeByPrecedence(root, parseFuncExpr(stream), 1, true);
                return root;
            }
            
            case TokenType::LPAREN:{
                // TODO: find way to save node precedence to prevent rotations inside parenstmts once outside
                // i.e. (1+2)*3 should not become 1+(2*3)
                const ExprASTNode* np = findLocationByPrecedence(root.get(), 1);
                std::vector<std::unique_ptr<ExprASTNode>> params;
                Location loc = stream.peek().location;
                if (BinaryExprASTNode* n = dynamic_cast<BinaryExprASTNode*>(root.get())) {
                    if (n->getRight() != nullptr) { // is fn call
                        n->rotateRight(std::make_unique<CallExprASTNode>(nullptr, std::move(parseParams(stream, params)), loc));
                    }
                    else {
                        n->setRight(parseParenthesesExprStatement(stream));
                    }
                }
                else if (UnaryExprASTNode* n = dynamic_cast<UnaryExprASTNode*>(root.get())) {
                    if (n->getChild() != nullptr) { // is fn call
                        n->rotateChild(std::make_unique<CallExprASTNode>(nullptr, std::move(parseParams(stream, params)), loc));
                    }
                    else {
                        n->setChild(parseParenthesesExprStatement(stream));
                    }
                }
                else {
                    root = std::make_unique<CallExprASTNode>(std::move(root), std::move(parseParams(stream, params)), loc);
                }
                break;
            }
            
            case TokenType::LBRACK: {
                Location loc = stream.peek().location;
                const ExprASTNode* np = findLocationByPrecedence(root.get(), 1);
                if (np == nullptr) {
                    root = std::make_unique<BinaryExprASTNode>(
                        BinaryExprASTNode::Operation::Index,
                        std::move(root),
                        parseParenthesesExprStatement(stream),
                        loc);
                }
                else if (BinaryExprASTNode* n = dynamic_cast<BinaryExprASTNode*>(root.get())) {
                    n->rotateRight(std::make_unique<BinaryExprASTNode>(
                        BinaryExprASTNode::Operation::Index,
                        std::unique_ptr<ExprASTNode>(nullptr),
                        parseParenthesesExprStatement(stream),
                        loc));
                }
                else if (UnaryExprASTNode* n = dynamic_cast<UnaryExprASTNode*>(root.get())) {
                    n->setChild(createIdLiteralNode(stream));
                }
                else {
                    return nullptr; // TODO: throw error
                }
                break;
            }
            case TokenType::RPAREN:
            case TokenType::RBRACK:
                if (insideParentheses) return root;
                return std::make_unique<ExprErrorASTNode>("unexpected closing parentheses", stream.consume().location);

            case TokenType::OP_NOT: {
                Location loc = stream.peek().location;
                int precedence = binaryTokenTypeToPrecedence(stream.peek().type);
                placeLtRNodeByPrecedence(root, std::make_unique<UnaryExprASTNode>(UnaryExprASTNode::Operation::Not, nullptr, loc), precedence, true);
                break;
            }

            case TokenType::OP_MUL:
            case TokenType::OP_DIV:
            case TokenType::OP_MOD:
            case TokenType::OP_PLUS:
            case TokenType::OP_MINUS: // TODO: add case where it is unary (i.e. a + -b)
            case TokenType::OP_EQUALS:
            case TokenType::OP_NOT_EQUALS:
            case TokenType::OP_LESS:
            case TokenType::OP_LESS_EQUALS:
            case TokenType::OP_GREATER:
            case TokenType::OP_GREATER_EQUALS:
            case TokenType::OP_AND:
            case TokenType::OP_OR:
            case TokenType::KW_ASSIGN:
            case TokenType::DOT: {
                Location loc = stream.peek().location;
                int precedence = binaryTokenTypeToPrecedence(stream.peek().type);
                placeLtRNodeByPrecedence(root, std::make_unique<BinaryExprASTNode>(getBinaryOperationFromTokenType(stream.consume().type), nullptr, nullptr, loc), precedence, false);
                break;
            }

            // expression terminators
            case TokenType::NEWLINE:
            case TokenType::COMMA:
            case TokenType::COLON: {
                return root;
            }

            default:
                throw std::runtime_error("Parser.cpp parseExprStatement encountered an unsupported token");
        }
    }
    return root;
}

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

/***
 * Do not use for function calls. Allows for only one expression statement.
 * Multi-line parenthesized expressions are supported.
 * Returns the expression statement inside the parentheses and removes both the opening and closing parentheses
 * Throws error if incorrect opening or closing parentheses is encountered.
 */
std::unique_ptr<ExprASTNode> parseParenthesesExprStatement(TokenStream& stream) {
    TokenType opening = stream.consume().type;
    ignoreSpacing(stream);
    switch (opening) {
        case TokenType::LBRACE:
            throw std::runtime_error("Parser.cpp parseParenthesesExprStatement() called on unsupported opening parentheses '{'");
        case TokenType::LBRACK:
        case TokenType::LPAREN: {
            std::unique_ptr<ExprASTNode> index = parseExprStatement(stream, true);
            index->setAsParenClauseRoot();
            if (stream.consume().type != getClosingTokenType(opening)) throw std::runtime_error("Parser.cpp parseParenthesesStatement encountered non-matching closing parentheses");
            return index;
        }
    }
    throw std::runtime_error("Parser.cpp parseParenthesesExprStatement() called on unsupported opening parentheses");
}

/***
 * Returns the comma-seperated expression statements inside the parentheses as a vector.
 * Multi-line parenthesized expressions are supported.
 * Throws error if incorrect closing parentheses is encountered.
 */
std::vector<std::unique_ptr<ExprASTNode>>& parseParams(TokenStream& stream, std::vector<std::unique_ptr<ExprASTNode>>& params) {
    if (stream.consume().type != TokenType::LPAREN) throw std::runtime_error("Parser.cpp parseParams() called on unsupported opening parentheses");
    ignoreSpacing(stream);
    if (stream.peek().type == TokenType::RPAREN) {
        stream.consume();
        return params;
    }
    params.push_back(parseExprStatement(stream, true));
    ignoreSpacing(stream);
    while (stream.peek().type == TokenType::COMMA) {
        stream.consume();
        ignoreSpacing(stream);
        params.push_back(parseExprStatement(stream, true));
        ignoreSpacing(stream);
    }

    Location loc = stream.peek().location;

    if (stream.consume().type == TokenType::RPAREN) return params;

    params.push_back(std::make_unique<ExprErrorASTNode>(
        "parameter ended with non-supported character - use ',' to seperate parameters and ')' to finish the list of parameters",
        loc
    ));

    return params;
}

TokenType getClosingTokenType(TokenType tt) {
    switch (tt) {
        case TokenType::LBRACE:
            return TokenType::RBRACE;
        case TokenType::LBRACK:
            return TokenType::RBRACK;
        case TokenType::LPAREN:
            return TokenType::RPAREN;
    }
    throw std::runtime_error("Parser.cpp getClosingToken() called on unsupported token type");
}

void ignoreSpacing(TokenStream& stream) {
    while (stream.peek().type == TokenType::NEWLINE
        || stream.peek().type == TokenType::INDENT
        || stream.peek().type == TokenType::DEDENT) {
        stream.consume();
    }
}

std::unique_ptr<ExprASTNode> createIdLiteralNode(TokenStream& stream) {
    std::string_view text = stream.peek().text;
    switch (stream.peek().type) {
        case TokenType::IDENTIFIER:
            return std::make_unique<VariableExprASTNode>(text, stream.consume().location);
        case TokenType::TOKEN_NUMBER:
            return std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Number, text, stream.consume().location);
        case TokenType::TOKEN_STRING:
            if (stream.peek().text.front() == '\"' && stream.peek().text.back() == '\"') {
                text = std::string_view(text.substr(1, text.length() - 2));
                return std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::String, text, stream.consume().location);
            }
            else {
                throw std::runtime_error("Parser.cpp createIdLiteralNode() called on string token without opening and closing dquotes");
            }
        case TokenType::TOKEN_BOOL:
            return std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Boolean, text, stream.consume().location);
    }
    throw std::runtime_error("Parser.cpp createIdLiteralNode() called on unsupported token type");
}

BinaryExprASTNode::Operation getBinaryOperationFromTokenType(TokenType tt) {
    switch (tt) {
        case TokenType::OP_MUL:
            return BinaryExprASTNode::Operation::Mul;
        case TokenType::OP_DIV:
            return BinaryExprASTNode::Operation::Div;
        case TokenType::OP_MOD:
            return BinaryExprASTNode::Operation::Mod;
        case TokenType::OP_PLUS:
            return BinaryExprASTNode::Operation::Add;
        case TokenType::OP_MINUS:
            return BinaryExprASTNode::Operation::Sub;
        case TokenType::OP_EQUALS:
            return BinaryExprASTNode::Operation::EQ;
        case TokenType::OP_NOT_EQUALS:
            return BinaryExprASTNode::Operation::DNE;
        case TokenType::OP_LESS:
            return BinaryExprASTNode::Operation::LT;
        case TokenType::OP_LESS_EQUALS:
            return BinaryExprASTNode::Operation::LTE;
        case TokenType::OP_GREATER:
            return BinaryExprASTNode::Operation::GT;
        case TokenType::OP_GREATER_EQUALS:
            return BinaryExprASTNode::Operation::GTE;
        case TokenType::OP_AND:
            return BinaryExprASTNode::Operation::And;
        case TokenType::OP_OR:
            return BinaryExprASTNode::Operation::Or;
        case TokenType::KW_ASSIGN:
            return BinaryExprASTNode::Operation::Assign;
        case TokenType::DOT:
            return BinaryExprASTNode::Operation::Field;
    }
    throw std::runtime_error("Parser.cpp getBinaryOperationFromTokenType() called on unsupported token type");
}

/***
 * takes a func(): and consumes all of its tokens, returning a func node ptr
 */
std::unique_ptr<FunctionExprASTNode> parseFuncExpr(TokenStream& stream) {
    Location loc = stream.consume().location;
    std::vector<std::unique_ptr<ExprASTNode>> params;
    parseParams(stream, params);
    if (stream.consume().type != TokenType::COLON) return std::make_unique<FuncErrorASTNode>("function definition must have ':' immediately following parameters list", loc);
    if (stream.consume().type != TokenType::NEWLINE) return std::make_unique<FuncErrorASTNode>("function definition must begin on a newline after ':'", loc);
    return std::make_unique<FunctionExprASTNode>(std::move(params), parseCodeBlock(stream), loc);
}
