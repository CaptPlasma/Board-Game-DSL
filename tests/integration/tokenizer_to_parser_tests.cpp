#include "Tester.hpp"
#include "tokenizer/tokenizer.h"
#include "parser/Parser.h"

const std::string TEST_CATEGORY = "Integration - Tokenizer & Parser";

void run_token_parse_integration_tests() {
    Tester& tester = Tester::instance();
    Tokenizer& tokenizer = Tokenizer::instance();

    {   // empty file test
        std::vector<std::unique_ptr<ASTNode>> vec;
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse(Tokenizer().tokenize("")),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
            "empty code file"
        );
    }
    
    {   // single literals + identifier
        std::vector<std::unique_ptr<ASTNode>> vec;

        vec.push_back(std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Number, "1", Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse(Tokenizer().tokenize("1")),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
            "single number literal"
        );
        vec.clear();

        vec.push_back(std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::String, "a", Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse(Tokenizer().tokenize("\"a\"")),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
            "single string literal"
        );
        vec.clear();

        vec.push_back(std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Boolean, "True", Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse(Tokenizer().tokenize("True")),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
            "single boolean literal"
        );
        vec.clear();

        vec.push_back(std::make_unique<VariableExprASTNode>("i", Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse(Tokenizer().tokenize("i")),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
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
            *Parser().parse(Tokenizer().tokenize("+a")),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
            "+a"
        );
        vec.clear();

        vec.push_back(std::make_unique<UnaryExprASTNode>(
            UnaryExprASTNode::Operation::Neg,
                std::make_unique<VariableExprASTNode>("a", Location(1, 2)),
            Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse(Tokenizer().tokenize("-a")),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
            "-a"
        );
        vec.clear();

        vec.push_back(std::make_unique<UnaryExprASTNode>(
            UnaryExprASTNode::Operation::Not,
                std::make_unique<VariableExprASTNode>("a", Location(1, 2)),
            Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse(Tokenizer().tokenize("!a")),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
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
            *Parser().parse(Tokenizer().tokenize("a + b")),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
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
            *Parser().parse(Tokenizer().tokenize("a - b")),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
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
            *Parser().parse(Tokenizer().tokenize("a * b")),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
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
            *Parser().parse(Tokenizer().tokenize("a / b")),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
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
            *Parser().parse(Tokenizer().tokenize("a % b")),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
            "a % b"
        );

        vec.clear();vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::Assign, 
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::make_unique<VariableExprASTNode>("b", Location(1, 5)),
            Location(1, 3)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse(Tokenizer().tokenize("a = b")),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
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
            *Parser().parse(Tokenizer().tokenize("a == b")),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
            "a == b"
        );

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::DNE, 
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::make_unique<VariableExprASTNode>("b", Location(1, 6)),
            Location(1, 3)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse(Tokenizer().tokenize("a != b")),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
            "a != b"
        );

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::GT, 
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::make_unique<VariableExprASTNode>("b", Location(1, 5)),
            Location(1, 3)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse(Tokenizer().tokenize("a > b")),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
            "a > b"
        );

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::LT, 
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::make_unique<VariableExprASTNode>("b", Location(1, 5)),
            Location(1, 3)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse(Tokenizer().tokenize("a < b")),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
            "a < b"
        );

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::GTE, 
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::make_unique<VariableExprASTNode>("b", Location(1, 6)),
            Location(1, 3)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse(Tokenizer().tokenize("a >= b")),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
            "a >= b"
        );

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::LTE, 
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::make_unique<VariableExprASTNode>("b", Location(1, 6)),
            Location(1, 3)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse(Tokenizer().tokenize("a <= b")),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
            "a <= b"
        );

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::And, 
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::make_unique<VariableExprASTNode>("b", Location(1, 6)),
            Location(1, 3)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse(Tokenizer().tokenize("a && b")),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
            "a && b"
        );

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::Or, 
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::make_unique<VariableExprASTNode>("b", Location(1, 6)),
            Location(1, 3)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse(Tokenizer().tokenize("a || b")),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
            "a || b"
        );

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::Index, 
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::make_unique<VariableExprASTNode>("b", Location(1, 3)),
            Location(1, 2)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse(Tokenizer().tokenize("a[b]")),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
            "a[b]"
        );

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::Field, 
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                std::make_unique<VariableExprASTNode>("b", Location(1, 3)),
            Location(1, 2)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse(Tokenizer().tokenize("a.b")),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
            "a.b"
        );
    }

    {   // function call
        std::vector<std::unique_ptr<ASTNode>> vec;
        std::vector<std::unique_ptr<ExprASTNode>> param;
        
        vec.push_back(std::make_unique<CallExprASTNode>(
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                param,
            Location(1, 2)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse(Tokenizer().tokenize("a()")),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
            "a()"
        );
        vec.clear();
        param.clear();

        param.push_back(std::make_unique<VariableExprASTNode>("b", Location(1, 3)));
        vec.push_back(std::make_unique<CallExprASTNode>(
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                param,
            Location(1, 2)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse(Tokenizer().tokenize("a(b)")),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
            "a(b)"
        );
        vec.clear();
        param.clear();

        param.push_back(std::make_unique<VariableExprASTNode>("b", Location(1, 3)));
        param.push_back(std::make_unique<VariableExprASTNode>("c", Location(1, 6)));
        vec.push_back(std::make_unique<CallExprASTNode>(
                std::make_unique<VariableExprASTNode>("a", Location(1, 1)),
                param,
            Location(1, 2)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse(Tokenizer().tokenize("a(b, c)")),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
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
        vec.push_back(std::make_unique<FunctionExprASTNode>(params, std::make_unique<CodeBlockASTNode>(body, Location(2, 2)), Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse(Tokenizer().tokenize("func():\n\ta")),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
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
            *Parser().parse(Tokenizer().tokenize("1\n\"a\"")),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
            "multi-line: 2 literals"
        );
        vec.clear();
    }

    {   // sample code tests
        std::vector<std::unique_ptr<ASTNode>> vec;

        vec.push_back(std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Number, "1", Location(1, 1)));
        vec.push_back(std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::String, "a", Location(2, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse(Tokenizer().tokenize(tester.pathToString("examples/snakes_and_ladders_s"))),
            *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
            "4x4 Snakes and Ladders"
        );
        vec.clear();
    }
}
