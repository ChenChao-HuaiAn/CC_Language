// 版权声明
// 版权所有 (c) 2025 陈超
// 保留所有权利

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <fstream>
#ifdef _WIN32
    #include <windows.h>
#endif
#include "debugger.h"
#include "lexer.h"
#include "parser.h"
#include "interpreter.h"

// 调试器控制台类
class DebuggerConsole {
private:
    CC_Debugger debugger;
    Interpreter interpreter;
    std::shared_ptr<ASTNode> currentAST;
    
    // 命令历史
    std::vector<std::string> commandHistory;
    
    // 显示欢迎信息
    void showWelcome() {
        std::cout << "==========================================" << std::endl;
        std::cout << "    CC_Language 调试器控制台" << std::endl;
        std::cout << "==========================================" << std::endl;
        std::cout << "版本: 1.0.0" << std::endl;
        std::cout << "输入 '帮助' 或 'help' 查看可用命令" << std::endl;
        std::cout << "输入 '退出' 或 'exit' 退出调试器" << std::endl;
        std::cout << "==========================================" << std::endl;
    }
    
    // 显示帮助信息
    void showHelp() {
        std::cout << "\n=== CC_Language 调试器命令帮助 ===" << std::endl;
        std::cout << "基本命令:" << std::endl;
        std::cout << "  帮助/help          - 显示此帮助信息" << std::endl;
        std::cout << "  退出/exit          - 退出调试器" << std::endl;
        std::cout << "  清屏/clear         - 清空屏幕" << std::endl;
        std::cout << "  历史/history       - 显示命令历史" << std::endl;
        
        std::cout << "\n调试控制命令:" << std::endl;
        std::cout << "  启动/start         - 启动调试会话" << std::endl;
        std::cout << "  停止/stop          - 停止调试会话" << std::endl;
        std::cout << "  继续/continue      - 继续执行" << std::endl;
        std::cout << "  单步/step          - 单步执行" << std::endl;
        std::cout << "  暂停/pause         - 暂停执行" << std::endl;
        std::cout << "  状态/status        - 显示调试器状态" << std::endl;
        
        std::cout << "\n断点管理命令:" << std::endl;
        std::cout << "  断点/break [行号]  - 在指定行添加断点" << std::endl;
        std::cout << "  函数断点/fbreak [函数名] - 在函数添加断点" << std::endl;
        std::cout << "  条件断点/cbreak [条件] - 添加条件断点" << std::endl;
        std::cout << "  删除断点/del [编号] - 删除指定断点" << std::endl;
        std::cout << "  启用/enable [编号] - 启用断点" << std::endl;
        std::cout << "  禁用/disable [编号] - 禁用断点" << std::endl;
        std::cout << "  列表断点/blist     - 列出所有断点" << std::endl;
        
        std::cout << "\n变量观察命令:" << std::endl;
        std::cout << "  观察/watch [变量名] - 开始观察变量" << std::endl;
        std::cout << "  取消观察/unwatch [变量名] - 停止观察变量" << std::endl;
        std::cout << "  列表变量/vlist     - 列出观察的变量" << std::endl;
        
        std::cout << "\n代码执行命令:" << std::endl;
        std::cout << "  加载/load [文件]   - 加载CC语言文件" << std::endl;
        std::cout << "  运行/run           - 运行当前加载的代码" << std::endl;
        std::cout << "  执行/exec [代码]   - 执行一行CC语言代码" << std::endl;
    }
    
    // 解析命令参数
    std::vector<std::string> parseArgs(const std::string& input) {
        std::vector<std::string> args;
        std::istringstream iss(input);
        std::string arg;
        
        while (iss >> arg) {
            args.push_back(arg);
        }
        
        return args;
    }
    
    // 执行命令
    bool executeCommand(const std::string& input) {
        if (input.empty()) return true;
        
        std::vector<std::string> args = parseArgs(input);
        if (args.empty()) return true;
        
        std::string command = args[0];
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
        else if (command == "启动" || command == "start") {
            debugger.start();
        }
        else if (command == "停止" || command == "stop") {
            debugger.stop();
        }
        else if (command == "继续" || command == "continue") {
            debugger.continueExecution();
        }
        else if (command == "单步" || command == "step") {
            debugger.step();
        }
        else if (command == "暂停" || command == "pause") {
            debugger.pause();
        }
        else if (command == "状态" || command == "status") {
            debugger.showStatus();
        }
        else if (command == "断点" || command == "break") {
            if (args.size() > 1) {
                try {
                    int line = std::stoi(args[1]);
                    debugger.addBreakpoint(line);
                } catch (...) {
                    std::cout << "错误: 无效的行号" << std::endl;
                }
            } else {
                std::cout << "用法: 断点 [行号]" << std::endl;
            }
        }
        else if (command == "函数断点" || command == "fbreak") {
            if (args.size() > 1) {
                debugger.addFunctionBreakpoint(args[1]);
            } else {
                std::cout << "用法: 函数断点 [函数名]" << std::endl;
            }
        }
        else if (command == "条件断点" || command == "cbreak") {
            if (args.size() > 1) {
                // 合并所有参数作为条件
                std::string condition;
                for (size_t i = 1; i < args.size(); i++) {
                    if (i > 1) condition += " ";
                    condition += args[i];
                }
                debugger.addConditionBreakpoint(condition);
            } else {
                std::cout << "用法: 条件断点 [条件表达式]" << std::endl;
            }
        }
        else if (command == "删除断点" || command == "del") {
            if (args.size() > 1) {
                try {
                    int index = std::stoi(args[1]);
                    debugger.removeBreakpoint(index);
                } catch (...) {
                    std::cout << "错误: 无效的断点编号" << std::endl;
                }
            } else {
                std::cout << "用法: 删除断点 [断点编号]" << std::endl;
            }
        }
        else if (command == "启用" || command == "enable") {
            if (args.size() > 1) {
                try {
                    int index = std::stoi(args[1]);
                    debugger.enableBreakpoint(index, true);
                } catch (...) {
                    std::cout << "错误: 无效的断点编号" << std::endl;
                }
            } else {
                std::cout << "用法: 启用 [断点编号]" << std::endl;
            }
        }
        else if (command == "禁用" || command == "disable") {
            if (args.size() > 1) {
                try {
                    int index = std::stoi(args[1]);
                    debugger.enableBreakpoint(index, false);
                } catch (...) {
                    std::cout << "错误: 无效的断点编号" << std::endl;
                }
            } else {
                std::cout << "用法: 禁用 [断点编号]" << std::endl;
            }
        }
        else if (command == "列表断点" || command == "blist") {
            debugger.listBreakpoints();
        }
        else if (command == "观察" || command == "watch") {
            if (args.size() > 1) {
                debugger.watchVariable(args[1]);
            } else {
                std::cout << "用法: 观察 [变量名]" << std::endl;
            }
        }
        else if (command == "取消观察" || command == "unwatch") {
            if (args.size() > 1) {
                debugger.unwatchVariable(args[1]);
            } else {
                std::cout << "用法: 取消观察 [变量名]" << std::endl;
            }
        }
        else if (command == "列表变量" || command == "vlist") {
            debugger.listWatchedVariables();
        }
        else if (command == "加载" || command == "load") {
            if (args.size() > 1) {
                loadFile(args[1]);
            } else {
                std::cout << "用法: 加载 [文件名]" << std::endl;
            }
        }
        else if (command == "运行" || command == "run") {
            runCurrentCode();
        }
        else if (command == "执行" || command == "exec") {
            if (args.size() > 1) {
                // 合并所有参数作为代码
                std::string code;
                for (size_t i = 1; i < args.size(); i++) {
                    if (i > 1) code += " ";
                    code += args[i];
                }
                executeCode(code);
            } else {
                std::cout << "用法: 执行 [CC语言代码]" << std::endl;
            }
        }
        else {
            std::cout << "未知命令: " << command << std::endl;
            std::cout << "输入 '帮助' 查看可用命令" << std::endl;
        }
        
        return true;
    }
    
    // 加载文件
    void loadFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "错误: 无法打开文件 " << filename << std::endl;
            return;
        }
        
        std::string sourceCode((std::istreambuf_iterator<char>(file)),
                               std::istreambuf_iterator<char>());
        file.close();
        
        try {
            Lexer lexer(sourceCode);
            Parser parser(lexer);
            currentAST = parser.parseProgram();
            
            std::cout << "文件加载成功: " << filename << std::endl;
            std::cout << "代码大小: " << sourceCode.size() << " 字符" << std::endl;
        }
        catch (const std::exception& e) {
            std::cerr << "解析错误: " << e.what() << std::endl;
            currentAST = nullptr;
        }
    }
    
    // 运行当前代码
    void runCurrentCode() {
        if (!currentAST) {
            std::cout << "错误: 没有加载的代码" << std::endl;
            std::cout << "请先使用 '加载 [文件名]' 命令加载代码" << std::endl;
            return;
        }
        
        std::cout << "开始执行代码..." << std::endl;
        debugger.start();
        
        try {
            // 这里应该将调试器与解释器连接
            // 目前先直接执行
            auto programNode = std::dynamic_pointer_cast<ProgramNode>(currentAST);
            if (programNode) {
                interpreter.executeProgram(programNode);
                std::cout << "代码执行完成" << std::endl;
            } else {
                std::cerr << "错误: 无法将AST转换为程序节点" << std::endl;
            }
        }
        catch (const std::exception& e) {
            std::cerr << "执行错误: " << e.what() << std::endl;
        }
        
        debugger.stop();
    }
    
    // 执行代码
    void executeCode(const std::string& code) {
        try {
            Lexer lexer(code);
            Parser parser(lexer);
            auto ast = parser.parseProgram();
            
            std::cout << "执行代码: " << code << std::endl;
            interpreter.executeProgram(ast);
        }
        catch (const std::exception& e) {
            std::cerr << "执行错误: " << e.what() << std::endl;
        }
    }
    
public:
    DebuggerConsole() {}
    
    // 启动控制台
    void start() {
        showWelcome();
        
        std::string input;
        bool running = true;
        
        while (running) {
            std::cout << "\n调试器> ";
            std::getline(std::cin, input);
            
            // 添加到历史记录
            if (!input.empty()) {
                commandHistory.push_back(input);
                // 限制历史记录大小
                if (commandHistory.size() > 100) {
                    commandHistory.erase(commandHistory.begin());
                }
            }
            
            running = executeCommand(input);
        }
    }
};

// 主函数
int main(int argc, char* argv[]) {
    // 设置Windows控制台为UTF-8编码
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    
    DebuggerConsole console;
    console.start();
    
    return 0;
}
