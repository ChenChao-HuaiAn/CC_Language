// 版权声明
// 版权所有 (c) 2025 陈超
// 保留所有权利
//
// 本软件及其相关文档文件（以下简称"软件"）的版权归陈超所有。
// 陈超保留所有权利，除非明确授权，否则不得复制、修改、分发或使用本软件。

#include "interpreter.h"
#include "stdlib.h"
#include "debug.h"
#include <iostream>
#include <stdexcept>

using namespace CC_Exception;

// Interpreter构造函数
Interpreter::Interpreter() : lastResult(VariableValue()), inFunction(false) {
    // 创建全局作用域
    pushScope();
    // 初始化标准库
    StandardLibrary::initialize(this);
}

// Scope类方法实现
VariableValue Scope::getVariable(const std::string& name) {
    auto it = variables.find(name);
    if (it != variables.end()) return it->second;
    if (parent) return parent->getVariable(name);
    throw CC_Exception::UndefinedVariableError(name);
}

void Scope::setVariable(const std::string& name, const VariableValue& value) {
    // 首先检查变量是否在当前作用域中
    if (variables.find(name) != variables.end()) {
        // 在当前作用域中更新变量
        variables[name] = value;
    } else if (parent && parent->hasVariable(name)) {
        // 变量在外层作用域中存在，在外层作用域中更新它
        parent->setVariable(name, value);
    } else {
        // 变量不存在于任何作用域中，在当前作用域中创建它
        variables[name] = value;
    }
}

void Scope::declareVariable(const std::string& name, const VariableValue& value) {
    // 变量声明总是在当前作用域中创建新变量
    variables[name] = value;
}

bool Scope::hasVariable(const std::string& name) const {
    if (variables.find(name) != variables.end()) return true;
    if (parent) return parent->hasVariable(name);
    return false;
}

void Scope::clear() {
    variables.clear();
}

// 作用域管理方法
void Interpreter::pushScope() {
    if (scopeStack.empty()) {
        // 第一个作用域没有父作用域
        scopeStack.push_back(std::make_shared<Scope>(nullptr));
    } else {
        // 新作用域的父作用域是当前作用域
        scopeStack.push_back(std::make_shared<Scope>(currentScope().get()));
    }
}

void Interpreter::popScope() {
    if (scopeStack.size() > 1) {
        scopeStack.pop_back();
    } else {
        throw RuntimeError("不能弹出全局作用域");
    }
}

std::shared_ptr<Scope> Interpreter::currentScope() const {
    if (scopeStack.empty()) {
        throw RuntimeError("作用域栈为空");
    }
    return scopeStack.back();
}

// 辅助函数：获取变量值
VariableValue Interpreter::getVariable(const std::string& name) const {
    return currentScope()->getVariable(name);
}

// 辅助函数：设置变量值
void Interpreter::setVariable(const std::string& name, const VariableValue& value) {
    currentScope()->setVariable(name, value);
}

// 辅助函数：检查变量是否存在
bool Interpreter::hasVariable(const std::string& name) const {
    return currentScope()->hasVariable(name);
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
    // 调试输出
    DEBUG_LOG_FUNC();
    
    // 检查节点类型
    if (auto printNode = std::dynamic_pointer_cast<PrintNode>(node)) {
        DEBUG_LOG("Node is PrintNode");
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
        // 返回语句应该在函数内部执行
        if (!inFunction) {
            throw CC_Exception::RuntimeError("返回语句只能在函数内部使用");
        }
        // 执行返回语句，这会抛出ReturnException
        executeReturn(returnNode);
        // 这行代码永远不会执行，因为executeReturn会抛出异常
    }
    else if (auto programNode = std::dynamic_pointer_cast<ProgramNode>(node)) {
        executeProgram(programNode);
    }
    else if (auto structDeclNode = std::dynamic_pointer_cast<StructDeclarationNode>(node)) {
        executeStructDeclaration(structDeclNode);
    }
    else if (auto memberAssignNode = std::dynamic_pointer_cast<MemberAssignmentNode>(node)) {
        executeMemberAssignment(memberAssignNode);
    }
    else {
        // 处理表达式语句：计算表达式并将结果存储在lastResult中
        lastResult = evaluate(node);
    }
}

// 执行打印语句
void Interpreter::executePrint(const std::shared_ptr<PrintNode>& node) {
    DEBUG_LOG_FUNC();
    VariableValue value = evaluate(node->expression);
    DEBUG_LOG("value to print: " << value.toString());
    std::cout << value.toString() << std::endl;
    std::cout.flush(); // 确保输出被刷新
}

// 执行变量声明
void Interpreter::executeVariableDeclaration(const std::shared_ptr<VariableDeclarationNode>& node) {
    VariableValue value;
    
    if (node->value) {
        value = evaluate(node->value);
        
        // 类型推断：如果类型为"推断"，根据初始值推断类型
        if (node->type == "推断") {
            // 根据值的类型推断变量类型
            // 变量声明总是在当前作用域中创建新变量
            currentScope()->declareVariable(node->name, value);
            return;
        }
    } else {
        // 根据类型设置默认值
        if (node->type == "整数" || node->type == "小数") {
            value = VariableValue(0.0);
        }
        else if (node->type == "字符串") {
            value = VariableValue("");
        }
        else if (node->type == "布尔") {
            value = VariableValue(false);
        }
        else if (node->type == "数组") {
            value = VariableValue(std::vector<VariableValue>());
        }
        else if (node->type == "推断") {
            // 类型推断但没有初始值，设置为未定义
            value = VariableValue();
        }
        else {
            // 检查是否是结构体类型
            auto it = structDefinitions.find(node->type);
            if (it != structDefinitions.end()) {
                // 这是结构体类型，创建结构体实例
                const StructDefinition& structDef = it->second;
                std::map<std::string, VariableValue> structValue;
                
                // 为每个成员设置默认值
                for (const auto& member : structDef.members) {
                    structValue[member.name] = member.defaultValue;
                }
                
                value = VariableValue(structValue);
            } else {
                // 未知类型，设置为未定义
                value = VariableValue();
            }
        }
    }
    
    // 变量声明总是在当前作用域中创建新变量
    currentScope()->declareVariable(node->name, value);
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
        // 为if分支创建新的作用域
        pushScope();
        execute(node->ifBranch);
        popScope();
    }
    else if (node->elseBranch) {
        // 为else分支创建新的作用域
        pushScope();
        execute(node->elseBranch);
        popScope();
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
        
        // 为每次循环迭代创建新的作用域
        pushScope();
        executeProgram(node->loopBody);
        popScope();
    }
}

// 执行for循环
void Interpreter::executeForLoop(const std::shared_ptr<ForLoopNode>& node) {
    // 为for循环创建新的作用域
    pushScope();
    
    try {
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
            
            // 为每次循环迭代创建新的作用域
            pushScope();
            executeProgram(node->loopBody);
            popScope();
            
            // 执行递增
            if (node->increment) {
                executeStatement(node->increment);
            }
        }
        
        // 弹出for循环作用域
        popScope();
    }
    catch (...) {
        // 发生异常时确保弹出作用域
        popScope();
        throw;
    }
}

// 自定义异常用于函数返回
class ReturnException : public std::exception {
private:
    VariableValue returnValue;
    
public:
    ReturnException(const VariableValue& value) : returnValue(value) {}
    
    const VariableValue& getReturnValue() const {
        return returnValue;
    }
    
    const char* what() const noexcept override {
        return "Function return";
    }
};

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
    else if (auto memberAccessNode = std::dynamic_pointer_cast<MemberAccessNode>(node)) {
        // 处理成员访问：对象.成员名
        VariableValue objectValue = evaluate(memberAccessNode->object);
        
        if (!objectValue.isStruct()) {
            throw TypeError("成员访问操作符只能用于结构体类型");
        }
        
        // 获取结构体值
        auto structValue = objectValue.getStruct();
        std::string memberName = memberAccessNode->memberName;
        
        // 查找成员
        auto it = structValue.find(memberName);
        if (it == structValue.end()) {
            throw RuntimeError("结构体没有名为 '" + memberName + "' 的成员");
        }
        
        return it->second;
    }
    else if (auto methodCallNode = std::dynamic_pointer_cast<MethodCallNode>(node)) {
        // 处理方法调用：对象.方法名(参数...)
        VariableValue objectValue = evaluate(methodCallNode->object);
        
        if (!objectValue.isStruct()) {
            throw TypeError("方法调用只能用于结构体类型");
        }
        
        // 获取结构体值
        auto structValue = objectValue.getStruct();
        std::string methodName = methodCallNode->methodName;
        
        // 首先检查是否是内置方法
        if (methodName == "toString" || methodName == "转字符串") {
            // 调用toString方法
            return VariableValue(objectValue.toString());
        }
        
        // 查找结构体定义
        // 我们需要找到这个结构体实例对应的结构体定义
        // 由于结构体实例不直接存储其类型信息，我们需要通过其他方式找到类型
        // 这里我们假设方法调用是通过对象.方法名()的形式，我们需要找到对象的类型
        
        // 这是一个简化的实现：我们遍历所有结构体定义，查找包含此方法的结构体
        // 在实际实现中，应该存储结构体实例的类型信息
        for (const auto& [structName, structDef] : structDefinitions) {
            // 检查这个结构体是否有这个方法
            for (const auto& method : structDef.methods) {
                if (method.name == methodName) {
                    // 找到方法，执行它
                    // 为方法调用创建新的作用域
                    pushScope();
                    
                    try {
                        // 将对象本身作为"this"参数传递给方法
                        // 在方法内部，成员访问应该通过"this"对象进行
                        // 这里我们创建一个特殊的变量"this"来引用对象本身
                        setVariable("this", objectValue);
                        
                        // 计算参数值
                        std::vector<VariableValue> args;
                        for (const auto& argNode : methodCallNode->arguments) {
                            args.push_back(evaluate(argNode));
                        }
                        
                        // 检查参数数量是否匹配
                        if (args.size() != method.parameters.size()) {
                            throw RuntimeError("方法 " + methodName + " 期望 " + 
                                              std::to_string(method.parameters.size()) + 
                                              " 个参数，但提供了 " + 
                                              std::to_string(args.size()) + " 个");
                        }
                        
                        // 设置参数到作用域中
                        for (size_t i = 0; i < args.size(); i++) {
                            std::string paramName = method.parameters[i].second;
                            setVariable(paramName, args[i]);
                        }
                        
                        // 执行方法体
                        executeProgram(method.body);
                        
                        // 弹出方法作用域
                        popScope();
                        
                        // 方法可能没有返回值，返回一个默认值
                        // 注意：如果方法有返回语句，应该通过异常机制处理
                        // 这里我们返回一个未定义值，实际实现应该更复杂
                        return VariableValue();
                    }
                    catch (const ReturnException& e) {
                        // 捕获返回异常，获取返回值
                        popScope();
                        return e.getReturnValue();
                    }
                    catch (...) {
                        // 发生异常时确保弹出作用域
                        popScope();
                        throw;
                    }
                }
            }
        }
        
        // 如果没有找到方法，抛出错误
        throw RuntimeError("结构体没有名为 '" + methodName + "' 的方法");
    }
    else if (auto funcCallNode = std::dynamic_pointer_cast<FunctionCallNode>(node)) {
        return executeFunctionCall(funcCallNode);
    }
    else if (auto arrayLiteralNode = std::dynamic_pointer_cast<ArrayLiteralNode>(node)) {
        // 处理数组字面量
        std::vector<VariableValue> arrayElements;
        for (const auto& elementNode : arrayLiteralNode->elements) {
            arrayElements.push_back(evaluate(elementNode));
        }
        return VariableValue(arrayElements);
    }
    else if (auto binOpNode = std::dynamic_pointer_cast<BinaryOperationNode>(node)) {
        // 处理逻辑运算符（短路求值）
        if (binOpNode->op == "与" || binOpNode->op == "且" || binOpNode->op == "或") {
            // 先计算左操作数
            VariableValue leftValue = evaluate(binOpNode->left);
            
            // 转换为布尔值
            bool leftBool = false;
            if (leftValue.isBool()) {
                leftBool = leftValue.getBool();
            } else if (leftValue.isNumber()) {
                leftBool = leftValue.getNumber() != 0;
            } else {
                throw TypeError("逻辑运算符的操作数必须是布尔或数值类型");
            }
            
            // 短路求值
            if (binOpNode->op == "与" || binOpNode->op == "且") {
                // 逻辑与：如果左操作数为假，直接返回假
                if (!leftBool) {
                    return VariableValue(false);
                }
                // 左操作数为真，计算右操作数
                VariableValue rightValue = evaluate(binOpNode->right);
                bool rightBool = false;
                if (rightValue.isBool()) {
                    rightBool = rightValue.getBool();
                } else if (rightValue.isNumber()) {
                    rightBool = rightValue.getNumber() != 0;
                } else {
                    throw TypeError("逻辑运算符的操作数必须是布尔或数值类型");
                }
                return VariableValue(rightBool);
            } else if (binOpNode->op == "或") {
                // 逻辑或：如果左操作数为真，直接返回真
                if (leftBool) {
                    return VariableValue(true);
                }
                // 左操作数为假，计算右操作数
                VariableValue rightValue = evaluate(binOpNode->right);
                bool rightBool = false;
                if (rightValue.isBool()) {
                    rightBool = rightValue.getBool();
                } else if (rightValue.isNumber()) {
                    rightBool = rightValue.getNumber() != 0;
                } else {
                    throw TypeError("逻辑运算符的操作数必须是布尔或数值类型");
                }
                return VariableValue(rightBool);
            }
        }
        
        // 处理算术和比较运算符
        VariableValue leftValue = evaluate(binOpNode->left);
        VariableValue rightValue = evaluate(binOpNode->right);
        
        // 检查操作数类型
        if (!leftValue.isNumber() || !rightValue.isNumber()) {
            // 对于字符串连接操作
            if (binOpNode->op == "+" && leftValue.isString() && rightValue.isString()) {
                return VariableValue(leftValue.getString() + rightValue.getString());
            }
            // 对于其他操作，需要数值类型
            throw TypeError("算术和比较运算符的操作数必须是数值类型");
        }
        
        double leftNum = leftValue.getNumber();
        double rightNum = rightValue.getNumber();
        
        // 根据运算符进行计算
        if (binOpNode->op == "+") {
            return VariableValue(leftNum + rightNum);
        } else if (binOpNode->op == "-") {
            return VariableValue(leftNum - rightNum);
        } else if (binOpNode->op == "*") {
            return VariableValue(leftNum * rightNum);
        } else if (binOpNode->op == "/") {
            if (rightNum == 0) {
                throw RuntimeError("除以零错误");
            }
            return VariableValue(leftNum / rightNum);
        } else if (binOpNode->op == "%") {
            if (rightNum == 0) {
                throw RuntimeError("取模运算中除数为零");
            }
            return VariableValue(fmod(leftNum, rightNum));
        } else if (binOpNode->op == "==") {
            return VariableValue(leftNum == rightNum);
        } else if (binOpNode->op == "!=") {
            return VariableValue(leftNum != rightNum);
        } else if (binOpNode->op == "<") {
            return VariableValue(leftNum < rightNum);
        } else if (binOpNode->op == "<=") {
            return VariableValue(leftNum <= rightNum);
        } else if (binOpNode->op == ">") {
            return VariableValue(leftNum > rightNum);
        } else if (binOpNode->op == ">=") {
            return VariableValue(leftNum >= rightNum);
        } else {
            throw RuntimeError("未知的运算符: " + binOpNode->op);
        }
    }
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

// 注册内置函数
void Interpreter::registerBuiltinFunction(const std::string& name, 
                                         BuiltinFunction func,
                                         const std::string& returnType,
                                         const std::vector<std::pair<std::string, std::string>>& params) {
    functions[name] = FunctionInfo(func, returnType, params);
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
    
        // 如果是主程序函数，自动执行它
        if (node->name == "主程序") {
            DEBUG_LOG("Auto-executing main program");
            // 创建函数调用节点
            auto funcCallNode = std::make_shared<FunctionCallNode>(node->name, std::vector<std::shared_ptr<ASTNode>>());
            // 执行函数调用
            executeFunctionCall(funcCallNode);
        }
}

// 执行返回语句
VariableValue Interpreter::executeReturn(const std::shared_ptr<ReturnNode>& node) {
    if (node->value) {
        VariableValue value = evaluate(node->value);
        throw ReturnException(value);
    }
    // 如果没有返回值，返回未定义值
    throw ReturnException(VariableValue());
}

// 执行函数调用
VariableValue Interpreter::executeFunctionCall(const std::shared_ptr<FunctionCallNode>& node) {
    // 检查函数是否存在
    if (!hasFunction(node->name)) {
        throw RuntimeError("未定义的函数: " + node->name);
    }
    
    // 获取函数信息
    FunctionInfo funcInfo = getFunction(node->name);
    
    // 如果是内置函数，直接调用它
    if (funcInfo.isBuiltin()) {
        // 计算所有参数
        std::vector<VariableValue> args;
        for (const auto& argNode : node->arguments) {
            args.push_back(evaluate(argNode));
        }
        
        // 检查参数数量是否匹配
        if (!funcInfo.parameters.empty() && args.size() != funcInfo.parameters.size()) {
            throw RuntimeError("函数 " + node->name + " 期望 " + 
                              std::to_string(funcInfo.parameters.size()) + 
                              " 个参数，但提供了 " + 
                              std::to_string(args.size()) + " 个");
        }
        
        // 调用内置函数
        return funcInfo.builtinFunc(args);
    }
    
    // 用户定义函数
    // 检查参数数量是否匹配
    if (node->arguments.size() != funcInfo.parameters.size()) {
        throw RuntimeError("函数 " + node->name + " 期望 " + 
                          std::to_string(funcInfo.parameters.size()) + 
                          " 个参数，但提供了 " + 
                          std::to_string(node->arguments.size()) + " 个");
    }
    
    // 保存当前状态
    bool savedInFunction = inFunction;
    
    try {
        // 设置函数执行标志
        inFunction = true;
        
        // 为函数创建新的作用域
        pushScope();
        
        // 计算参数值并设置到函数作用域中，同时检查参数类型
        for (size_t i = 0; i < node->arguments.size(); i++) {
            VariableValue argValue = evaluate(node->arguments[i]);
            std::string paramType = funcInfo.parameters[i].first;
            std::string paramName = funcInfo.parameters[i].second;
            
            // 检查参数类型是否匹配
            bool typeMatch = false;
            if (paramType == "整数" || paramType == "小数") {
                typeMatch = argValue.isNumber();
            } else if (paramType == "字符串") {
                typeMatch = argValue.isString();
            } else if (paramType == "布尔") {
                typeMatch = argValue.isBool();
            } else {
                // 未知参数类型，不进行类型检查
                typeMatch = true;
            }
            
            if (!typeMatch) {
                throw TypeError("函数 " + node->name + " 的参数 " + paramName + 
                              " 期望类型 " + paramType + "，但提供了类型 " + 
                              (argValue.isNumber() ? "数值" : 
                               argValue.isString() ? "字符串" : 
                               argValue.isBool() ? "布尔" : "未知"));
            }
            
            setVariable(paramName, argValue);
        }
        
        // 执行函数体
        executeProgram(funcInfo.body);
        
        // 弹出函数作用域
        popScope();
        
        // 恢复标志
        inFunction = savedInFunction;
        
        // 如果函数没有返回语句，根据返回类型返回默认值
        if (funcInfo.returnType == "整数" || funcInfo.returnType == "小数") {
            return VariableValue(0.0);
        } else if (funcInfo.returnType == "字符串") {
            return VariableValue("");
        } else if (funcInfo.returnType == "布尔") {
            return VariableValue(false);
        } else if (funcInfo.returnType == "空") {
            // 返回类型为"空"，返回一个特殊的空值
            return VariableValue(); // UNDEFINED类型
        } else {
            // 无返回类型或未知类型，返回未定义值
            return VariableValue();
        }
    }
    catch (const ReturnException& e) {
        // 捕获返回异常，检查返回值类型是否匹配
        VariableValue returnValue = e.getReturnValue();
        
        // 检查返回值类型是否与函数声明的返回类型匹配
        if (!funcInfo.returnType.empty() && funcInfo.returnType != "空") {
            bool typeMatch = false;
            if (funcInfo.returnType == "整数" || funcInfo.returnType == "小数") {
                typeMatch = returnValue.isNumber();
            } else if (funcInfo.returnType == "字符串") {
                typeMatch = returnValue.isString();
            } else if (funcInfo.returnType == "布尔") {
                typeMatch = returnValue.isBool();
            }
            
            if (!typeMatch && !returnValue.isUndefined()) {
                throw TypeError("函数 " + node->name + " 期望返回类型 " + funcInfo.returnType + 
                              "，但实际返回了类型 " + 
                              (returnValue.isNumber() ? "数值" : 
                               returnValue.isString() ? "字符串" : 
                               returnValue.isBool() ? "布尔" : "未知"));
            }
        }
        
        // 弹出函数作用域并恢复标志
        popScope();
        inFunction = savedInFunction;
        return returnValue;
    }
    catch (...) {
        // 发生其他异常时弹出函数作用域并恢复标志
        popScope();
        inFunction = savedInFunction;
        throw;
    }
}

// 执行结构体声明
void Interpreter::executeStructDeclaration(const std::shared_ptr<StructDeclarationNode>& node) {
    // 创建结构体定义
    StructDefinition structDef;
    structDef.name = node->name;
    
    // 处理成员
    for (const auto& member : node->members) {
        StructMember memberDef;
        memberDef.type = member->type;
        memberDef.name = member->name;
        
        // 如果有默认值，计算它
        if (member->defaultValue) {
            memberDef.defaultValue = evaluate(member->defaultValue);
        } else {
            // 根据类型设置默认值
            if (member->type == "整数" || member->type == "小数") {
                memberDef.defaultValue = VariableValue(0.0);
            } else if (member->type == "字符串") {
                memberDef.defaultValue = VariableValue("");
            } else if (member->type == "布尔") {
                memberDef.defaultValue = VariableValue(false);
            } else if (member->type == "数组") {
                memberDef.defaultValue = VariableValue(std::vector<VariableValue>());
            } else if (member->type == "结构体") {
                // 结构体类型的默认值是空结构体
                memberDef.defaultValue = VariableValue(std::map<std::string, VariableValue>());
            } else {
                // 未知类型，设置为未定义
                memberDef.defaultValue = VariableValue();
            }
        }
        
        structDef.members.push_back(memberDef);
    }
    
    // 处理方法
    for (const auto& method : node->methods) {
        StructMethod methodDef;
        methodDef.returnType = method->returnType;
        methodDef.name = method->name;
        
        // 提取参数信息
        for (const auto& param : method->parameters) {
            methodDef.parameters.push_back({param->type, param->name});
        }
        
        methodDef.body = method->body;
        structDef.methods.push_back(methodDef);
    }
    
    // 将结构体定义存储到结构体表中
    structDefinitions[node->name] = structDef;
    
    // 结构体声明本身不创建变量，它只是定义了一个类型
    // 要使用结构体，需要创建结构体实例
}

// 执行成员赋值语句
void Interpreter::executeMemberAssignment(const std::shared_ptr<MemberAssignmentNode>& node) {
    // 计算对象的值
    VariableValue objectValue = evaluate(node->object);
    
    if (!objectValue.isStruct()) {
        throw TypeError("成员赋值操作符只能用于结构体类型");
    }
    
    // 计算要赋值的值
    VariableValue valueToAssign = evaluate(node->value);
    
    // 获取结构体值的副本（因为结构体是值类型）
    auto structValue = objectValue.getStruct();
    
    // 更新成员值
    structValue[node->memberName] = valueToAssign;
    
    // 创建新的结构体值
    VariableValue newStructValue(structValue);
    
    // 现在需要将更新后的结构体值存回变量中
    // 这需要找到对象对应的变量并更新它
    
    // 检查对象是否是标识符（变量）
    if (auto identifierNode = std::dynamic_pointer_cast<IdentifierNode>(node->object)) {
        // 对象是变量，直接更新变量
        setVariable(identifierNode->name, newStructValue);
    }
    else if (auto memberAccessNode = std::dynamic_pointer_cast<MemberAccessNode>(node->object)) {
        // 对象是成员访问（例如 obj.member1.member2），需要递归处理
        // 这是一个更复杂的情况，需要实现嵌套成员访问的赋值
        // 目前先抛出一个错误，表示这个功能尚未实现
        throw RuntimeError("嵌套成员访问赋值尚未实现");
    }
    else {
        // 其他类型的对象表达式，无法赋值
        throw RuntimeError("无法对表达式进行成员赋值");
    }
}
