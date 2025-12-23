// 版权声明
// 版权所有 (c) 2025 陈超
// 保留所有权利

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <cctype>
#ifdef _WIN32
    #include <windows.h>
#endif
#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "bytecode_vm.h"
#include "debug.h"

// REPL类 - 交互式编程环境
class CC_REPL {
private:
    Interpreter interpreter;
    CC_Bytecode::BytecodeInterpreter bytecodeInterpreter;
    bool useBytecode;
    bool debugMode;
    
    // 历史命令
    std::vector<std::string> commandHistory;
    
    // 显示欢迎信息
    void showWelcome() {
        std::cout << "==========================================" << std::endl;
        std::cout << "    CC_Language REPL 交互式编程环境" << std::endl;
        std::cout << "==========================================" << std::endl;
        std::cout << "版本: 1.0.0" << std::endl;
        std::cout << "输入 '帮助' 或 'help' 查看可用命令" << std::endl;
        std::cout << "输入 '退出' 或 'exit' 退出REPL" << std::endl;
        std::cout << "==========================================" << std::endl;
    }
    
    // 显示帮助信息
    void showHelp() {
        std::cout << "\n=== CC_Language REPL 命令帮助 ===" << std::endl;
        std::cout << "帮助/help          - 显示此帮助信息" << std::endl;
        std::cout << "退出/exit          - 退出REPL环境" << std::endl;
        std::cout << "清屏/clear         - 清空屏幕" << std::endl;
        std::cout << "历史/history       - 显示命令历史" << std::endl;
        std::cout << "模式/mode          - 切换解释器模式 (解释器/字节码)" << std::endl;
        std::cout << "调试/debug         - 切换调试模式" << std::endl;
        std::cout << "重置/reset         - 重置解释器状态" << std::endl;
        std::cout << "变量/vars          - 显示当前所有变量" << std::endl;
        std::cout << "示例/example       - 显示示例代码" << std::endl;
        std::cout << "\nCC语言语法示例:" << std::endl;
        std::cout << "  整数 x = 10;" << std::endl;
        std::cout << "  小数 y = 3.14;" << std::endl;
        std::cout << "  字符串 姓名 = \"张三\";" << std::endl;
        std::cout << "  布尔 条件 = 真;" << std::endl;
        std::cout << "  如果(x > 5) { 打印(\"x大于5\"); }" << std::endl;
        std::cout << "  当(x > 0) { x = x - 1; }" << std::endl;
        std::cout << "  循环(整数 i = 0; i < 5; i = i + 1) { 打印(i); }" << std::endl;
    }
    
    // 显示示例代码
    void showExample() {
        std::cout << "\n=== CC语言示例代码 ===" << std::endl;
        std::cout << "// 变量声明和赋值" << std::endl;
        std::cout << "整数 年龄 = 25;" << std::endl;
        std::cout << "小数 身高 = 1.75;" << std::endl;
        std::cout << "字符串 姓名 = \"李四\";" << std::endl;
        std::cout << "布尔 已婚 = 假;" << std::endl;
        std::cout << std::endl;
        
        std::cout << "// 算术运算" << std::endl;
        std::cout << "整数 a = 10;" << std::endl;
        std::cout << "整数 b = 20;" << std::endl;
        std::cout << "整数 和 = a + b;" << std::endl;
        std::cout << "整数 差 = a - b;" << std::endl;
        std::cout << "整数 积 = a * b;" << std::endl;
        std::cout << "小数 商 = a / b;" << std::endl;
        std::cout << std::endl;
        
        std::cout << "// 条件语句" << std::endl;
        std::cout << "如果(年龄 >= 18) {" << std::endl;
        std::cout << "    打印(\"成年人\");" << std::endl;
        std::cout << "} 否则 {" << std::endl;
        std::cout << "    打印(\"未成年人\");" << std::endl;
        std::cout << "}" << std::endl;
        std::cout << std::endl;
        
        std::cout << "// 循环语句" << std::endl;
        std::cout << "整数 计数器 = 0;" << std::endl;
        std::cout << "当(计数器 < 5) {" << std::endl;
        std::cout << "    打印(计数器);" << std::endl;
        std::cout << "    计数器 = 计数器 + 1;" << std::endl;
        std::cout << "}" << std::endl;
        std::cout << std::endl;
        
        std::cout << "// 函数定义" << std::endl;
        std::cout << "函数 平方(整数 x) {" << std::endl;
        std::cout << "    返回 x * x;" << std::endl;
        std::cout << "}" << std::endl;
        std::cout << "整数 结果 = 平方(5);" << std::endl;
        std::cout << "打印(结果);" << std::endl;
    }
    
    // 处理REPL命令
    bool handleCommand(const std::string& input) {
        std::string command = input;
        
        // 转换为小写以便比较
        std::transform(command.begin(), command.end(), command.begin(), 
                      [](unsigned char c) { return std::tolower(c); });
        
        if (command == "退出" || command == "exit") {
            std::cout << "再见！" << std::endl;
            return false;
        }
        else if (command == "帮助" || command == "help") {
            showHelp();
        }
        else if (command == "清屏" || command == "clear") {
            #ifdef _WIN32
                system("cls");
            #else
                system("clear");
            #endif
        }
        else if (command == "历史" || command == "history") {
            std::cout << "\n=== 命令历史 ===" << std::endl;
            for (size_t i = 0; i < commandHistory.size(); i++) {
                std::cout << i + 1 << ": " << commandHistory[i] << std::endl;
            }
        }
        else if (command == "模式" || command == "mode") {
            useBytecode = !useBytecode;
            std::cout << "已切换到 " << (useBytecode ? "字节码模式" : "解释器模式") << std::endl;
        }
        else if (command == "调试" || command == "debug") {
            debugMode = !debugMode;
            CC_Debug::setDebugEnabled(debugMode);
            std::cout << "调试模式 " << (debugMode ? "已启用" : "已禁用") << std::endl;
        }
        else if (command == "重置" || command == "reset") {
            interpreter = Interpreter();
            bytecodeInterpreter = CC_Bytecode::BytecodeInterpreter(true);
            std::cout << "解释器状态已重置" << std::endl;
        }
        else if (command == "变量" || command == "vars") {
            // 这里需要添加显示变量的功能
            std::cout << "变量显示功能将在后续版本中实现" << std::endl;
        }
        else if (command == "示例" || command == "example") {
            showExample();
        }
        else if (command.empty()) {
            // 空命令，不做任何操作
        }
        else {
            // 不是命令，尝试作为CC语言代码执行
            executeCCCode(input);
        }
        
        return true;
    }
    
    // 执行CC语言代码
    void executeCCCode(const std::string& code) {
        try {
            Lexer lexer(code);
            Parser parser(lexer);
            auto ast = parser.parseProgram();
            
            if (useBytecode) {
                bytecodeInterpreter.executeProgram(ast);
            } else {
                interpreter.executeProgram(ast);
            }
        }
        catch (const std::exception& e) {
            std::cerr << "错误: " << e.what() << std::endl;
        }
        catch (...) {
            std::cerr << "未知错误发生!" << std::endl;
        }
    }
    
public:
    CC_REPL() : useBytecode(false), debugMode(false), bytecodeInterpreter(true) {
        CC_Debug::setDebugEnabled(false);
    }
    
    // 启动REPL
    void start() {
        showWelcome();
        
        std::string input;
        bool running = true;
        
        while (running) {
            std::cout << "\nCC> ";
            std::getline(std::cin, input);
            
            // 添加到历史记录
            if (!input.empty()) {
                commandHistory.push_back(input);
                // 限制历史记录大小
                if (commandHistory.size() > 100) {
                    commandHistory.erase(commandHistory.begin());
                }
            }
            
            running = handleCommand(input);
        }
    }
};

// REPL主函数
int main_repl(int argc, char* argv[]) {
    // 设置Windows控制台为UTF-8编码
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    
    CC_REPL repl;
    repl.start();
    
    return 0;
}

// 主函数 - 支持命令行参数
int main(int argc, char* argv[]) {
    // 检查是否有命令行参数
    if (argc > 1) {
        std::string arg = argv[1];
        if (arg == "--help" || arg == "-h") {
            std::cout << "CC_Language REPL 使用说明:" << std::endl;
            std::cout << "  repl              - 启动交互式REPL环境" << std::endl;
            std::cout << "  repl --help       - 显示帮助信息" << std::endl;
            std::cout << "  repl --debug      - 启动调试模式" << std::endl;
            std::cout << "  repl --bytecode   - 使用字节码模式" << std::endl;
            return 0;
        }
    }
    
    return main_repl(argc, argv);
}
