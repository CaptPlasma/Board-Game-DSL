#include "tests/tester.h"
#include "parser/Parser.h"

const std::string TEST_CATEGORY = "Parser";

void run_parser_tests() {
    Tester& tester = Tester::instance();
    
    tester.expect_equal(
        TEST_CATEGORY,
        *Parser().parse({Token(TokenType::TOKEN_NUMBER, "1", {1, 1})}),
        *(ASTNode*)(new LiteralExprASTNode(LiteralExprASTNode::Type::Number, "1", Location(1, 1))),
        "single number literal"
    );
}
