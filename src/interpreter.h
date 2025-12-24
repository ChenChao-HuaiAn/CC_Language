// 版权声明
// 版权所有 (c) 2025 陈超
// 保留所有权利
//
// 本软件及其相关文档文件（以下简称"软件"）的版权归陈超所有。
// 陈超保留所有权利，除非明确授权，否则不得复制、修改、分发或使用本软件。

#ifndef INTERPRETER_H
#define INTERPRETER_H

#include "ast.h"
#include "cc_exception.h"
#include <map>
#include <string>
#include <memory>
#include <vector>
#include <variant>
#include <functional>
#include <cmath>
#include <sstream>
#include <iomanip>

// 前向声明
class VariableValue;
class StandardLibrary;

// 作用域类
class Scope {
private:
    std::map<std::string, VariableValue> variables;
    Scope* parent;
    
public:
    Scope(Scope* p = nullptr) : parent(p) {}
    
    VariableValue getVariable(const std::string& name);
    
    void setVariable(const std::string& name, const VariableValue& value);
    
    // 声明变量（总是在当前作用域中创建，即使外层作用域中有同名变量）
    void declareVariable(const std::string& name, const VariableValue& value);
    
    bool hasVariable(const std::string& name) const;
    
    void clear();
};

// 统一的变量值类型
class VariableValue {
public:
    enum Type {
        NUMBER,
        STRING,
        BOOL,
        ARRAY,
        STRUCT,
        UNDEFINED
    };

    Type type;
    
    // 使用variant存储不同类型的值
    std::variant<double, std::string, bool, std::vector<VariableValue>, std::map<std::string, VariableValue>> value;

    // 构造函数
    VariableValue() : type(UNDEFINED), value(0.0) {}
    VariableValue(double num) : type(NUMBER), value(num) {}
    VariableValue(const std::string& str) : type(STRING), value(str) {}
    VariableValue(const char* str) : type(STRING), value(std::string(str)) {}  // 添加const char*构造函数
    VariableValue(bool b) : type(BOOL), value(b) {}
    VariableValue(const std::vector<VariableValue>& arr) : type(ARRAY), value(arr) {}
    VariableValue(const std::map<std::string, VariableValue>& structValue) : type(STRUCT), value(structValue) {}

    // 获取值的方法（严格类型检查，失败时抛出异常）
    double getNumber() const {
        if (type != NUMBER) throw CC_Exception::TypeError("变量不是数值类型");
        return std::get<double>(this->value);
    }

    std::string getString() const {
        if (type != STRING) throw CC_Exception::TypeError("变量不是字符串类型");
        return std::get<std::string>(this->value);
    }

    bool getBool() const {
        if (type != BOOL) throw CC_Exception::TypeError("变量不是布尔类型");
        return std::get<bool>(this->value);
    }

    std::vector<VariableValue> getArray() const {
        if (type != ARRAY) throw CC_Exception::TypeError("变量不是数组类型");
        return std::get<std::vector<VariableValue>>(this->value);
    }

    std::map<std::string, VariableValue> getStruct() const {
        if (type != STRUCT) throw CC_Exception::TypeError("变量不是结构体类型");
        return std::get<std::map<std::string, VariableValue>>(this->value);
    }

    // 安全的类型转换方法（失败时返回默认值）
    double tryGetNumber(double defaultValue = 0.0) const {
        if (type == NUMBER) return std::get<double>(this->value);
        if (type == BOOL) return std::get<bool>(this->value) ? 1.0 : 0.0;
        if (type == STRING) {
            try {
                return std::stod(std::get<std::string>(this->value));
            } catch (...) {
                return defaultValue;
            }
        }
        return defaultValue;
    }

    std::string tryGetString(const std::string& defaultValue = "") const {
        if (type == STRING) return std::get<std::string>(this->value);
        if (type == NUMBER) return toString(); // 使用修复后的toString方法
        if (type == BOOL) return std::get<bool>(this->value) ? "true" : "false"; // 使用英文避免编码问题
        if (type == ARRAY) {
            auto arr = std::get<std::vector<VariableValue>>(this->value);
            std::string result = "[";
            for (size_t i = 0; i < arr.size(); i++) {
                result += arr[i].toString();
                if (i < arr.size() - 1) result += ", ";
            }
            result += "]";
            return result;
        }
        return defaultValue;
    }

    bool tryGetBool(bool defaultValue = false) const {
        if (type == BOOL) return std::get<bool>(this->value);
        if (type == NUMBER) return std::get<double>(this->value) != 0;
        if (type == STRING) {
            std::string str = std::get<std::string>(this->value);
            return !str.empty() && str != "0" && str != "假" && str != "false";
        }
        return defaultValue;
    }

    std::vector<VariableValue> tryGetArray(const std::vector<VariableValue>& defaultValue = {}) const {
        if (type == ARRAY) return std::get<std::vector<VariableValue>>(this->value);
        return defaultValue;
    }

    std::map<std::string, VariableValue> tryGetStruct(const std::map<std::string, VariableValue>& defaultValue = {}) const {
        if (type == STRUCT) return std::get<std::map<std::string, VariableValue>>(this->value);
        return defaultValue;
    }

    // 类型转换方法（尝试转换，失败时抛出异常）
    VariableValue convertToNumber() const {
        if (type == NUMBER) return *this;
        if (type == BOOL) return VariableValue(std::get<bool>(this->value) ? 1.0 : 0.0);
        if (type == STRING) {
            try {
                return VariableValue(std::stod(std::get<std::string>(this->value)));
            } catch (...) {
                throw CC_Exception::TypeError("无法将字符串转换为数值: " + std::get<std::string>(this->value));
            }
        }
        throw CC_Exception::TypeError("无法转换为数值类型");
    }

    VariableValue convertToString() const {
        if (type == STRING) return *this;
        return VariableValue(toString());
    }

    VariableValue convertToBool() const {
        if (type == BOOL) return *this;
        if (type == NUMBER) return VariableValue(std::get<double>(this->value) != 0);
        if (type == STRING) {
            std::string str = std::get<std::string>(this->value);
            return VariableValue(!str.empty() && str != "0" && str != "假" && str != "false");
        }
        throw CC_Exception::TypeError("无法转换为布尔类型");
    }

    // 转换为字符串表示
    std::string toString() const {
        switch (type) {
            case NUMBER: {
                double num = std::get<double>(this->value);
                std::stringstream ss;
                
                // 检查是否是整数（没有小数部分）
                double intPart;
                double fracPart = std::modf(num, &intPart);
                
                if (std::abs(fracPart) < 1e-12) {
                    // 是整数，输出不带小数点的格式
                    return std::to_string(static_cast<long long>(intPart));
                } else {
                    // 是小数，使用更智能的格式化
                    // 首先尝试默认输出
                    ss << num;
                    std::string defaultStr = ss.str();
                    
                    // 如果默认输出包含科学计数法，使用固定精度
                    if (defaultStr.find('e') != std::string::npos || defaultStr.find('E') != std::string::npos) {
                        ss.str("");
                        ss.clear();
                        ss << std::fixed << std::setprecision(15) << num;
                        defaultStr = ss.str();
                    }
                    
                    // 移除末尾多余的0
                    size_t dotPos = defaultStr.find('.');
                    if (dotPos != std::string::npos) {
                        // 移除末尾的0
                        while (defaultStr.size() > dotPos + 1 && defaultStr.back() == '0') {
                            defaultStr.pop_back();
                        }
                        // 如果小数点后没有数字了，移除小数点
                        if (!defaultStr.empty() && defaultStr.back() == '.') {
                            defaultStr.pop_back();
                        }
                    }
                    
                    return defaultStr;
                }
            }
            case STRING: return std::get<std::string>(this->value);
            case BOOL: return std::get<bool>(this->value) ? "true" : "false"; // 使用英文避免编码问题
            case ARRAY: {
                auto arr = std::get<std::vector<VariableValue>>(this->value);
                std::string result = "[";
                for (size_t i = 0; i < arr.size(); i++) {
                    result += arr[i].toString();
                    if (i < arr.size() - 1) result += ", ";
                }
                result += "]";
                return result;
            }
            case STRUCT: {
                auto structData = std::get<std::map<std::string, VariableValue>>(this->value);
                std::string result = "{";
                size_t i = 0;
                for (const auto& [key, value] : structData) {
                    result += key + ": " + value.toString();
                    if (i < structData.size() - 1) result += ", ";
                    i++;
                }
                result += "}";
                return result;
            }
            case UNDEFINED: return "未定义";
        }
        return "未知类型";
    }

    // 类型检查
    bool isNumber() const { return type == NUMBER; }
    bool isString() const { return type == STRING; }
    bool isBool() const { return type == BOOL; }
    bool isArray() const { return type == ARRAY; }
    bool isStruct() const { return type == STRUCT; }
    bool isUndefined() const { return type == UNDEFINED; }

    // 获取类型名称
    std::string getTypeName() const {
        switch (type) {
            case NUMBER: return "数值";
            case STRING: return "字符串";
            case BOOL: return "布尔";
            case ARRAY: return "数组";
            case STRUCT: return "结构体";
            case UNDEFINED: return "未定义";
        }
        return "未知";
    }
};

// 内置函数类型定义
using BuiltinFunction = std::function<VariableValue(const std::vector<VariableValue>&)>;

// 函数信息结构
struct FunctionInfo {
    std::string returnType;
    std::vector<std::pair<std::string, std::string>> parameters; // 参数类型和名称对
    std::shared_ptr<ProgramNode> body;
    BuiltinFunction builtinFunc; // 内置函数指针，如果是内置函数
    
    FunctionInfo() : builtinFunc(nullptr) {}
    FunctionInfo(const std::string& retType, 
                const std::vector<std::pair<std::string, std::string>>& params,
                std::shared_ptr<ProgramNode> b)
        : returnType(retType), parameters(params), body(b), builtinFunc(nullptr) {}
    
    // 内置函数构造函数
    FunctionInfo(BuiltinFunction func,
                const std::string& retType = "",
                const std::vector<std::pair<std::string, std::string>>& params = {})
        : returnType(retType), parameters(params), body(nullptr), builtinFunc(func) {}
    
    // 检查是否是内置函数
    bool isBuiltin() const { return builtinFunc != nullptr; }
};

// 结构体成员定义
struct StructMember {
    std::string type;
    std::string name;
    VariableValue defaultValue;
};

// 结构体方法定义
struct StructMethod {
    std::string returnType;
    std::string name;
    std::vector<std::pair<std::string, std::string>> parameters; // 参数类型和名称对
    std::shared_ptr<ProgramNode> body;
};

// 结构体定义
struct StructDefinition {
    std::string name;
    std::vector<StructMember> members;
    std::vector<StructMethod> methods;
};

// 解释器
class Interpreter {
private:
    // 作用域栈
    std::vector<std::shared_ptr<Scope>> scopeStack;
    
    // 函数存储空间
    std::map<std::string, FunctionInfo> functions;
    
    // 结构体定义存储空间
    std::map<std::string, StructDefinition> structDefinitions;
    
    // 最后一个表达式的结果
    VariableValue lastResult;
    
    // 是否在函数内部执行
    bool inFunction;

public:
    // 构造函数
    Interpreter();
    
    // 执行AST节点
    void execute(const std::shared_ptr<ASTNode>& node);
    
    // 执行程序
    virtual void executeProgram(const std::shared_ptr<ProgramNode>& program);
    
    // 获取最后一个表达式的结果
    VariableValue getLastResult() const { return lastResult; }
    
    // 注册内置函数
    void registerBuiltinFunction(const std::string& name, 
                                 BuiltinFunction func,
                                 const std::string& returnType = "",
                                 const std::vector<std::pair<std::string, std::string>>& params = {});

private:
    // 作用域管理
    void pushScope();
    void popScope();
    std::shared_ptr<Scope> currentScope() const;
    
    // 执行语句
    void executeStatement(const std::shared_ptr<ASTNode>& node);

    // 执行打印语句
    void executePrint(const std::shared_ptr<PrintNode>& node);

    // 执行变量声明
    void executeVariableDeclaration(const std::shared_ptr<VariableDeclarationNode>& node);

    // 执行赋值语句
    void executeAssignment(const std::shared_ptr<AssignmentNode>& node);

    // 执行条件语句
    void executeIf(const std::shared_ptr<IfNode>& node);

    // 执行while循环
    void executeWhileLoop(const std::shared_ptr<WhileLoopNode>& node);

    // 执行for循环
    void executeForLoop(const std::shared_ptr<ForLoopNode>& node);

    // 执行函数声明
    void executeFunctionDeclaration(const std::shared_ptr<FunctionDeclarationNode>& node);

    // 执行返回语句
    VariableValue executeReturn(const std::shared_ptr<ReturnNode>& node);

    // 执行函数调用
    VariableValue executeFunctionCall(const std::shared_ptr<FunctionCallNode>& node);

    // 执行结构体声明
    void executeStructDeclaration(const std::shared_ptr<StructDeclarationNode>& node);

    // 执行成员赋值
    void executeMemberAssignment(const std::shared_ptr<MemberAssignmentNode>& node);

    // 将表达式求值为VariableValue
    VariableValue evaluate(const std::shared_ptr<ASTNode>& node);

    // 将表达式求值为数值（兼容性）
    double evaluateNumber(const std::shared_ptr<ASTNode>& node);

    // 将表达式求值为字符串（兼容性）
    std::string evaluateString(const std::shared_ptr<ASTNode>& node);

    // 获取变量值
    VariableValue getVariable(const std::string& name) const;

    // 设置变量值
    void setVariable(const std::string& name, const VariableValue& value);

    // 检查变量是否存在
    bool hasVariable(const std::string& name) const;

    // 检查函数是否存在
    bool hasFunction(const std::string& name) const;

    // 获取函数信息
    FunctionInfo getFunction(const std::string& name) const;

    // 设置函数信息
    void setFunction(const std::string& name, const FunctionInfo& funcInfo);
};

#endif // INTERPRETER_H
