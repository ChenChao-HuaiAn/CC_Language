// 版权声明
// 版权所有 (c) 2025 陈超
// 保留所有权利
//
// 本软件及其相关文档文件（以下简称"软件"）的版权归陈超所有。
// 陈超保留所有权利，除非明确授权，否则不得复制、修改、分发或使用本软件。

#ifndef CC_EXCEPTION_H
#define CC_EXCEPTION_H

#include <string>
#include <stdexcept>

namespace CC_Exception {

// 自定义异常类，包含详细的位置信息
class CCException : public std::runtime_error {
private:
    int line;      // 行号
    int column;    // 列号
    std::string context; // 错误上下文

public:
    CCException(const std::string& message, int line = 0, int column = 0, const std::string& context = "")
        : std::runtime_error(formatMessage(message, line, column, context)), 
          line(line), column(column), context(context) {}

    int getLine() const { return line; }
    int getColumn() const { return column; }
    const std::string& getContext() const { return context; }

private:
    static std::string formatMessage(const std::string& message, int line, int column, const std::string& context) {
        std::string formatted = "错误";
        if (line > 0) {
            formatted += " 在第 " + std::to_string(line) + " 行";
            if (column > 0) {
                formatted += " 第 " + std::to_string(column) + " 列";
            }
        }
        formatted += ": " + message;
        
        if (!context.empty()) {
            formatted += "\n上下文: " + context;
        }
        
        return formatted;
    }
};

// 语法错误异常
class SyntaxError : public CCException {
public:
    SyntaxError(const std::string& message, int line = 0, int column = 0, const std::string& context = "")
        : CCException("语法错误 - " + message, line, column, context) {}
};

// 运行时错误异常
class RuntimeError : public CCException {
public:
    RuntimeError(const std::string& message, int line = 0, int column = 0, const std::string& context = "")
        : CCException("运行时错误 - " + message, line, column, context) {}
};

// 类型错误异常
class TypeError : public CCException {
public:
    TypeError(const std::string& message, int line = 0, int column = 0, const std::string& context = "")
        : CCException("类型错误 - " + message, line, column, context) {}
};

// 未定义变量错误
class UndefinedVariableError : public RuntimeError {
public:
    UndefinedVariableError(const std::string& varName, int line = 0, int column = 0, const std::string& context = "")
        : RuntimeError("未定义的变量: " + varName, line, column, context) {}
};

// 类型不匹配错误
class TypeMismatchError : public TypeError {
public:
    TypeMismatchError(const std::string& expected, const std::string& actual, int line = 0, int column = 0, const std::string& context = "")
        : TypeError("类型不匹配: 期望 " + expected + "，但得到 " + actual, line, column, context) {}
};

} // namespace CC_Exception

#endif // CC_EXCEPTION_H
