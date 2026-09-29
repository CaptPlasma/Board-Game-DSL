#include "parser/parser.h"
#include "ast/ASTNode.h"
#include "TokenStream.h"
#include <queue>

std::unique_ptr<ASTNode> parseStatement(TokenStream& stream);
std::unique_ptr<CodeBlockASTNode> parseCodeBlock(TokenStream& stream);
std::unique_ptr<ConditionalASTNode> parseConditionalStatement(TokenStream& stream);
std::unique_ptr<ExprASTNode> parseExprStatement(TokenStream& stream);
std::unique_ptr<ExprASTNode> createIdLiteralNode(TokenStream& stream);

ASTNode::SourceLocation::SourceLocation(Location loc)
    : line(loc.line), column(loc.column) {}

std::unique_ptr<ASTNode> Parser::parse(const std::vector<Token>& tokens) {
    if (tokens.empty()) return nullptr;

    TokenStream ts(tokens);

    std::vector<std::unique_ptr<ASTNode>> topLevelStatements;

    while(!ts.isAtEnd()) {
        std::unique_ptr<ASTNode> stmt = parseStatement(ts);
        if (stmt) {
            topLevelStatements.push_back(std::move(stmt));
        }
    }

    std::unique_ptr<ProgramASTNode> root = std::make_unique<ProgramASTNode>(topLevelStatements);

    return root;
}

std::unique_ptr<ASTNode> parseStatement(TokenStream& stream) {
    if (stream.isAtEnd()) return nullptr;

    switch (stream.peek().type) {
        // control flow cases
        case TokenType::TOKEN_IF:
            return parseConditionalStatement(stream);
            // Handle conditional

            // Handle body

            // Handle else


        //     // TODO
        //     break;
        // case TokenType::TOKEN_ELSE:
        //     // TODO
        //     break;
        case TokenType::TOKEN_WHILE:
            // TODO
            break;
        case TokenType::TOKEN_FOREACH:
            // TODO
            break;
        case TokenType::TOKEN_RETURN:
            // TODO
            break;
        case TokenType::TOKEN_BREAK:
            // TODO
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
    if (stream.isAtEnd()) return nullptr;
    if (stream.consume().type != TokenType::INDENT) return nullptr; // TODO: Exception handling

    std::vector<std::unique_ptr<ASTNode>> body;

    while (!stream.isAtEnd() && stream.peek().type != TokenType::DEDENT) {
        std::unique_ptr<ASTNode> line = parseStatement(stream);
        if (!stream.isAtEnd() || stream.consume().type != TokenType::NEWLINE) return nullptr; // TODO: Exception handling
        if (!line) break;

        body.push_back(std::move(line));
    }

    if (stream.isAtEnd() || stream.consume().type != TokenType::DEDENT) // TODO: Exception handling

    return std::make_unique<CodeBlockASTNode>(std::move(body));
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
    if (stream.isAtEnd()) return nullptr;
    stream.consume();

    std::unique_ptr<ConditionalASTNode> root = std::make_unique<ConditionalASTNode>(
        nullptr, nullptr, nullptr
    );

    root->setCondition(std::move(parseExprStatement(stream)));
    if (stream.isAtEnd() || stream.consume().type != TokenType::COLON) return nullptr; // TODO: Exception handling

    root->setBody(std::move(parseCodeBlock(stream)));

    if (stream.isAtEnd() || stream.consume().type != TokenType::TOKEN_ELSE) return root;
    if (stream.isAtEnd() || stream.consume().type != TokenType::COLON) return nullptr; // TODO: Exception handling

    root->setAlternative(std::move(parseCodeBlock(stream)));

    return root;
}

/***
 * parses 1 whole expression group and returns the expression root
 * i.e. 1 + fn(2, 3) * (4 + 5)
 */
std::unique_ptr<ExprASTNode> parseExprStatement(TokenStream& stream) {
    if (stream.isAtEnd()) return nullptr;

    std::unique_ptr<ExprASTNode> root = nullptr;

    // start of expression
    switch (stream.peek().type) {
        case TokenType::IDENTIFIER:
        case TokenType::TOKEN_NUMBER:
        case TokenType::TOKEN_STRING:
        case TokenType::TOKEN_BOOL:
            root = createIdLiteralNode(stream);
            break;

        case TokenType::OP_NOT:
        case TokenType::OP_NEG:
            return nullptr; // TODO: parseUnaryExprStatement
            break;
            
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
            return nullptr; // TODO: parseParenthesesExprStatement
            break;

        default:
            return nullptr; // TODO: throw error
    }

    const ExprASTNode* rightLeaf = root.get();
    while (!stream.isAtEnd()) {
        switch (stream.peek().type) {
            // only allowed when rightmost leaf is nullptr
            case TokenType::IDENTIFIER:
            case TokenType::TOKEN_NUMBER:
            case TokenType::TOKEN_STRING:
            case TokenType::TOKEN_BOOL:
                if (BinaryExprASTNode* n = dynamic_cast<BinaryExprASTNode*>(root.get())) {
                    n->setRight(createIdLiteralNode(stream));
                }
                else {
                    return nullptr; // TODO: throw error
                }
                break;
            
            case TokenType::LPAREN:
                break;
            case TokenType::LBRACK:
                break;
            case TokenType::OP_NOT:
            case TokenType::OP_NEG:
            case TokenType::OP_POS:
                break;
            case TokenType::OP_MUL:
            case TokenType::OP_DIV:
            case TokenType::OP_MOD:
                break;
            case TokenType::OP_PLUS:
            case TokenType::OP_MINUS:
                break;
            case TokenType::OP_EQUALS:
            case TokenType::OP_NOT_EQUALS:
            case TokenType::OP_LESS:
            case TokenType::OP_LESS_EQUALS:
            case TokenType::OP_GREATER:
            case TokenType::OP_GREATER_EQUALS:
                break;
            case TokenType::OP_AND:
                break;
            case TokenType::OP_OR:
                break;
            case TokenType::KW_ASSIGN:
                break;

            default:
                return nullptr; // TODO: add error
        }
    }

    return nullptr;
}

std::unique_ptr<ExprASTNode> createIdLiteralNode(TokenStream& stream) {
    std::string_view text = stream.peek().text;
    switch (stream.peek().type) {
        case TokenType::IDENTIFIER:
            return std::make_unique<VariableExprASTNode>(text, stream.consume().location);
        case TokenType::TOKEN_NUMBER:
            return std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Number, text, stream.consume().location);
        case TokenType::TOKEN_STRING:
            return std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::String, text, stream.consume().location);
        case TokenType::TOKEN_BOOL:
            return std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Boolean, text, stream.consume().location);
    }
    return nullptr; // throw error
}
