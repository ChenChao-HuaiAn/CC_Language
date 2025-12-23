// 版权声明
// 版权所有 (c) 2025 陈超
// 保留所有权利

#ifndef CC_DEBUGGER_H
#define CC_DEBUGGER_H

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <functional>
#include "ast.h"
#include "interpreter.h"

// 调试器类 - 支持断点、单步执行等调试功能
class CC_Debugger {
public:
    // 断点类型
    enum BreakpointType {
        LINE_BREAKPOINT,     // 行断点
        FUNCTION_BREAKPOINT, // 函数断点
        CONDITION_BREAKPOINT // 条件断点
    };

    // 断点信息
    struct Breakpoint {
        BreakpointType type;
        int line;                    // 行号（对于行断点）
        std::string functionName;    // 函数名（对于函数断点）
        std::string condition;       // 条件表达式（对于条件断点）
        bool enabled;
        
        Breakpoint(BreakpointType t, int l = -1, 
                  const std::string& fn = "", 
                  const std::string& cond = "")
            : type(t), line(l), functionName(fn), condition(cond), enabled(true) {}
    };

private:
    // 断点集合
    std::vector<Breakpoint> breakpoints;
    
    // 当前执行状态
    bool isRunning;
    bool isStepping;
    bool isPaused;
    
    // 当前执行位置
    int currentLine;
    std::string currentFunction;
    
    // 观察的变量
    std::set<std::string> watchedVariables;
    
    // 回调函数
    std::function<void()> onBreakpointHit;
    std::function<void()> onStepComplete;
    
    // 检查是否命中断点
    bool checkBreakpoint(int line, const std::string& functionName = "") {
        if (!isRunning) return false;
        
        for (const auto& bp : breakpoints) {
            if (!bp.enabled) continue;
            
            switch (bp.type) {
                case LINE_BREAKPOINT:
                    if (bp.line == line) {
                        return true;
                    }
                    break;
                    
                case FUNCTION_BREAKPOINT:
                    if (bp.functionName == functionName) {
                        return true;
                    }
                    break;
                    
                case CONDITION_BREAKPOINT:
                    // 条件断点需要在实际执行时检查
                    // 这里只记录，实际检查在executeCondition中
                    break;
            }
        }
        
        return false;
    }
    
public:
    CC_Debugger() 
        : isRunning(false), isStepping(false), isPaused(false),
          currentLine(-1), currentFunction("") {}
    
    // 启动调试
    void start() {
        isRunning = true;
        isPaused = false;
        std::cout << "[调试器] 调试会话已启动" << std::endl;
    }
    
    // 停止调试
    void stop() {
        isRunning = false;
        isPaused = false;
        std::cout << "[调试器] 调试会话已停止" << std::endl;
    }
    
    // 继续执行
    void continueExecution() {
        if (isPaused) {
            isPaused = false;
            std::cout << "[调试器] 继续执行" << std::endl;
        }
    }
    
    // 单步执行
    void step() {
        if (isPaused) {
            isStepping = true;
            isPaused = false;
            std::cout << "[调试器] 单步执行" << std::endl;
        }
    }
    
    // 暂停执行
    void pause() {
        if (isRunning && !isPaused) {
            isPaused = true;
            std::cout << "[调试器] 执行已暂停" << std::endl;
        }
    }
    
    // 添加断点
    void addBreakpoint(int line) {
        breakpoints.emplace_back(LINE_BREAKPOINT, line);
        std::cout << "[调试器] 在行 " << line << " 添加断点" << std::endl;
    }
    
    void addFunctionBreakpoint(const std::string& functionName) {
        breakpoints.emplace_back(FUNCTION_BREAKPOINT, -1, functionName);
        std::cout << "[调试器] 在函数 '" << functionName << "' 添加断点" << std::endl;
    }
    
    void addConditionBreakpoint(const std::string& condition) {
        breakpoints.emplace_back(CONDITION_BREAKPOINT, -1, "", condition);
        std::cout << "[调试器] 添加条件断点: " << condition << std::endl;
    }
    
    // 删除断点
    void removeBreakpoint(int index) {
        if (index >= 0 && index < breakpoints.size()) {
            std::cout << "[调试器] 删除断点 #" << index << std::endl;
            breakpoints.erase(breakpoints.begin() + index);
        }
    }
    
    // 启用/禁用断点
    void enableBreakpoint(int index, bool enable) {
        if (index >= 0 && index < breakpoints.size()) {
            breakpoints[index].enabled = enable;
            std::cout << "[调试器] 断点 #" << index << " " 
                      << (enable ? "已启用" : "已禁用") << std::endl;
        }
    }
    
    // 列出所有断点
    void listBreakpoints() {
        std::cout << "\n=== 断点列表 ===" << std::endl;
        if (breakpoints.empty()) {
            std::cout << "没有设置断点" << std::endl;
            return;
        }
        
        for (size_t i = 0; i < breakpoints.size(); i++) {
            const auto& bp = breakpoints[i];
            std::cout << "#" << i << ": ";
            
            switch (bp.type) {
                case LINE_BREAKPOINT:
                    std::cout << "行断点 - 行 " << bp.line;
                    break;
                case FUNCTION_BREAKPOINT:
                    std::cout << "函数断点 - 函数 '" << bp.functionName << "'";
                    break;
                case CONDITION_BREAKPOINT:
                    std::cout << "条件断点 - 条件: " << bp.condition;
                    break;
            }
            
            std::cout << " [" << (bp.enabled ? "启用" : "禁用") << "]" << std::endl;
        }
    }
    
    // 添加观察变量
    void watchVariable(const std::string& varName) {
        watchedVariables.insert(varName);
        std::cout << "[调试器] 开始观察变量: " << varName << std::endl;
    }
    
    // 移除观察变量
    void unwatchVariable(const std::string& varName) {
        watchedVariables.erase(varName);
        std::cout << "[调试器] 停止观察变量: " << varName << std::endl;
    }
    
    // 列出观察变量
    void listWatchedVariables() {
        std::cout << "\n=== 观察变量列表 ===" << std::endl;
        if (watchedVariables.empty()) {
            std::cout << "没有观察的变量" << std::endl;
            return;
        }
        
        for (const auto& var : watchedVariables) {
            std::cout << "- " << var << std::endl;
        }
    }
    
    // 设置断点命中回调
    void setOnBreakpointHit(std::function<void()> callback) {
        onBreakpointHit = callback;
    }
    
    // 设置单步完成回调
    void setOnStepComplete(std::function<void()> callback) {
        onStepComplete = callback;
    }
    
    // 在执行前调用（由解释器调用）
    void beforeExecute(int line, const std::string& functionName = "") {
        currentLine = line;
        currentFunction = functionName;
        
        // 检查是否命中断点
        if (checkBreakpoint(line, functionName)) {
            isPaused = true;
            std::cout << "\n[调试器] 命中断点 - ";
            if (!functionName.empty()) {
                std::cout << "函数: " << functionName << ", ";
            }
            std::cout << "行: " << line << std::endl;
            
            if (onBreakpointHit) {
                onBreakpointHit();
            }
        }
        
        // 检查是否单步执行
        if (isStepping) {
            isStepping = false;
            isPaused = true;
            std::cout << "\n[调试器] 单步执行完成 - 行: " << line << std::endl;
            
            if (onStepComplete) {
                onStepComplete();
            }
        }
    }
    
    // 在执行后调用（由解释器调用）
    void afterExecute() {
        // 可以在这里添加执行后的处理
    }
    
    // 获取当前状态
    bool isDebugging() const { return isRunning; }
    bool isPausedNow() const { return isPaused; }
    int getCurrentLine() const { return currentLine; }
    std::string getCurrentFunction() const { return currentFunction; }
    
    // 显示当前状态
    void showStatus() {
        std::cout << "\n=== 调试器状态 ===" << std::endl;
        std::cout << "运行状态: " << (isRunning ? "运行中" : "已停止") << std::endl;
        std::cout << "暂停状态: " << (isPaused ? "已暂停" : "运行中") << std::endl;
        std::cout << "当前位置: ";
        if (!currentFunction.empty()) {
            std::cout << "函数 " << currentFunction << ", ";
        }
        std::cout << "行 " << currentLine << std::endl;
        std::cout << "断点数量: " << breakpoints.size() << std::endl;
        std::cout << "观察变量: " << watchedVariables.size() << std::endl;
    }
};

#endif // CC_DEBUGGER_H
