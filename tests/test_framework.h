// 版权声明
// 版权所有 (c) 2025 陈超
// 保留所有权利

#ifndef TEST_FRAMEWORK_H
#define TEST_FRAMEWORK_H

#include <iostream>
#include <string>
#include <vector>
#include <functional>
#include <cassert>

// 测试用例类
class TestCase {
public:
    std::string name;
    std::function<void()> testFunction;
    
    TestCase(const std::string& n, std::function<void()> func)
        : name(n), testFunction(func) {}
    
    void run() {
        try {
            testFunction();
            std::cout << "✓ 测试通过: " << name << std::endl;
        } catch (const std::exception& e) {
            std::cout << "✗ 测试失败: " << name << std::endl;
            std::cout << "  错误: " << e.what() << std::endl;
        } catch (...) {
            std::cout << "✗ 测试失败: " << name << std::endl;
            std::cout << "  未知错误" << std::endl;
        }
    }
};

// 测试套件类
class TestSuite {
private:
    std::vector<TestCase> testCases;
    std::string suiteName;
    
public:
    TestSuite(const std::string& name) : suiteName(name) {}
    
    void addTest(const std::string& name, std::function<void()> testFunc) {
        testCases.emplace_back(name, testFunc);
    }
    
    void runAll() {
        std::cout << "\n=== 运行测试套件: " << suiteName << " ===" << std::endl;
        int passed = 0;
        int total = testCases.size();
        
        for (auto& testCase : testCases) {
            testCase.run();
            passed++;
        }
        
        std::cout << "=== 测试结果: " << passed << "/" << total << " 通过 ===" << std::endl;
    }
};

// 断言宏
#define TEST_ASSERT(condition) \
    do { \
        if (!(condition)) { \
            throw std::runtime_error("断言失败: " #condition); \
        } \
    } while (0)

#define TEST_ASSERT_EQUAL(expected, actual) \
    do { \
        if ((expected) != (actual)) { \
            throw std::runtime_error("断言失败: 期望 " + std::to_string(expected) + \
                                   "，实际 " + std::to_string(actual)); \
        } \
    } while (0)

#define TEST_ASSERT_STRING_EQUAL(expected, actual) \
    do { \
        if ((expected) != (actual)) { \
            throw std::runtime_error("断言失败: 期望 \"" + std::string(expected) + \
                                   "\"，实际 \"" + std::string(actual) + "\""); \
        } \
    } while (0)

#define TEST_ASSERT_TRUE(condition) TEST_ASSERT(condition)
#define TEST_ASSERT_FALSE(condition) TEST_ASSERT(!(condition))

// 测试注册宏
#define TEST_CASE(testSuite, testName) \
    void testName(); \
    namespace { \
        struct testName##_registrar { \
            testName##_registrar() { \
                testSuite.addTest(#testName, testName); \
            } \
        }; \
        testName##_registrar testName##_instance; \
    } \
    void testName()

#endif // TEST_FRAMEWORK_H
