#include "Tester.hpp"

void run_parser_tests();

int main() {
    run_parser_tests();

    return Tester::instance().report();
}
