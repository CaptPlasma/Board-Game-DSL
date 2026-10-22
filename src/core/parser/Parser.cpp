#include "core/parser/Parser.h"
#include "core/ast/ASTNode.h"
#include "TokenStream.h"

#include <stdexcept>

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
std::unique_ptr<LoopASTNode> parseWhileLoop(TokenStream& stream);
std::unique_ptr<ForEachASTNode> parseForEach(TokenStream& stream);
std::unique_ptr<BreakASTNode> parseBreak(TokenStream& stream);
std::unique_ptr<ReturnASTNode> parseReturn(TokenStream& stream);
std::unique_ptr<ExprASTNode> createIdLiteralNode(TokenStream& stream);
BinaryExprASTNode::Operation getBinaryOperationFromTokenType(TokenType tt);
std::unique_ptr<FunctionExprASTNode> parseFuncExpr(TokenStream& stream);
std::unique_ptr<ASTNode> parseOptionsStatement(TokenStream& stream);
std::unique_ptr<ArrayExprASTNode> parseArrayExpr(TokenStream& stream);

    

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
            return parseWhileLoop(stream);
        case TokenType::TOKEN_FOREACH:
            return parseForEach(stream);
        case TokenType::TOKEN_RETURN:
            return parseReturn(stream);
        case TokenType::TOKEN_BREAK:
            return parseBreak(stream);
        case TokenType::NEWLINE:
            stream.consume();
            break;
        case TokenType::OPTIONS:
            return parseOptionsStatement(stream);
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

/*
A while loop is in the form:
TOKEN_WHILE ExprStatement COLON
CodeBlock
*/
std::unique_ptr<LoopASTNode> parseWhileLoop(TokenStream& stream) {
    if (stream.isAtEnd()) throw std::runtime_error("Parser.cpp parseWhileLoop() called on empty stream");
    Location loc = stream.consume().location;

    std::unique_ptr<LoopASTNode> root = std::make_unique<LoopASTNode>(
        nullptr, nullptr, loc
    );

    root->setCondition(std::move(parseExprStatement(stream)));
    if (stream.isAtEnd() || stream.consume().type != TokenType::COLON) return nullptr; // TODO: Exception handling

    if (stream.consume().type != TokenType::NEWLINE) return nullptr; // TODO: add error

    root->setBody(std::move(parseCodeBlock(stream)));
    
    return root;
}

/*
A foreach loop is in the form:
TOKEN_FOREACH IDENTIFIER TOKEN_IN ExprStatement COLON
CodeBlock
*/
std::unique_ptr<ForEachASTNode> parseForEach(TokenStream& stream) {
    if (stream.isAtEnd()) throw std::runtime_error("Parser.cpp parseForEach() called on empty stream");
    Location loc = stream.consume().location;

    std::unique_ptr<ForEachASTNode> root = std::make_unique<ForEachASTNode>(
        nullptr, nullptr, nullptr, loc
    );

    if (stream.isAtEnd() || stream.peek().type != TokenType::IDENTIFIER) return nullptr; // TODO: Exception handling
    const Token& id = stream.consume();
    root->setVariable(std::make_unique<VariableExprASTNode>(id.text, id.location));

    if (stream.isAtEnd() || stream.consume().type != TokenType::TOKEN_IN) return nullptr; // TODO: Exception handling

    root->setIterable(parseExprStatement(stream));
    if (stream.isAtEnd() || stream.consume().type != TokenType::COLON) return nullptr; // TODO: Exception handling

    if (stream.consume().type != TokenType::NEWLINE) return nullptr; // TODO: add error

    root->setBody(std::move(parseCodeBlock(stream)));
    
    return root;
}

/*
A return statement is in the form:
TOKEN_RETURN (ExprStatement)
*/
std::unique_ptr<ReturnASTNode> parseReturn(TokenStream& stream) {
    if (stream.isAtEnd()) throw std::runtime_error("Parser.cpp parseReturn() called on empty stream");
    Location loc = stream.consume().location;

    if (stream.isAtEnd() || stream.peek().type == TokenType::NEWLINE) {
        return std::make_unique<ReturnASTNode>(nullptr, loc);
    }

    return std::make_unique<ReturnASTNode>(parseExprStatement(stream), loc);
}

/*
A break statement is in the form:
TOKEN_BREAK
*/
std::unique_ptr<BreakASTNode> parseBreak(TokenStream& stream) {
    if (stream.isAtEnd()) throw std::runtime_error("Parser.cpp parseBreak() called on empty stream");
    Location loc = stream.consume().location;

    return std::make_unique<BreakASTNode>(loc);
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
        case TokenType::TOKEN_NONE:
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
            root = parseParenthesesExprStatement(stream);
            break;
        
        case TokenType::LBRACE:
            root = parseArrayExpr(stream);
            break;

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
            case TokenType::TOKEN_NONE:
                placeLtRNodeByPrecedence(root, createIdLiteralNode(stream), 0, true);
                break;

            case TokenType::TOKEN_FUNC: {
                placeLtRNodeByPrecedence(root, parseFuncExpr(stream), 1, true);
                return root;
            }
            
            case TokenType::LPAREN:{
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

            case TokenType::LBRACE:
                placeLtRNodeByPrecedence(root, parseArrayExpr(stream), 0, true);
                break;

            case TokenType::RPAREN:
            case TokenType::RBRACK:
            case TokenType::RBRACE:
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
            std::unique_ptr<ExprASTNode> root = parseExprStatement(stream, true);
            root->setAsParenClauseRoot();
            if (stream.consume().type != getClosingTokenType(opening)) throw std::runtime_error("Parser.cpp parseParenthesesStatement encountered non-matching closing parentheses");
            return root;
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
    TokenType opening = stream.consume().type;
    TokenType closing;
    switch (opening) {
        case TokenType::LBRACE:
            closing = TokenType::RBRACE;
            break;
        case TokenType::LBRACK:
            closing = TokenType::RBRACK;
            break;
        case TokenType::LPAREN:
            closing = TokenType::RPAREN;
            break;
        default:
            throw std::runtime_error("parseParams called on non-opening parentheses token");
    }

    ignoreSpacing(stream);
    if (stream.peek().type == closing) {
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

    if (stream.consume().type == closing) return params;

    params.push_back(std::make_unique<ExprErrorASTNode>(
        "parameter ended with non-supported character - use ',' to seperate parameters and the matching closing parentheses to finish the list of parameters",
        loc
    ));

    return params;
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

std::unique_ptr<ASTNode> parseOptionsStatement(TokenStream& stream) {
    std::vector<std::unique_ptr<LiteralExprASTNode>> options;
    std::vector<std::unique_ptr<CodeBlockASTNode>> bodies;

    Location loc = stream.peek().location;

    if (stream.consume().type != TokenType::OPTIONS) throw std::runtime_error("parseOptionsStatement called on non-option token");

    std::unique_ptr<ExprASTNode> target = parseExprStatement(stream);
    if (stream.peek().type != TokenType::COMMA) return std::make_unique<ErrorASTNode>("expected comma", stream.consume().location);
    stream.consume();
    if (stream.peek().type != TokenType::TOKEN_STRING) return std::make_unique<ErrorASTNode>("expected prompt", stream.consume().location);
    std::unique_ptr<LiteralExprASTNode> prompt(dynamic_cast<LiteralExprASTNode*>(createIdLiteralNode(stream).release()));

    if (stream.peek().type != TokenType::COLON) return std::make_unique<ErrorASTNode>("expected colon", stream.consume().location);
    stream.consume();
    if (stream.peek().type != TokenType::NEWLINE) return std::make_unique<ErrorASTNode>("expected newline", stream.consume().location);
    stream.consume();
    if (stream.peek().type != TokenType::INDENT) return std::make_unique<ErrorASTNode>("expected indent", stream.consume().location);
    stream.consume();

    /** Start Code Generated by Opus 5.5 on 2026-10-16 */
     while (!stream.isAtEnd() && stream.peek().type != TokenType::DEDENT) {
    /** End Code Generated by Opus 5.5 on 2026-10-16 */
        if (stream.peek().type != TokenType::TOKEN_STRING) return std::make_unique<ErrorASTNode>("expected option name", stream.consume().location);
        options.push_back(std::unique_ptr<LiteralExprASTNode>(dynamic_cast<LiteralExprASTNode*>(createIdLiteralNode(stream).release())));

        if (stream.peek().type != TokenType::COLON) return std::make_unique<ErrorASTNode>("expected colon", stream.consume().location);
        stream.consume();
        if (stream.peek().type != TokenType::NEWLINE) return std::make_unique<ErrorASTNode>("expected newline", stream.consume().location);
        stream.consume();

        bodies.push_back(parseCodeBlock(stream));

        while(stream.peek().type == TokenType::NEWLINE) stream.consume();
    }

    /** Start Code Generated by Opus 5.5 on 2026-10-16 */
    if (stream.peek().type == TokenType::DEDENT) stream.consume();
    /** End Code Generated by Opus 5.5 on 2026-10-16 */

    return std::make_unique<OptionASTNode>(std::move(target), std::move(prompt), std::move(options), std::move(bodies), loc);
}

std::unique_ptr<ArrayExprASTNode> parseArrayExpr(TokenStream& stream) {
    Location loc = stream.peek().location;
    std::vector<std::unique_ptr<ExprASTNode>> members;
    parseParams(stream, members);
    return std::make_unique<ArrayExprASTNode>(std::move(members), loc);
}
