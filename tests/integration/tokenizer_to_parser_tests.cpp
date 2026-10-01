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
}
