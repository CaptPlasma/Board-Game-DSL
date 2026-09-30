#include "Tester.hpp"
#include "parser/Parser.h"

const std::string TEST_CATEGORY = "Parser";

void run_parser_tests() {
    Tester& tester = Tester::instance();
    
    {   // single literals + identifier
        std::vector<std::unique_ptr<ASTNode>> vec;

        vec.push_back(std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Number, "1", Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({Token(TokenType::TOKEN_NUMBER, "1", {1, 1}), Token(TokenType::TOKEN_EOF, "", {1, 2})}),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
            "single number literal"
        );
        vec.clear();

        vec.push_back(std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::String, "a", Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({Token(TokenType::TOKEN_STRING, "a", {1, 1}), Token(TokenType::TOKEN_EOF, "", {1, 2})}),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
            "single string literal"
        );
        vec.clear();

        vec.push_back(std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Boolean, "True", Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({Token(TokenType::TOKEN_BOOL, "True", {1, 1}), Token(TokenType::TOKEN_EOF, "", {1, 2})}),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
            "single boolean literal"
        );
        vec.clear();

        vec.push_back(std::make_unique<VariableExprASTNode>("i", Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({Token(TokenType::IDENTIFIER, "i", {1, 1}), Token(TokenType::TOKEN_EOF, "", {1, 2})}),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
            "single identifier"
        );
        vec.clear();
    }

    {   // unary operators - 1 deep
        std::vector<std::unique_ptr<ASTNode>> vec;

        vec.push_back(std::make_unique<UnaryExprASTNode>(
            UnaryExprASTNode::Operation::Pos,
                std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Number, "1", Location(1, 2)),
            Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({Token(TokenType::OP_PLUS, "+", {1, 1}), Token(TokenType::TOKEN_NUMBER, "1", {1, 2}), Token(TokenType::TOKEN_EOF, "", {1, 3})}),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
            "positive operator"
        );
        vec.clear();

        vec.push_back(std::make_unique<UnaryExprASTNode>(
            UnaryExprASTNode::Operation::Neg,
                std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Number, "1", Location(1, 2)),
            Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({Token(TokenType::OP_MINUS, "-", {1, 1}), Token(TokenType::TOKEN_NUMBER, "1", {1, 2}), Token(TokenType::TOKEN_EOF, "", {1, 3})}),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
            "positive operator"
        );
        vec.clear();

        vec.push_back(std::make_unique<UnaryExprASTNode>(
            UnaryExprASTNode::Operation::Not,
                std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Boolean, "True", Location(1, 2)),
            Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({Token(TokenType::OP_NOT, "!", {1, 1}), Token(TokenType::TOKEN_BOOL, "True", {1, 2}), Token(TokenType::TOKEN_EOF, "", {1, 3})}),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
            "positive operator"
        );
        vec.clear();
    }
}
