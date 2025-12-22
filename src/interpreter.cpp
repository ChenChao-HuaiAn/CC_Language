#include "interpreter.h"
#include <iostream>
#include <stdexcept>

using namespace CC_Exception;

// 辅助函数：获取变量值
VariableValue Interpreter::getVariable(const std::string& name) const {
    auto it = variables.find(name);
    if (it != variables.end()) {
        return it->second;
    }
    throw UndefinedVariableError(name);
}

// 辅助函数：设置变量值
void Interpreter::setVariable(const std::string& name, const VariableValue& value) {
    variables[name] = value;
}

// 辅助函数：检查变量是否存在
bool Interpreter::hasVariable(const std::string& name) const {
    return variables.find(name) != variables.end();
}

// 执行AST节点
void Interpreter::execute(const std::shared_ptr<ASTNode>& node) {
    if (auto programNode = std::dynamic_pointer_cast<ProgramNode>(node)) {
        for (const auto& stmt : programNode->statements) {
            executeStatement(stmt);
        }
    } else {
        executeStatement(node);
    }
}

// 执行程序
void Interpreter::executeProgram(const std::shared_ptr<ProgramNode>& program) {
    for (const auto& stmt : program->statements) {
        executeStatement(stmt);
    }
}

// 执行语句
void Interpreter::executeStatement(const std::shared_ptr<ASTNode>& node) {
    // 动态类型转换和执行
    if (auto printNode = std::dynamic_pointer_cast<PrintNode>(node)) {
        executePrint(printNode);
    }
    else if (auto varDeclNode = std::dynamic_pointer_cast<VariableDeclarationNode>(node)) {
        executeVariableDeclaration(varDeclNode);
    }
    else if (auto assignNode = std::dynamic_pointer_cast<AssignmentNode>(node)) {
        executeAssignment(assignNode);
    }
    else if (auto ifNode = std::dynamic_pointer_cast<IfNode>(node)) {
        executeIf(ifNode);
    }
    else if (auto whileNode = std::dynamic_pointer_cast<WhileLoopNode>(node)) {
        executeWhileLoop(whileNode);
    }
    else if (auto forNode = std::dynamic_pointer_cast<ForLoopNode>(node)) {
        executeForLoop(forNode);
    }
    else if (auto funcDeclNode = std::dynamic_pointer_cast<FunctionDeclarationNode>(node)) {
        executeFunctionDeclaration(funcDeclNode);
    }
    else if (auto returnNode = std::dynamic_pointer_cast<ReturnNode>(node)) {
        // 返回语句应该在函数内部执行，这里直接求值并存储结果
        lastResult = executeReturn(returnNode);
    }
    else if (auto programNode = std::dynamic_pointer_cast<ProgramNode>(node)) {
        executeProgram(programNode);
    }
    else {
        // 处理表达式语句：计算表达式并将结果存储在lastResult中
        lastResult = evaluate(node);
    }
}

// 执行打印语句
void Interpreter::executePrint(const std::shared_ptr<PrintNode>& node) {
    VariableValue value = evaluate(node->expression);
    std::cout << value.toString() << std::endl;
}

// 执行变量声明
void Interpreter::executeVariableDeclaration(const std::shared_ptr<VariableDeclarationNode>& node) {
    if (node->value) {
        VariableValue value = evaluate(node->value);
        setVariable(node->name, value);
    } else {
        // 根据类型设置默认值
        if (node->type == "整数" || node->type == "小数") {
            setVariable(node->name, VariableValue(0.0));
        }
        else if (node->type == "字符串") {
            setVariable(node->name, VariableValue(""));
        }
        else if (node->type == "布尔") {
            setVariable(node->name, VariableValue(false));
        }
    }
}

// 执行赋值语句
void Interpreter::executeAssignment(const std::shared_ptr<AssignmentNode>& node) {
    VariableValue value = evaluate(node->value);
    setVariable(node->name, value);
}

// 执行条件语句
void Interpreter::executeIf(const std::shared_ptr<IfNode>& node) {
    VariableValue conditionValue = evaluate(node->condition);
    bool conditionResult = false;
    
    if (conditionValue.isBool()) {
        conditionResult = conditionValue.getBool();
    } else if (conditionValue.isNumber()) {
        conditionResult = conditionValue.getNumber() != 0;
    } else {
        throw TypeError("条件表达式必须是布尔或数值类型");
    }
    
    if (conditionResult) {
        execute(node->ifBranch);
    }
    else if (node->elseBranch) {
        execute(node->elseBranch);
    }
}

// 执行while循环
void Interpreter::executeWhileLoop(const std::shared_ptr<WhileLoopNode>& node) {
    while (true) {
        VariableValue conditionValue = evaluate(node->condition);
        bool conditionResult = false;
        
        if (conditionValue.isBool()) {
            conditionResult = conditionValue.getBool();
        } else if (conditionValue.isNumber()) {
            conditionResult = conditionValue.getNumber() != 0;
        } else {
            throw TypeError("循环条件必须是布尔或数值类型");
        }
        
        if (!conditionResult) {
            break;
        }
        
        executeProgram(node->loopBody);
    }
}

// 执行for循环
void Interpreter::executeForLoop(const std::shared_ptr<ForLoopNode>& node) {
    // 执行初始化
    if (node->initialization) {
        executeStatement(node->initialization);
    }
    
    // 执行循环
    while (true) {
        // 检查条件
        if (node->condition) {
            VariableValue conditionValue = evaluate(node->condition);
            bool conditionResult = false;
            
            if (conditionValue.isBool()) {
                conditionResult = conditionValue.getBool();
            } else if (conditionValue.isNumber()) {
                conditionResult = conditionValue.getNumber() != 0;
            } else {
                throw TypeError("循环条件必须是布尔或数值类型");
            }
            
            if (!conditionResult) {
                break;
            }
        }
        
        // 执行循环体
        executeProgram(node->loopBody);
        
        // 执行递增
        if (node->increment) {
            executeStatement(node->increment);
        }
    }
}

// 将表达式求值为VariableValue
VariableValue Interpreter::evaluate(const std::shared_ptr<ASTNode>& node) {
    if (auto numberNode = std::dynamic_pointer_cast<NumberNode>(node)) {
        return VariableValue(numberNode->value);
    }
    else if (auto stringNode = std::dynamic_pointer_cast<StringNode>(node)) {
        return VariableValue(stringNode->value);
    }
    else if (auto boolNode = std::dynamic_pointer_cast<BoolNode>(node)) {
        return VariableValue(boolNode->value);
    }
    else if (auto identifierNode = std::dynamic_pointer_cast<IdentifierNode>(node)) {
        return getVariable(identifierNode->name);
    }
    else if (auto funcCallNode = std::dynamic_pointer_cast<FunctionCallNode>(node)) {
        return executeFunctionCall(funcCallNode);
    }
    else if (auto binOpNode = std::dynamic_pointer_cast<BinaryOperationNode>(node)) {
        // 处理逻辑运算符（短路求值）
        if (binOpNode->op == "与" || binOpNode->op == "或") {
            // 先计算左操作数
            VariableValue leftValue = evaluate(binOpNode->left);
            
            // 转换为布尔值
            bool leftBool = false;
            if (leftValue.isBool()) {
                leftBool = leftValue.getBool();
            } else if (leftValue.isNumber()) {
                leftBool = leftValue.getNumber() != 0;
            } else if (leftValue.isString()) {
                leftBool = !leftValue.getString().empty();
            } else {
                throw TypeError("逻辑运算符的操作数必须是布尔、数值或字符串类型");
            }
            
            // 短路求值
            if (binOpNode->op == "与") {
                // 与运算：如果左操作数为假，直接返回假，不计算右操作数
                if (!leftBool) {
                    return VariableValue(false);
                }
            } else if (binOpNode->op == "或") {
                // 或运算：如果左操作数为真，直接返回真，不计算右操作数
                if (leftBool) {
                    return VariableValue(true);
                }
            }
            
            // 需要计算右操作数的情况
            VariableValue rightValue = evaluate(binOpNode->right);
            
            // 转换为布尔值
            bool rightBool = false;
            if (rightValue.isBool()) {
                rightBool = rightValue.getBool();
            } else if (rightValue.isNumber()) {
                rightBool = rightValue.getNumber() != 0;
            } else if (rightValue.isString()) {
                rightBool = !rightValue.getString().empty();
            } else {
                throw TypeError("逻辑运算符的操作数必须是布尔、数值或字符串类型");
            }
            
            // 执行逻辑运算
            if (binOpNode->op == "与") {
                return VariableValue(leftBool && rightBool);
            } else if (binOpNode->op == "或") {
                return VariableValue(leftBool || rightBool);
            }
        }
        // 处理"非"运算符（一元运算符）
        else if (binOpNode->op == "非") {
            // "非"运算符的左操作数为nullptr，只计算右操作数
            if (binOpNode->left != nullptr) {
                throw RuntimeError("非运算符应该只有一个操作数");
            }
            
            VariableValue operandValue = evaluate(binOpNode->right);
            
            // 转换为布尔值
            bool operandBool = false;
            if (operandValue.isBool()) {
                operandBool = operandValue.getBool();
            } else if (operandValue.isNumber()) {
                operandBool = operandValue.getNumber() != 0;
            } else if (operandValue.isString()) {
                operandBool = !operandValue.getString().empty();
            } else {
                throw TypeError("非运算符的操作数必须是布尔、数值或字符串类型");
            }
            
            // 取反
            return VariableValue(!operandBool);
        }
        else {
            // 处理其他二元运算符（算术和比较运算符）
            VariableValue leftValue = evaluate(binOpNode->left);
            VariableValue rightValue = evaluate(binOpNode->right);
            
            // 算术运算符
            if (binOpNode->op == "+") {
                if (leftValue.isNumber() && rightValue.isNumber()) {
                    return VariableValue(leftValue.getNumber() + rightValue.getNumber());
                } else if (leftValue.isString() || rightValue.isString()) {
                    return VariableValue(leftValue.toString() + rightValue.toString());
                }
            }
            if (binOpNode->op == "-") {
                if (leftValue.isNumber() && rightValue.isNumber()) {
                    return VariableValue(leftValue.getNumber() - rightValue.getNumber());
                }
            }
            if (binOpNode->op == "*") {
                if (leftValue.isNumber() && rightValue.isNumber()) {
                    return VariableValue(leftValue.getNumber() * rightValue.getNumber());
                }
            }
            if (binOpNode->op == "/") {
                if (leftValue.isNumber() && rightValue.isNumber()) {
                    double right = rightValue.getNumber();
                    return VariableValue(right != 0 ? leftValue.getNumber() / right : 0);
                }
            }
            
            // 比较运算符（返回布尔值）
            if (binOpNode->op == ">") {
                if (leftValue.isNumber() && rightValue.isNumber()) {
                    return VariableValue(leftValue.getNumber() > rightValue.getNumber());
                }
            }
            if (binOpNode->op == "<") {
                if (leftValue.isNumber() && rightValue.isNumber()) {
                    return VariableValue(leftValue.getNumber() < rightValue.getNumber());
                }
            }
            if (binOpNode->op == ">=") {
                if (leftValue.isNumber() && rightValue.isNumber()) {
                    return VariableValue(leftValue.getNumber() >= rightValue.getNumber());
                }
            }
            if (binOpNode->op == "<=") {
                if (leftValue.isNumber() && rightValue.isNumber()) {
                    return VariableValue(leftValue.getNumber() <= rightValue.getNumber());
                }
            }
            if (binOpNode->op == "==") {
                return VariableValue(leftValue.toString() == rightValue.toString());
            }
            if (binOpNode->op == "!=") {
                return VariableValue(leftValue.toString() != rightValue.toString());
            }
            
            throw RuntimeError("未知的运算符: " + binOpNode->op);
        }
    }
    else {
        throw RuntimeError("无法求值的表达式类型");
    }
    
    // 永远不会执行到这里，但为了消除编译器警告
    return VariableValue(0.0);
}

// 将表达式求值为数值（兼容性）
double Interpreter::evaluateNumber(const std::shared_ptr<ASTNode>& node) {
    VariableValue value = evaluate(node);
    if (value.isNumber()) {
        return value.getNumber();
    } else if (value.isBool()) {
        return value.getBool() ? 1.0 : 0.0;
    } else {
        throw TypeError("表达式不是数值类型");
    }
}

// 将表达式求值为字符串（兼容性）
std::string Interpreter::evaluateString(const std::shared_ptr<ASTNode>& node) {
    VariableValue value = evaluate(node);
    return value.toString();
}

// 检查函数是否存在
bool Interpreter::hasFunction(const std::string& name) const {
    return functions.find(name) != functions.end();
}

// 获取函数信息
FunctionInfo Interpreter::getFunction(const std::string& name) const {
    auto it = functions.find(name);
    if (it != functions.end()) {
        return it->second;
    }
    throw RuntimeError("未定义的函数: " + name);
}

// 设置函数信息
void Interpreter::setFunction(const std::string& name, const FunctionInfo& funcInfo) {
    functions[name] = funcInfo;
}

// 执行函数声明
void Interpreter::executeFunctionDeclaration(const std::shared_ptr<FunctionDeclarationNode>& node) {
    // 提取参数信息
    std::vector<std::pair<std::string, std::string>> params;
    for (const auto& param : node->parameters) {
        params.push_back({param->type, param->name});
    }
    
    // 创建函数信息并存储
    FunctionInfo funcInfo(node->returnType, params, node->body);
    setFunction(node->name, funcInfo);
}

// 执行返回语句
VariableValue Interpreter::executeReturn(const std::shared_ptr<ReturnNode>& node) {
    if (node->value) {
        return evaluate(node->value);
    }
    // 如果没有返回值，返回未定义值
    return VariableValue();
}

// 执行函数调用
VariableValue Interpreter::executeFunctionCall(const std::shared_ptr<FunctionCallNode>& node) {
    // 检查函数是否存在
    if (!hasFunction(node->name)) {
        throw RuntimeError("未定义的函数: " + node->name);
    }
    
    // 获取函数信息
    FunctionInfo funcInfo = getFunction(node->name);
    
    // 检查参数数量是否匹配
    if (node->arguments.size() != funcInfo.parameters.size()) {
        throw RuntimeError("函数 " + node->name + " 期望 " + 
                          std::to_string(funcInfo.parameters.size()) + 
                          " 个参数，但提供了 " + 
                          std::to_string(node->arguments.size()) + " 个");
    }
    
    // 保存当前变量状态（用于恢复）
    std::map<std::string, VariableValue> savedVariables = variables;
    
    try {
        // 清空当前作用域，为函数参数创建新作用域
        variables.clear();
        
        // 计算参数值并设置到函数作用域中
        for (size_t i = 0; i < node->arguments.size(); i++) {
            VariableValue argValue = evaluate(node->arguments[i]);
            std::string paramName = funcInfo.parameters[i].second;
            setVariable(paramName, argValue);
        }
        
        // 执行函数体
        executeProgram(funcInfo.body);
        
        // 恢复之前的变量状态
        variables = savedVariables;
        
        // 返回最后一个表达式的结果（如果有）
        return lastResult;
    }
    catch (...) {
        // 发生异常时恢复变量状态
        variables = savedVariables;
        throw;
    }
}
