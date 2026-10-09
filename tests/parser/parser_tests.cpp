#include "Tester.hpp"
#include "core/parser/Parser.h"

const std::string TEST_CATEGORY = "Parser";

void run_parser_tests() {
    Tester& tester = Tester::instance();

    {   // empty file test
        std::vector<std::unique_ptr<ASTNode>> vec;
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({Token(TokenType::TOKEN_EOF, "", {1, 1})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "empty code file"
        );
    }
    
    {   // single literals + identifier
        std::vector<std::unique_ptr<ASTNode>> vec;

        vec.push_back(std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Number, "1", Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({Token(TokenType::TOKEN_NUMBER, "1", {1, 1}), Token(TokenType::TOKEN_EOF, "", {1, 2})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "single number literal"
        );
        vec.clear();

        vec.push_back(std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::String, "a", Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({Token(TokenType::TOKEN_STRING, "\"a\"", {1, 1}), Token(TokenType::TOKEN_EOF, "", {1, 2})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "single string literal"
        );
        vec.clear();

        vec.push_back(std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Boolean, "True", Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({Token(TokenType::TOKEN_BOOL, "True", {1, 1}), Token(TokenType::TOKEN_EOF, "", {1, 2})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "single boolean literal"
        );
        vec.clear();

        vec.push_back(std::make_unique<VariableExprASTNode>("i", Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({Token(TokenType::IDENTIFIER, "i", {1, 1}), Token(TokenType::TOKEN_EOF, "", {1, 2})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "single identifier"
        );
        vec.clear();
    }

    {   // unary operators - 1 deep
        std::vector<std::unique_ptr<ASTNode>> vec;

        vec.push_back(std::make_unique<UnaryExprASTNode>(
            UnaryExprASTNode::Operation::Pos,
                std::make_unique<VariableExprASTNode>("a", Location(1, 2)),
            Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({Token(TokenType::OP_PLUS, "+", {1, 1}), Token(TokenType::IDENTIFIER, "a", {1, 2}), Token(TokenType::TOKEN_EOF, "", {1, 3})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "+a"
        );
        vec.clear();

        vec.push_back(std::make_unique<UnaryExprASTNode>(
            UnaryExprASTNode::Operation::Neg,
                std::make_unique<VariableExprASTNode>("a", Location(1, 2)),
            Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({Token(TokenType::OP_MINUS, "-", {1, 1}), Token(TokenType::IDENTIFIER, "a", {1, 2}), Token(TokenType::TOKEN_EOF, "", {1, 3})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "-a"
        );
        vec.clear();

        vec.push_back(std::make_unique<UnaryExprASTNode>(
            UnaryExprASTNode::Operation::Not,
                std::make_unique<VariableExprASTNode>("a", Location(1, 2)),
            Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({Token(TokenType::OP_NOT, "!", {1, 1}), Token(TokenType::IDENTIFIER, "a", {1, 2}), Token(TokenType::TOKEN_EOF, "", {1, 3})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "!a"
        );
        vec.clear();
    }

    {   // binary operators - 1 deep
        std::vector<std::unique_ptr<ASTNode>> vec;

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::Add, 
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::make_unique<VariableExprASTNode>("b", Location(1, 5)),
            Location(1, 3)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::IDENTIFIER, "a", {1, 1}),
                Token(TokenType::OP_PLUS, "+", {1, 3}),
                Token(TokenType::IDENTIFIER, "b", {1, 5}),
                Token(TokenType::TOKEN_EOF, "", {1, 6})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "a + b"
        );
        vec.clear();

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::Sub, 
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::make_unique<VariableExprASTNode>("b", Location(1, 5)),
            Location(1, 3)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::IDENTIFIER, "a", {1, 1}),
                Token(TokenType::OP_MINUS, "-", {1, 3}),
                Token(TokenType::IDENTIFIER, "b", {1, 5}),
                Token(TokenType::TOKEN_EOF, "", {1, 6})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "a - b"
        );
        vec.clear();

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::Mul, 
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::make_unique<VariableExprASTNode>("b", Location(1, 5)),
            Location(1, 3)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::IDENTIFIER, "a", {1, 1}),
                Token(TokenType::OP_MUL, "*", {1, 3}),
                Token(TokenType::IDENTIFIER, "b", {1, 5}),
                Token(TokenType::TOKEN_EOF, "", {1, 6})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "a * b"
        );
        vec.clear();

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::Div, 
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::make_unique<VariableExprASTNode>("b", Location(1, 5)),
            Location(1, 3)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::IDENTIFIER, "a", {1, 1}),
                Token(TokenType::OP_DIV, "/", {1, 3}),
                Token(TokenType::IDENTIFIER, "b", {1, 5}),
                Token(TokenType::TOKEN_EOF, "", {1, 6})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "a / b"
        );
        vec.clear();

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::Mod, 
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::make_unique<VariableExprASTNode>("b", Location(1, 5)),
            Location(1, 3)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::IDENTIFIER, "a", {1, 1}),
                Token(TokenType::OP_MOD, "%", {1, 3}),
                Token(TokenType::IDENTIFIER, "b", {1, 5}),
                Token(TokenType::TOKEN_EOF, "", {1, 6})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "a % b"
        );

        vec.clear();vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::Assign, 
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::make_unique<VariableExprASTNode>("b", Location(1, 5)),
            Location(1, 3)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::IDENTIFIER, "a", {1, 1}),
                Token(TokenType::KW_ASSIGN, "=", {1, 3}),
                Token(TokenType::IDENTIFIER, "b", {1, 5}),
                Token(TokenType::TOKEN_EOF, "", {1, 6})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "a = b"
        );
        vec.clear();

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::EQ, 
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::make_unique<VariableExprASTNode>("b", Location(1, 6)),
            Location(1, 3)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::IDENTIFIER, "a", {1, 1}),
                Token(TokenType::OP_EQUALS, "==", {1, 3}),
                Token(TokenType::IDENTIFIER, "b", {1, 6}),
                Token(TokenType::TOKEN_EOF, "", {1, 7})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "a == b"
        );

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::DNE, 
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::make_unique<VariableExprASTNode>("b", Location(1, 6)),
            Location(1, 3)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::IDENTIFIER, "a", {1, 1}),
                Token(TokenType::OP_NOT_EQUALS, "!=", {1, 3}),
                Token(TokenType::IDENTIFIER, "b", {1, 6}),
                Token(TokenType::TOKEN_EOF, "", {1, 7})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "a != b"
        );

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::GT, 
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::make_unique<VariableExprASTNode>("b", Location(1, 5)),
            Location(1, 3)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::IDENTIFIER, "a", {1, 1}),
                Token(TokenType::OP_GREATER, ">", {1, 3}),
                Token(TokenType::IDENTIFIER, "b", {1, 5}),
                Token(TokenType::TOKEN_EOF, "", {1, 6})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "a > b"
        );

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::LT, 
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::make_unique<VariableExprASTNode>("b", Location(1, 5)),
            Location(1, 3)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::IDENTIFIER, "a", {1, 1}),
                Token(TokenType::OP_LESS, "<", {1, 3}),
                Token(TokenType::IDENTIFIER, "b", {1, 5}),
                Token(TokenType::TOKEN_EOF, "", {1, 6})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "a < b"
        );

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::GTE, 
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::make_unique<VariableExprASTNode>("b", Location(1, 6)),
            Location(1, 3)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::IDENTIFIER, "a", {1, 1}),
                Token(TokenType::OP_GREATER_EQUALS, ">=", {1, 3}),
                Token(TokenType::IDENTIFIER, "b", {1, 6}),
                Token(TokenType::TOKEN_EOF, "", {1, 7})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "a >= b"
        );

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::LTE, 
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::make_unique<VariableExprASTNode>("b", Location(1, 6)),
            Location(1, 3)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::IDENTIFIER, "a", {1, 1}),
                Token(TokenType::OP_LESS_EQUALS, "<=", {1, 3}),
                Token(TokenType::IDENTIFIER, "b", {1, 6}),
                Token(TokenType::TOKEN_EOF, "", {1, 7})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "a <= b"
        );

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::And, 
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::make_unique<VariableExprASTNode>("b", Location(1, 6)),
            Location(1, 3)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::IDENTIFIER, "a", {1, 1}),
                Token(TokenType::OP_AND, "&&", {1, 3}),
                Token(TokenType::IDENTIFIER, "b", {1, 6}),
                Token(TokenType::TOKEN_EOF, "", {1, 7})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "a && b"
        );

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::Or, 
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::make_unique<VariableExprASTNode>("b", Location(1, 6)),
            Location(1, 3)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::IDENTIFIER, "a", {1, 1}),
                Token(TokenType::OP_OR, "||", {1, 3}),
                Token(TokenType::IDENTIFIER, "b", {1, 6}),
                Token(TokenType::TOKEN_EOF, "", {1, 7})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "a || b"
        );

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::Index, 
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::make_unique<VariableExprASTNode>("b", Location(1, 3)),
            Location(1, 2)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::IDENTIFIER, "a", {1, 1}),
                Token(TokenType::LBRACK, "[", {1, 2}),
                Token(TokenType::IDENTIFIER, "b", {1, 3}),
                Token(TokenType::RBRACK, "]", {1, 4}),
                Token(TokenType::TOKEN_EOF, "", {1, 5})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "a[b]"
        );

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::Field, 
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::make_unique<VariableExprASTNode>("b", Location(1, 3)),
            Location(1, 2)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::IDENTIFIER, "a", {1, 1}),
                Token(TokenType::DOT, ".", {1, 2}),
                Token(TokenType::IDENTIFIER, "b", {1, 3}),
                Token(TokenType::TOKEN_EOF, "", {1, 4})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "a.b"
        );
    }

    {   // function call
        std::vector<std::unique_ptr<ASTNode>> vec;
        std::vector<std::unique_ptr<ExprASTNode>> param;
        
        vec.push_back(std::make_unique<CallExprASTNode>(
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::move(param),
            Location(1, 2)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::IDENTIFIER, "a", {1, 1}),
                Token(TokenType::LPAREN, "(", {1, 2}),
                Token(TokenType::RPAREN, ")", {1, 3}),
                Token(TokenType::TOKEN_EOF, "", {1, 4})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "a()"
        );
        vec.clear();
        param.clear();

        param.push_back(std::make_unique<VariableExprASTNode>("b", Location(1, 3)));
        vec.push_back(std::make_unique<CallExprASTNode>(
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::move(param),
            Location(1, 2)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::IDENTIFIER, "a", {1, 1}),
                Token(TokenType::LPAREN, "(", {1, 2}),
                Token(TokenType::IDENTIFIER, "b", {1, 3}),
                Token(TokenType::RPAREN, ")", {1, 4}),
                Token(TokenType::TOKEN_EOF, "", {1, 5})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "a(b)"
        );
        vec.clear();
        param.clear();

        param.push_back(std::make_unique<VariableExprASTNode>("b", Location(1, 3)));
        param.push_back(std::make_unique<VariableExprASTNode>("c", Location(1, 6)));
        vec.push_back(std::make_unique<CallExprASTNode>(
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::move(param),
            Location(1, 2)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::IDENTIFIER, "a", {1, 1}),
                Token(TokenType::LPAREN, "(", {1, 2}),
                Token(TokenType::IDENTIFIER, "b", {1, 3}),
                Token(TokenType::COMMA, ",", {1, 4}),
                Token(TokenType::IDENTIFIER, "c", {1, 6}),
                Token(TokenType::RPAREN, ")", {1, 7}),
                Token(TokenType::TOKEN_EOF, "", {1, 8})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "a(b, c)"
        );
        vec.clear();
        param.clear();
    }

    {   // function definition
        std::vector<std::unique_ptr<ASTNode>> vec;
        std::vector<std::unique_ptr<ExprASTNode>> params;
        std::vector<std::unique_ptr<ASTNode>> body;

        body.push_back(std::make_unique<VariableExprASTNode>("a", Location(2, 2)));
        vec.push_back(std::make_unique<FunctionExprASTNode>(std::move(params), std::make_unique<CodeBlockASTNode>(std::move(body), Location(2, 2)), Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::TOKEN_FUNC, "func", {1, 1}),
                Token(TokenType::LPAREN, "(", {1, 5}),
                Token(TokenType::RPAREN, ")", {1, 6}),
                Token(TokenType::COLON, ":", {1, 7}),
                Token(TokenType::NEWLINE, "\n", {1, 8}),
                Token(TokenType::INDENT, "\t", {2, 1}),
                Token(TokenType::IDENTIFIER, "a", {2, 2}),
                Token(TokenType::TOKEN_EOF, "", {2, 3})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "empty function"
        );
        params.clear();
        body.clear();
        vec.clear();
    }

    {   // multi-line tests
        std::vector<std::unique_ptr<ASTNode>> vec;

        vec.push_back(std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Number, "1", Location(1, 1)));
        vec.push_back(std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::String, "a", Location(2, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::TOKEN_NUMBER, "1", {1, 1}),
                Token(TokenType::NEWLINE, "\n", {1, 2}),
                Token(TokenType::TOKEN_STRING, "\"a\"", {2, 1}),
                Token(TokenType::TOKEN_EOF, "", {2, 2})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "multi-line: 2 literals"
        );
        vec.clear();
    }

    {   // precedence tests
        std::vector<std::unique_ptr<ASTNode>> vec;

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::Add, 
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::make_unique<BinaryExprASTNode>(
                    BinaryExprASTNode::Operation::Mul,
                    std::make_unique<VariableExprASTNode>("b", Location(1, 5)),
                    std::make_unique<VariableExprASTNode>("c", Location(1, 9)),
                    Location(1, 7)
                ),
            Location(1, 3)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::IDENTIFIER, "a", {1, 1}),
                Token(TokenType::OP_PLUS, "+", {1, 3}),
                Token(TokenType::IDENTIFIER, "b", {1, 5}),
                Token(TokenType::OP_MUL, "*", {1, 7}),
                Token(TokenType::IDENTIFIER, "c", {1, 9}),
                Token(TokenType::TOKEN_EOF, "", {1, 10})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "a + b * c"
        );
        vec.clear();
        
        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::Mul, 
                std::make_unique<BinaryExprASTNode>(
                    BinaryExprASTNode::Operation::Add,
                    std::make_unique<VariableExprASTNode>("a", Location(1, 2)),
                    std::make_unique<VariableExprASTNode>("b", Location(1, 6)),
                    Location(1, 4)
                ),
                std::make_unique<VariableExprASTNode>("c", Location(1, 11)),
            Location(1, 9)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::LPAREN, "(", {1, 1}),
                Token(TokenType::IDENTIFIER, "a", {1, 2}),
                Token(TokenType::OP_PLUS, "+", {1, 4}),
                Token(TokenType::IDENTIFIER, "b", {1, 6}),
                Token(TokenType::RPAREN, ")", {1, 7}),
                Token(TokenType::OP_MUL, "*", {1, 9}),
                Token(TokenType::IDENTIFIER, "c", {1, 11}),
                Token(TokenType::TOKEN_EOF, "", {1, 12})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "(a + b) * c"
        );
        vec.clear();

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::Add, 
                std::make_unique<BinaryExprASTNode>(
                    BinaryExprASTNode::Operation::Add,
                    std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                    std::make_unique<VariableExprASTNode>("b", Location(1, 5)),
                    Location(1, 3)
                ),
                std::make_unique<VariableExprASTNode>("c", Location(1, 9)),
            Location(1, 7)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::IDENTIFIER, "a", {1, 1}),
                Token(TokenType::OP_PLUS, "+", {1, 3}),
                Token(TokenType::IDENTIFIER, "b", {1, 5}),
                Token(TokenType::OP_PLUS, "+", {1, 7}),
                Token(TokenType::IDENTIFIER, "c", {1, 9}),
                Token(TokenType::TOKEN_EOF, "", {1, 10})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "a + b + c"
        );
        vec.clear();
    }

    {   // 1-layer conditional tests
        // std::vector<std::unique_ptr<ASTNode>> vec;
        // std::vector<std::unique_ptr<ASTNode>> body;
        // std::vector<std::unique_ptr<ASTNode>> alt;

        // body.push_back(std::make_unique<VariableExprASTNode>("a", Location(2, 2)));
        // alt.push_back(std::make_unique<VariableExprASTNode>("b", Location(4, 2)));
        // vec.push_back(std::make_unique<ConditionalASTNode>(
        //     std::make_unique<BinaryExprASTNode>(
        //         BinaryExprASTNode::Operation::EQ,
        //         std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Boolean, "False", Location(1, 4)),
        //         std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Boolean, "False", Location(1, 12)),
        //         Location(1, 10)),
        //     std::make_unique<CodeBlockASTNode>(std::move(body), Location(2, 2)),
        //     std::make_unique<CodeBlockASTNode>(std::move(alt), Location(4, 2)),
        //     Location(1, 1)));
        // tester.expect_equal(
        //     TEST_CATEGORY,
        //     *Parser().parse({
        //         Token(TokenType::TOKEN_IF, "if", {1, 1}),
        //         Token(TokenType::TOKEN_BOOL, "False", {1, 4}),
        //         Token(TokenType::OP_EQUALS, "==", {1, 10}),
        //         Token(TokenType::TOKEN_BOOL, "False", {1, 12}),
        //         Token(TokenType::COLON, ":", {1, 13}),
        //         Token(TokenType::NEWLINE, "\n", {1, 14}),
        //         Token(TokenType::INDENT, "\t", {2, 1}),
        //         Token(TokenType::IDENTIFIER, "a", {2, 2}),
        //         Token(TokenType::NEWLINE, "\n", {2, 3}),
        //         Token(TokenType::TOKEN_ELSE, "else", {3, 1}),
        //         Token(TokenType::COLON, ":", {3, 5}),
        //         Token(TokenType::NEWLINE, "\n", {3, 6}),
        //         Token(TokenType::INDENT, "\t", {4, 1}),
        //         Token(TokenType::IDENTIFIER, "b", {4, 2}),
        //         Token(TokenType::TOKEN_EOF, "", {2, 3})}),
        //     *(new ProgramASTNode(std::move(vec), Location(1,1))),
        //     "if F==F a else b"
        // );
        // alt.clear();
        // body.clear();
        // vec.clear();
    }

    {   // while loop tests
        std::vector<std::unique_ptr<ASTNode>> vec;
        std::vector<std::unique_ptr<ASTNode>> body;

        body.push_back(std::make_unique<VariableExprASTNode>("b", Location(2, 2)));
        vec.push_back(std::make_unique<LoopASTNode>(
            std::make_unique<VariableExprASTNode>("a", Location(1, 7)),
            std::make_unique<CodeBlockASTNode>(std::move(body), Location(2, 2)),
            Location(1, 1)));
        vec.push_back(std::make_unique<VariableExprASTNode>("c", Location(3, 2)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::TOKEN_WHILE, "while", {1, 1}),
                Token(TokenType::IDENTIFIER, "a", {1, 7}),
                Token(TokenType::COLON, ":", {1, 8}),
                Token(TokenType::NEWLINE, "\n", {1, 9}),
                Token(TokenType::INDENT, "\t", {2, 1}),
                Token(TokenType::IDENTIFIER, "b", {2, 2}),
                Token(TokenType::NEWLINE, "\n", {2, 3}),
                Token(TokenType::DEDENT, "", {3, 1}),
                Token(TokenType::IDENTIFIER, "c", {3, 2}),
                Token(TokenType::TOKEN_EOF, "", {3, 3})}),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "while a: b, then c after the loop"
        );
        body.clear();
        vec.clear();

        body.push_back(std::make_unique<VariableExprASTNode>("c", Location(2, 2)));
        body.push_back(std::make_unique<VariableExprASTNode>("d", Location(3, 1)));
        vec.push_back(std::make_unique<LoopASTNode>(
            std::make_unique<BinaryExprASTNode>(
                BinaryExprASTNode::Operation::LT,
                std::make_unique<VariableExprASTNode>("a", Location(1, 7)),
                std::make_unique<VariableExprASTNode>("b", Location(1, 11)),
                Location(1, 9)),
            std::make_unique<CodeBlockASTNode>(std::move(body), Location(2, 2)),
            Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::TOKEN_WHILE, "while", {1, 1}),
                Token(TokenType::IDENTIFIER, "a", {1, 7}),
                Token(TokenType::OP_LESS, "<", {1, 9}),
                Token(TokenType::IDENTIFIER, "b", {1, 11}),
                Token(TokenType::COLON, ":", {1, 12}),
                Token(TokenType::NEWLINE, "\n", {1, 13}),
                Token(TokenType::INDENT, "\t", {2, 1}),
                Token(TokenType::IDENTIFIER, "c", {2, 2}),
                Token(TokenType::NEWLINE, "\n", {2, 3}),
                Token(TokenType::IDENTIFIER, "d", {3, 1}),
                Token(TokenType::TOKEN_EOF, "", {3, 2})}),
            *(new ProgramASTNode(std::move(vec), Location(1, 1))),
            "while a < b: c d, body ends at EOF"
        );
        body.clear();
        vec.clear();
    }

    {   // foreach tests
        std::vector<std::unique_ptr<ASTNode>> vec;
        std::vector<std::unique_ptr<ASTNode>> body;

        body.push_back(std::make_unique<VariableExprASTNode>("a", Location(2, 2)));
        vec.push_back(std::make_unique<ForEachASTNode>(
            std::make_unique<VariableExprASTNode>("x", Location(1, 9)),
            std::make_unique<VariableExprASTNode>("y", Location(1, 14)),
            std::make_unique<CodeBlockASTNode>(std::move(body), Location(2, 2)),
            Location(1, 1)));
        vec.push_back(std::make_unique<VariableExprASTNode>("b", Location(3, 2)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::TOKEN_FOREACH, "foreach", {1, 1}),
                Token(TokenType::IDENTIFIER, "x", {1, 9}),
                Token(TokenType::TOKEN_IN, "in", {1, 11}),
                Token(TokenType::IDENTIFIER, "y", {1, 14}),
                Token(TokenType::COLON, ":", {1, 15}),
                Token(TokenType::NEWLINE, "\n", {1, 16}),
                Token(TokenType::INDENT, "\t", {2, 1}),
                Token(TokenType::IDENTIFIER, "a", {2, 2}),
                Token(TokenType::NEWLINE, "\n", {2, 3}),
                Token(TokenType::DEDENT, "", {3, 1}),
                Token(TokenType::IDENTIFIER, "b", {3, 2}),
                Token(TokenType::TOKEN_EOF, "", {3, 3})}),
            *(new ProgramASTNode(std::move(vec), Location(1, 1))),
            "foreach x in y: a, then b after dedent"
        );
        body.clear();
        vec.clear();

        body.push_back(std::make_unique<VariableExprASTNode>("p", Location(2, 2)));
        vec.push_back(std::make_unique<ForEachASTNode>(
            std::make_unique<VariableExprASTNode>("p", Location(1, 9)),
            std::make_unique<BinaryExprASTNode>(
                BinaryExprASTNode::Operation::Field,
                std::make_unique<VariableExprASTNode>("game", Location(1, 14)),
                std::make_unique<VariableExprASTNode>("players", Location(1, 19)),
                Location(1, 18)),
            std::make_unique<CodeBlockASTNode>(std::move(body), Location(2, 2)),
            Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::TOKEN_FOREACH, "foreach", {1, 1}),
                Token(TokenType::IDENTIFIER, "p", {1, 9}),
                Token(TokenType::TOKEN_IN, "in", {1, 11}),
                Token(TokenType::IDENTIFIER, "game", {1, 14}),
                Token(TokenType::DOT, ".", {1, 18}),
                Token(TokenType::IDENTIFIER, "players", {1, 19}),
                Token(TokenType::COLON, ":", {1, 26}),
                Token(TokenType::NEWLINE, "\n", {1, 27}),
                Token(TokenType::INDENT, "\t", {2, 1}),
                Token(TokenType::IDENTIFIER, "p", {2, 2}),
                Token(TokenType::TOKEN_EOF, "", {2, 3})}),
            *(new ProgramASTNode(std::move(vec), Location(1, 1))),
            "foreach p in game.players: p, body ends at EOF"
        );
        body.clear();
        vec.clear();
    }

    {   // nested loop tests
        std::vector<std::unique_ptr<ASTNode>> vec;
        std::vector<std::unique_ptr<ASTNode>> outerBody;
        std::vector<std::unique_ptr<ASTNode>> innerBody;

        innerBody.push_back(std::make_unique<VariableExprASTNode>("b", Location(3, 2)));
        outerBody.push_back(std::make_unique<ForEachASTNode>(
            std::make_unique<VariableExprASTNode>("x", Location(2, 9)),
            std::make_unique<VariableExprASTNode>("y", Location(2, 14)),
            std::make_unique<CodeBlockASTNode>(std::move(innerBody), Location(3, 2)),
            Location(2, 2)));
        vec.push_back(std::make_unique<LoopASTNode>(
            std::make_unique<VariableExprASTNode>("a", Location(1, 7)),
            std::make_unique<CodeBlockASTNode>(std::move(outerBody), Location(2, 2)),
            Location(1, 1)));
        vec.push_back(std::make_unique<VariableExprASTNode>("c", Location(4, 3)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::TOKEN_WHILE, "while", {1, 1}),
                Token(TokenType::IDENTIFIER, "a", {1, 7}),
                Token(TokenType::COLON, ":", {1, 8}),
                Token(TokenType::NEWLINE, "\n", {1, 9}),
                Token(TokenType::INDENT, "\1", {2, 1}),
                Token(TokenType::TOKEN_FOREACH, "foreach", {2, 2}),
                Token(TokenType::IDENTIFIER, "x", {2, 9}),
                Token(TokenType::TOKEN_IN, "in", {2, 11}),
                Token(TokenType::IDENTIFIER, "y", {2, 14}),
                Token(TokenType::COLON, ":", {2, 15}),
                Token(TokenType::NEWLINE, "\n", {2, 16}),
                Token(TokenType::INDENT, "\t", {3, 1}),
                Token(TokenType::IDENTIFIER, "b", {3, 2}),
                Token(TokenType::NEWLINE, "\n", {3, 3}),
                Token(TokenType::DEDENT, "", {4, 1}),
                Token(TokenType::DEDENT, "", {4, 2}),
                Token(TokenType::IDENTIFIER, "c", {4, 3}),
                Token(TokenType::TOKEN_EOF, "", {4, 4})}),
            *(new ProgramASTNode(std::move(vec), Location(1, 1))),
            "while a: foreach x in y: b, then c after double dedent"
        );
        innerBody.clear();
        outerBody.clear();
        vec.clear();
    }

    {   // return tests
        std::vector<std::unique_ptr<ASTNode>> vec;

        vec.push_back(std::make_unique<ReturnASTNode>(
            std::make_unique<BinaryExprASTNode>(
                BinaryExprASTNode::Operation::Add,
                std::make_unique<VariableExprASTNode>("a", Location(1, 8)),
                std::make_unique<VariableExprASTNode>("b", Location(1, 12)),
                Location(1, 10)),
            Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::TOKEN_RETURN, "return", {1, 1}),
                Token(TokenType::IDENTIFIER, "a", {1, 8}),
                Token(TokenType::OP_PLUS, "+", {1, 10}),
                Token(TokenType::IDENTIFIER, "b", {1, 12}),
                Token(TokenType::TOKEN_EOF, "", {1, 13})}),
            *(new ProgramASTNode(std::move(vec), Location(1, 1))),
            "return a + b"
        );
        vec.clear();
    }

    {   // test return equality visitor for == override
        std::vector<std::unique_ptr<ASTNode>> vec;

        vec.push_back(std::make_unique<ReturnASTNode>(
            std::make_unique<VariableExprASTNode>("b", Location(1, 8)),
            Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::TOKEN_RETURN, "return", {1, 1}),
                Token(TokenType::IDENTIFIER, "a", {1, 8}),
                Token(TokenType::TOKEN_EOF, "", {1, 9})})
            == *(new ProgramASTNode(std::move(vec), Location(1, 1))),
            false,
            "return a != return b"
        );
        vec.clear();
    }

    {   // return from inside a function body
        std::vector<std::unique_ptr<ASTNode>> vec;
        std::vector<std::unique_ptr<ExprASTNode>> params;
        std::vector<std::unique_ptr<ASTNode>> body;

        body.push_back(std::make_unique<ReturnASTNode>(
            std::make_unique<VariableExprASTNode>("x", Location(2, 9)),
            Location(2, 2)));
        vec.push_back(std::make_unique<FunctionExprASTNode>(std::move(params), std::make_unique<CodeBlockASTNode>(std::move(body), Location(2, 2)), Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::TOKEN_FUNC, "func", {1, 1}),
                Token(TokenType::LPAREN, "(", {1, 5}),
                Token(TokenType::RPAREN, ")", {1, 6}),
                Token(TokenType::COLON, ":", {1, 7}),
                Token(TokenType::NEWLINE, "\n", {1, 8}),
                Token(TokenType::INDENT, "\t", {2, 1}),
                Token(TokenType::TOKEN_RETURN, "return", {2, 2}),
                Token(TokenType::IDENTIFIER, "x", {2, 9}),
                Token(TokenType::TOKEN_EOF, "", {2, 10})}),
            *(new ProgramASTNode(std::move(vec), Location(1, 1))),
            "func(): return x"
        );
        params.clear();
        body.clear();
        vec.clear();
    }

    {   // break tests
        std::vector<std::unique_ptr<ASTNode>> vec;
        std::vector<std::unique_ptr<ASTNode>> body;

        vec.push_back(std::make_unique<BreakASTNode>(Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::TOKEN_BREAK, "break", {1, 1}),
                Token(TokenType::TOKEN_EOF, "", {1, 6})}),
            *(new ProgramASTNode(std::move(vec), Location(1, 1))),
            "single break"
        );
        vec.clear();

        body.push_back(std::make_unique<BreakASTNode>(Location(2, 2)));
        vec.push_back(std::make_unique<LoopASTNode>(
            std::make_unique<VariableExprASTNode>("a", Location(1, 7)),
            std::make_unique<CodeBlockASTNode>(std::move(body), Location(2, 2)),
            Location(1, 1)));
        vec.push_back(std::make_unique<VariableExprASTNode>("c", Location(3, 2)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse({
                Token(TokenType::TOKEN_WHILE, "while", {1, 1}),
                Token(TokenType::IDENTIFIER, "a", {1, 7}),
                Token(TokenType::COLON, ":", {1, 8}),
                Token(TokenType::NEWLINE, "\n", {1, 9}),
                Token(TokenType::INDENT, "\t", {2, 1}),
                Token(TokenType::TOKEN_BREAK, "break", {2, 2}),
                Token(TokenType::NEWLINE, "\n", {2, 7}),
                Token(TokenType::DEDENT, "", {3, 1}),
                Token(TokenType::IDENTIFIER, "c", {3, 2}),
                Token(TokenType::TOKEN_EOF, "", {3, 3})}),
            *(new ProgramASTNode(std::move(vec), Location(1, 1))),
            "while a: break, then c after dedent"
        );
        body.clear();
        vec.clear();
    }
}
