// 版权归陈超所有。
// 保留所有权力。

// CC_Language - 中文风格编程语言解释器
#ifdef _WIN32
    #include <windows.h>
#endif

#include <iostream>
#include <fstream>
#include <string>
#include <cstring>  // 用于strcmp
#include "cc_language.h"
#include "debug.h"

// 修改main函数中的编码设置
int main(int argc, char* argv[]) {
    // 设置Windows控制台为UTF-8编码
#ifdef _WIN32
    // 设置控制台代码页为UTF-8
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    // 检查命令行参数
    bool debugMode = false;
    bool bytecodeMode = false;
    std::string filename;
    
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--debug") == 0 || strcmp(argv[i], "-d") == 0) {
            debugMode = true;
        } else if (strcmp(argv[i], "--bytecode") == 0 || strcmp(argv[i], "-b") == 0) {
            bytecodeMode = true;
        } else if (filename.empty()) {
            filename = argv[i];
        }
    }
    
    // 设置调试模式
    if (debugMode) {
        CC_Debug::setDebugEnabled(true);
        std::cout << "========== CC_Language 中文编程语言 (调试模式已启用) ==========" << std::endl;
    } else {
        std::cout << "========== CC_Language 中文编程语言 ==========" << std::endl;
    }
    
    // 检查是否有文件名参数
    if (!filename.empty()) {
        // 从文件读取源代码
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Error: Cannot open file " << filename << std::endl;
            return 1;
        }
        
        std::string sourceCode((std::istreambuf_iterator<char>(file)),
                               std::istreambuf_iterator<char>());
        file.close();
        
        std::cout << "Running file: " << filename << std::endl;
        std::cout << "Source code:" << std::endl;
        std::cout << sourceCode << std::endl;
        
        CC_Language::run(sourceCode, bytecodeMode);
    } else {
        // 如果没有命令行参数，运行示例程序
        std::cout << "========== CC_Language 中文编程语言示例 ==========" << std::endl;
        std::cout << "关键字映射: 当 -> while, 循环 -> for" << std::endl;
        // 示例1: 基础程序
        std::string example1 = 
            "整数 数量 = 10;\n"
            "小数 价格 = 25.5;\n"
            "小数 总价 = 数量 * 价格;\n"
            "打印(总价);\n\n"
            
            "字符串 姓名 = \"张三\";\n"
            "打印(姓名);\n\n"
            
            "如果(总价 > 100) {\n"
            "    打印(\"总价大于100\");\n"
            "} 否则 {\n"
            "    打印(\"总价小于等于100\");\n"
            "}\n";
        
        std::cout << "\n示例1: 基础变量和条件语句" << std::endl;
        std::cout << "源代码:" << std::endl;
        std::cout << example1 << std::endl;
        CC_Language::run(example1, bytecodeMode);
        
        // 示例2: while循环示例 - 使用简单语法
        std::string example2 = 
            "整数 计数器 = 0;\n"
            "当 (计数器 < 5) {\n"
            "    打印(计数器);\n"
            "    计数器 = 计数器 + 1;\n"
            "}\n"
            "打印(\"while循环结束\");\n";
        
        std::cout << "\n示例2: while循环示例" << std::endl;
        std::cout << "源代码:" << std::endl;
        std::cout << example2 << std::endl;
        CC_Language::run(example2, bytecodeMode);
        
        // 示例3: 更简单的for循环示例
        std::string example3 = 
            "循环 (整数 i = 0; i < 5; i = i + 1) {\n"
            "    打印(i);\n"
            "}\n"
            "打印(\"for循环结束\");\n";
        
        std::cout << "\n示例3: for循环示例" << std::endl;
        std::cout << "源代码:" << std::endl;
        std::cout << example3 << std::endl;
        CC_Language::run(example3, bytecodeMode);
        
        // 示例4: 计算阶乘
        std::string example4 = 
            "整数 数字 = 5;\n"
            "整数 阶乘 = 1;\n"
            "整数 临时变量 = 数字;\n\n"
            
            "当 (临时变量 > 0) {\n"
            "    阶乘 = 阶乘 * 临时变量;\n"
            "    临时变量 = 临时变量 - 1;\n"
            "}\n\n"
            
            "打印(\"阶乘结果:\");\n"
            "打印(阶乘);\n";
        
        std::cout << "\n示例4: 计算阶乘" << std::endl;
        std::cout << "源代码:" << std::endl;
        std::cout << example4 << std::endl;
        CC_Language::run(example4, bytecodeMode);
        
        // 示例5: 布尔类型示例
        std::string example5 = 
            "布尔 条件1 = 真;\n"
            "布尔 条件2 = 假;\n"
            "打印(条件1);\n"
            "打印(条件2);\n\n"
            
            "如果(条件1) {\n"
            "    打印(\"条件1为真\");\n"
            "}\n\n"
            
            "如果(条件2) {\n"
            "    打印(\"条件2为真\");\n"
            "} 否则 {\n"
            "    打印(\"条件2为假\");\n"
            "}\n\n"
            
            "布尔 比较结果 = 10 > 5;\n"
            "打印(比较结果);\n"
            "如果(比较结果) {\n"
            "    打印(\"10 > 5 为真\");\n"
            "}\n";
        
        std::cout << "\n示例5: 布尔类型示例" << std::endl;
        std::cout << "源代码:" << std::endl;
        std::cout << example5 << std::endl;
        CC_Language::run(example5, bytecodeMode);
    }
    
    return 0;
}
