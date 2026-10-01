#ifndef TESTER_H
#define TESTER_H

#include <iostream>
#include <string>
#include <map>
#include <fstream>
#include <sstream>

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
    void expect_equal(const std::string& category, const T& actual, const T& expected, const std::string& name) {
        if (actual == expected) {
            results[category].passed++;
            std::cout << "[" << category << " PASS] " << name << "\n";
        } else {
            results[category].failed++;
            std::cerr << "[" << category << " FAIL] " << name << "\n"
                        << "       Expected: " << expected << "\n"
                        << "       Got:      " << actual << "\n";
        }
    }

    int report() const {
        int total_passed = 0;
        int total_failed = 0;

        std::cout << "\n=========================================\n";
        std::cout << "         FINAL TEST SUMMARY REPORT        \n";
        std::cout << "=========================================\n";

        for (const auto& [category, res] : results) {
            std::cout << category << " | Passed: " 
                        << res.passed << " | Failed: " << res.failed << "\n";
            total_passed += res.passed;
            total_failed += res.failed;
        }

        std::cout << "-----------------------------------------\n";
        std::cout << "TOTAL COUNT | Passed: " << total_passed << " | Failed: " << total_failed << "\n";
        
        return total_failed;
    }
    

    std::string pathToString(std::string filepath) {
        std::ifstream file(filepath);

        if (!file.is_open()) {
            std::cerr << "Could not open file at path: " << filepath << std::endl;
            return "";
        }

        std::stringstream buffer;
        buffer << file.rdbuf();

        file.close();

        return buffer.str();
    }
};

#endif
