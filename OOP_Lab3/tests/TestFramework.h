#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <functional>

class TestRunner {
public:
    static void run(const std::string& testName, std::function<void()> testFunc) {
        try {
            testFunc();
            std::cout << "[PASS] " << testName << "\n";
        }
        catch (const std::exception& e) {
            std::cout << "[FAIL] " << testName << " -> " << e.what() << "\n";
        }
        catch (...) {
            std::cout << "[FAIL] " << testName << " -> Unknown error\n";
        }
    }
};

#define ASSERT_TRUE(cond) \
    if (!(cond)) throw std::runtime_error("Assertion failed: " #cond)

#define ASSERT_EQ(val1, val2) \
    if ((val1) != (val2)) throw std::runtime_error("Assertion failed: " #val1 " != " #val2)

#define ASSERT_THROW(expr, exception_type) \
    { bool thrown = false; \
      try { expr; } catch (const exception_type&) { thrown = true; } catch (...) {} \
      if (!thrown) throw std::runtime_error("Expected exception " #exception_type " was not thrown"); }