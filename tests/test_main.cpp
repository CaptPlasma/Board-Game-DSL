#include "Tester.hpp"

void run_tokenizer_tests();
void run_parser_tests();
void run_token_parse_integration_tests();
void run_static_checker_tests();
void run_evaluator_tests();

int main() {
    
    // unit tests
    run_tokenizer_tests();
    run_parser_tests();
    run_static_checker_tests();

    // integration tests
    run_token_parse_integration_tests();

    // evaluator tests
    run_evaluator_tests();

    return Tester::instance().report();
}
