#ifndef TESTER_H
#define TESTER_H

#include <iostream>
#include <string>
#include <map>

struct TestResult { 
    int passed = 0; 
    int failed = 0; 
};

class Tester {
private:
    std::map<std::string, TestResult> results;

public:
    static Tester& instance() {
        static Tester runner;
        return runner;
    }

    template <typename T>
    void expect_equal(const std::string& category, const T& actual, const T& expected, const std::string& name);

    int report() const;
};

#endif
