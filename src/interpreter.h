#ifndef INTERPRETER_H
#define INTERPRETER_H

#include "ast.h"
#include "cc_exception.h"
#include <map>
#include <string>
#include <memory>
#include <vector>
#include <variant>

// 统一的变量值类型
class VariableValue {
public:
    enum Type {
        NUMBER,
        STRING,
        BOOL,
        ARRAY,
        UNDEFINED
    };

    Type type;
    
    // 使用variant存储不同类型的值
    std::variant<double, std::string, bool, std::vector<VariableValue>> value;

    // 构造函数
    VariableValue() : type(UNDEFINED), value(0.0) {}
    VariableValue(double num) : type(NUMBER), value(num) {}
    VariableValue(const std::string& str) : type(STRING), value(str) {}
    VariableValue(bool b) : type(BOOL), value(b) {}
    VariableValue(const std::vector<VariableValue>& arr) : type(ARRAY), value(arr) {}

    // 获取值的方法
    double getNumber() const {
        if (type != NUMBER) throw CC_Exception::TypeError("变量不是数值类型");
        return std::get<double>(value);
    }

    std::string getString() const {
        if (type != STRING) throw CC_Exception::TypeError("变量不是字符串类型");
        return std::get<std::string>(value);
    }

    bool getBool() const {
        if (type != BOOL) throw CC_Exception::TypeError("变量不是布尔类型");
        return std::get<bool>(value);
    }

    std::vector<VariableValue> getArray() const {
        if (type != ARRAY) throw CC_Exception::TypeError("变量不是数组类型");
        return std::get<std::vector<VariableValue>>(value);
    }

    // 转换为字符串表示
    std::string toString() const {
        switch (type) {
            case NUMBER: return std::to_string(std::get<double>(value));
            case STRING: return std::get<std::string>(value);
            case BOOL: return std::get<bool>(value) ? "真" : "假";
            case ARRAY: {
                auto arr = std::get<std::vector<VariableValue>>(value);
                std::string result = "[";
                for (size_t i = 0; i < arr.size(); i++) {
                    result += arr[i].toString();
                    if (i < arr.size() - 1) result += ", ";
                }
                result += "]";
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
    bool isUndefined() const { return type == UNDEFINED; }
};

// 解释器
class Interpreter {
private:
    // 统一的变量存储空间
    std::map<std::string, VariableValue> variables;
    
    // 最后一个表达式的结果
    VariableValue lastResult;

public:
    // 构造函数
    Interpreter() : lastResult(VariableValue()) {}
    
    // 执行AST节点
    void execute(const std::shared_ptr<ASTNode>& node);
    
    // 执行程序
    void executeProgram(const std::shared_ptr<ProgramNode>& program);
    
    // 获取最后一个表达式的结果
    VariableValue getLastResult() const { return lastResult; }

private:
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
};

#endif // INTERPRETER_H
