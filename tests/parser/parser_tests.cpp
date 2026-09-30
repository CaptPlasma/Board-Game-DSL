#include "Tester.hpp"
#include "parser/Parser.h"

const std::string TEST_CATEGORY = "Parser";

void run_parser_tests() {
    Tester& tester = Tester::instance();
    
    std::vector<std::unique_ptr<ASTNode>> vec;
    vec.push_back(std::make_unique<LiteralExprASTNode>(LiteralExprASTNode::Type::Number, "1", Location(1, 1)));
    tester.expect_equal(
        TEST_CATEGORY,
        *Parser().parse({Token(TokenType::TOKEN_NUMBER, "1", {1, 1}), Token(TokenType::TOKEN_EOF, "", {1, 2})}),
        *(ASTNode*)(new ProgramASTNode(vec, Location(1,1))),
        "single number literal"
    );
}
