#include "Tester.hpp"

void run_tokenizer_tests();
void run_parser_tests();
void run_token_parse_integration_tests();

int main() {
    
    // unit tests
    run_tokenizer_tests();
    run_parser_tests();

    // integration tests
    run_token_parse_integration_tests();

    return Tester::instance().report();
}
