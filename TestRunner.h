#pragma once
#include <string>
#include <vector>
#include <functional>
#include <iostream>
#include <iomanip>

// Lightweight test framework - no external dependencies
struct TestResult {
    std::string name;
    bool passed;
    std::string message;
};

class TestRunner {
public:
    void addTest(const std::string& name, std::function<bool()> fn) {
        tests.push_back({name, fn});
    }

    int run() {
        int passed = 0, failed = 0;
        std::cout << "\n========================================\n";
        std::cout << "  THERMAL ANALYZER - AUTOMATED TESTS\n";
        std::cout << "========================================\n\n";

        for (auto& [name, fn] : tests) {
            bool ok = false;
            try { ok = fn(); } catch (const std::exception& e) {
                std::cout << "  [EXCEPTION] " << name << ": " << e.what() << "\n";
                failed++;
                continue;
            }
            if (ok) {
                std::cout << "  [PASS] " << name << "\n";
                passed++;
            } else {
                std::cout << "  [FAIL] " << name << "\n";
                failed++;
            }
        }

        std::cout << "\n----------------------------------------\n";
        std::cout << "  Results: " << passed << " passed, " << failed << " failed\n";
        std::cout << "----------------------------------------\n\n";
        return failed;
    }

private:
    std::vector<std::pair<std::string, std::function<bool()>>> tests;
};
