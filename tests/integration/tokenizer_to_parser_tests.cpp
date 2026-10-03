#include "Tester.hpp"
#include "core/tokenizer/tokenizer.h"
#include "core/parser/Parser.h"

const std::string TEST_CATEGORY = "Integration - Tokenizer & Parser";

void run_token_parse_integration_tests() {
    Tester& tester = Tester::instance();
    Tokenizer& tokenizer = Tokenizer::instance();

    {   // empty file test
        std::vector<std::unique_ptr<ASTNode>> vec;
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse(Tokenizer().tokenize("")),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "empty code file"
        );
    }
    
    {   // single literals + identifier
        std::vector<std::unique_ptr<ASTNode>> vec;

        vec.push_back(std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Number, "1", Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse(Tokenizer().tokenize("1")),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "single number literal"
        );
        vec.clear();

        vec.push_back(std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::String, "a", Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse(Tokenizer().tokenize("\"a\"")),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "single string literal"
        );
        vec.clear();

        vec.push_back(std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Boolean, "True", Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse(Tokenizer().tokenize("True")),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "single boolean literal"
        );
        vec.clear();

        vec.push_back(std::make_unique<VariableExprASTNode>("i", Location(1, 1)));
        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse(Tokenizer().tokenize("i")),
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
            *Parser().parse(Tokenizer().tokenize("+a")),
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
            *Parser().parse(Tokenizer().tokenize("-a")),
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
            *Parser().parse(Tokenizer().tokenize("!a")),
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
            *Parser().parse(Tokenizer().tokenize("a + b")),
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
            *Parser().parse(Tokenizer().tokenize("a - b")),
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
            *Parser().parse(Tokenizer().tokenize("a * b")),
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
            *Parser().parse(Tokenizer().tokenize("a / b")),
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
            *Parser().parse(Tokenizer().tokenize("a % b")),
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
            *Parser().parse(Tokenizer().tokenize("a = b")),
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
            *Parser().parse(Tokenizer().tokenize("a == b")),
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
            *Parser().parse(Tokenizer().tokenize("a != b")),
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
            *Parser().parse(Tokenizer().tokenize("a > b")),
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
            *Parser().parse(Tokenizer().tokenize("a < b")),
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
            *Parser().parse(Tokenizer().tokenize("a >= b")),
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
            *Parser().parse(Tokenizer().tokenize("a <= b")),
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
            *Parser().parse(Tokenizer().tokenize("a && b")),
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
            *Parser().parse(Tokenizer().tokenize("a || b")),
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
            *Parser().parse(Tokenizer().tokenize("a[b]")),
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
            *Parser().parse(Tokenizer().tokenize("a.b")),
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
            *Parser().parse(Tokenizer().tokenize("a()")),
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
            *Parser().parse(Tokenizer().tokenize("a(b)")),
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
            *Parser().parse(Tokenizer().tokenize("a(b, c)")),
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
            *Parser().parse(Tokenizer().tokenize("func():\n\ta")),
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
            *Parser().parse(Tokenizer().tokenize("1\n\"a\"")),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "multi-line: 2 literals"
        );
        vec.clear();
    }

    {   // sample code tests
        std::vector<std::unique_ptr<ASTNode>> vec;
        std::vector<std::unique_ptr<ExprASTNode>> params;
        std::vector<std::unique_ptr<ExprASTNode>> params2;
        std::vector<std::unique_ptr<ASTNode>> body;
        std::vector<std::unique_ptr<ASTNode>> condBody;
        std::vector<std::unique_ptr<ASTNode>> empty;

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::Assign,
            std::make_unique<BinaryExprASTNode>(
                BinaryExprASTNode::Operation::Field,
                std::make_unique<VariableExprASTNode>("settings", Location(1, 1)),
                std::make_unique<VariableExprASTNode>("title", Location(1, 10)),
                Location(1, 9)),
            std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::String, "4x4 Snakes and Ladders", Location(1, 18)),
            Location(1, 16)));

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::Assign,
            std::make_unique<BinaryExprASTNode>(
                BinaryExprASTNode::Operation::Field,
                std::make_unique<VariableExprASTNode>("settings", Location(2, 1)),
                std::make_unique<VariableExprASTNode>("min_players", Location(2, 10)),
                Location(2, 9)),
            std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Number, "1", Location(2, 24)),
            Location(2, 22)));

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::Assign,
            std::make_unique<BinaryExprASTNode>(
                BinaryExprASTNode::Operation::Field,
                std::make_unique<VariableExprASTNode>("settings", Location(3, 1)),
                std::make_unique<VariableExprASTNode>("max_players", Location(3, 10)),
                Location(3, 9)),
            std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Number, "4", Location(3, 24)),
            Location(3, 22)));

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::Assign,
            std::make_unique<BinaryExprASTNode>(
                BinaryExprASTNode::Operation::Field,
                std::make_unique<VariableExprASTNode>("board", Location(5, 1)),
                std::make_unique<VariableExprASTNode>("num_tiles", Location(5, 7)),
                Location(5, 6)),
            std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Number, "16", Location(5, 19)),
            Location(5, 17)));

        body.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::Assign,
            std::make_unique<BinaryExprASTNode>(
                BinaryExprASTNode::Operation::Field,
                std::make_unique<VariableExprASTNode>("current_player", Location(8, 5)),
                std::make_unique<VariableExprASTNode>("location", Location(8, 20)),
                Location(8, 19)),
            std::make_unique<BinaryExprASTNode>(
                BinaryExprASTNode::Operation::Index,
                std::make_unique<VariableExprASTNode>("tiles", Location(8, 31)),
                std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Number, "7", Location(8, 37)),
                Location(8, 36)),
            Location(8, 29)));
        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::Assign,
            std::make_unique<BinaryExprASTNode>(
                BinaryExprASTNode::Operation::Field,
                std::make_unique<BinaryExprASTNode>(
                    BinaryExprASTNode::Operation::Index,
                    std::make_unique<VariableExprASTNode>("tiles", Location(7, 1)),
                    std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Number, "2", Location(7, 7)),
                    Location(7, 6)),
                std::make_unique<VariableExprASTNode>("on_land", Location(7, 10)),
                Location(7, 9)),
            std::make_unique<FunctionExprASTNode>(
                std::move(params),
                std::make_unique<CodeBlockASTNode>(
                    std::move(body)
                    , Location(8, 5))
                , Location(7, 20)),
            Location(7, 18)));
        body.clear();
        
        body.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::Assign,
            std::make_unique<BinaryExprASTNode>(
                BinaryExprASTNode::Operation::Field,
                std::make_unique<VariableExprASTNode>("current_player", Location(10, 5)),
                std::make_unique<VariableExprASTNode>("location", Location(10, 20)),
                Location(10, 19)),
            std::make_unique<BinaryExprASTNode>(
                BinaryExprASTNode::Operation::Index,
                std::make_unique<VariableExprASTNode>("tiles", Location(10, 31)),
                std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Number, "3", Location(10, 37)),
                Location(10, 36)),
            Location(10, 29)));
        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::Assign,
            std::make_unique<BinaryExprASTNode>(
                BinaryExprASTNode::Operation::Field,
                std::make_unique<BinaryExprASTNode>(
                    BinaryExprASTNode::Operation::Index,
                    std::make_unique<VariableExprASTNode>("tiles", Location(9, 1)),
                    std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Number, "6", Location(9, 7)),
                    Location(9, 6)),
                std::make_unique<VariableExprASTNode>("on_land", Location(9, 10)),
                Location(9, 9)),
            std::make_unique<FunctionExprASTNode>(
                std::move(params),
                std::make_unique<CodeBlockASTNode>(
                    std::move(body)
                    , Location(10, 5))
                , Location(9, 20)),
            Location(9, 18)));
        body.clear();
 
        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::Assign,
            std::make_unique<BinaryExprASTNode>(
                BinaryExprASTNode::Operation::Field,
                std::make_unique<BinaryExprASTNode>(
                    BinaryExprASTNode::Operation::Index,
                    std::make_unique<VariableExprASTNode>("tiles", Location(11, 1)),
                    std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Number, "16", Location(11, 7)),
                    Location(11, 6)),
                std::make_unique<VariableExprASTNode>("next_tile", Location(11, 11)),
                Location(11, 10)),
            std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Number, "1", Location(11, 23)),
            Location(11, 21)));

        
        params2.push_back(std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Number, "6", Location(15, 20)));
        params.push_back(std::make_unique<CallExprASTNode>(
            std::make_unique<VariableExprASTNode>("random", Location(15, 13)),
            std::move(params2),
            Location(15, 19)
        ));
        params2.clear();
        body.push_back(std::make_unique<CallExprASTNode>(
            std::make_unique<VariableExprASTNode>("advance", Location(15, 5)),
            std::move(params),
            Location(15, 12)
        ));

        condBody.push_back(std::make_unique<CallExprASTNode>(
            std::make_unique<VariableExprASTNode>("win", Location(17, 9)),
            std::move(params),
            Location(17, 12)
        ));
        params.clear();
        body.push_back(std::make_unique<ConditionalASTNode>(
            std::make_unique<BinaryExprASTNode>(
                BinaryExprASTNode::Operation::EQ,
                std::make_unique<BinaryExprASTNode>(
                    BinaryExprASTNode::Operation::Field,
                    std::make_unique<VariableExprASTNode>("current_player", Location(16, 8)),
                    std::make_unique<VariableExprASTNode>("location", Location(16, 23)),
                    Location(16, 22)
                ),
                std::make_unique<BinaryExprASTNode>(
                    BinaryExprASTNode::Operation::Index,
                    std::make_unique<VariableExprASTNode>("tiles", Location(16, 35)),
                    std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Number, "16", Location(16, 41)),
                    Location(16, 40)
                ),
                Location(16, 32)
            ),
            std::make_unique<CodeBlockASTNode>(std::move(condBody), Location(17, 9)),
            std::make_unique<CodeBlockASTNode>(std::move(empty), Location(16, 5)),
            Location(16, 5)
        ));

        vec.push_back(std::make_unique<BinaryExprASTNode>(
            BinaryExprASTNode::Operation::Assign,
            std::make_unique<VariableExprASTNode>("gameloop", Location(14, 1)),
            std::make_unique<FunctionExprASTNode>(std::move(params), std::make_unique<CodeBlockASTNode>(std::move(body), Location(15, 5)), Location(14, 12)),
            Location(14, 10)
        ));

        tester.expect_equal(
            TEST_CATEGORY,
            *Parser().parse(Tokenizer().tokenize(tester.pathToString("examples/snakes_and_ladders_s"))),
            *(new ProgramASTNode(std::move(vec), Location(1,1))),
            "4x4 Snakes and Ladders"
        );
        vec.clear();
    }
}
