// 版权声明
// 版权所有 (c) 2025 陈超
// 保留所有权利
//
// 本软件及其相关文档文件（以下简称"软件"）的版权归陈超所有。
// 陈超保留所有权利，除非明确授权，否则不得复制、修改、分发或使用本软件。

#ifndef CC_DEBUG_H
#define CC_DEBUG_H

#include <iostream>

// 编译时调试开关
// 定义 CC_DEBUG 宏来启用编译时调试输出
// 可以在编译时通过 -DCC_DEBUG 来启用
#ifdef CC_DEBUG
    #define CC_DEBUG_ENABLED 1
#else
    #define CC_DEBUG_ENABLED 0
#endif

// 运行时调试标志
namespace CC_Debug {
    // 全局调试标志，可以在运行时控制
    extern bool runtimeDebugEnabled;
    
    // 设置运行时调试标志
    void setDebugEnabled(bool enabled);
    
    // 检查是否应该输出调试信息
    inline bool isDebugEnabled() {
        return CC_DEBUG_ENABLED || runtimeDebugEnabled;
    }
    
    // 调试输出宏
    #define DEBUG_OUTPUT(stream) if (CC_Debug::isDebugEnabled()) { stream; }
    
    // 具体的调试输出宏
    #define DEBUG_LOG(msg) DEBUG_OUTPUT(std::cout << "[DEBUG] " << msg << std::endl)
    #define DEBUG_LOG_VAR(var) DEBUG_OUTPUT(std::cout << "[DEBUG] " << #var << " = " << var << std::endl)
    #define DEBUG_LOG_FUNC() DEBUG_OUTPUT(std::cout << "[DEBUG] " << __FUNCTION__ << " called" << std::endl)
    #define DEBUG_LOG_FUNC_WITH_ARGS(...) DEBUG_OUTPUT(std::cout << "[DEBUG] " << __FUNCTION__ << " called with args: " << __VA_ARGS__ << std::endl)
    
    // AST打印控制
    #define DEBUG_AST_PRINT(ast) if (CC_Debug::isDebugEnabled()) { if (ast) ast->print(0); }
    
    // 解析成功消息
    #define DEBUG_PARSE_SUCCESS() DEBUG_OUTPUT(std::cout << "Parse successful! AST:" << std::endl)
    
    // 执行结果消息
    #define DEBUG_EXECUTION_RESULT() DEBUG_OUTPUT(std::cout << std::endl << "Execution result:" << std::endl)
}

#endif // CC_DEBUG_H
