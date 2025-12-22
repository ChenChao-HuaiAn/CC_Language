#include "interpreter.h"
#include <iostream>
#include <stdexcept>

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
    else if (auto programNode = std::dynamic_pointer_cast<ProgramNode>(node)) {
        executeProgram(programNode);
    }
    else {
        throw std::runtime_error("Unknown AST node type");
    }
}

// 执行打印语句
void Interpreter::executePrint(const std::shared_ptr<PrintNode>& node) {
    auto value = evaluate(node->expression);
    std::cout << value << std::endl;
}

// 执行变量声明
void Interpreter::executeVariableDeclaration(const std::shared_ptr<VariableDeclarationNode>& node) {
    if (node->type == "整数" || node->type == "小数") {
        if (node->value) {
            numberVariables[node->name] = evaluateNumber(node->value);
        } else {
            numberVariables[node->name] = 0;
        }
    }
    else if (node->type == "字符串") {
        if (node->value) {
            stringVariables[node->name] = evaluateString(node->value);
        } else {
            stringVariables[node->name] = "";
        }
    }
    else if (node->type == "布尔") {
        if (node->value) {
            boolVariables[node->name] = evaluateNumber(node->value) != 0;
        } else {
            boolVariables[node->name] = false;
        }
    }
}

// 执行赋值语句
void Interpreter::executeAssignment(const std::shared_ptr<AssignmentNode>& node) {
    // 检查变量是否存在
    if (numberVariables.find(node->name) != numberVariables.end()) {
        numberVariables[node->name] = evaluateNumber(node->value);
    }
    else if (stringVariables.find(node->name) != stringVariables.end()) {
        stringVariables[node->name] = evaluateString(node->value);
    }
    else if (boolVariables.find(node->name) != boolVariables.end()) {
        boolVariables[node->name] = evaluateNumber(node->value) != 0;
    }
    else {
        // 默认创建为数值变量
        numberVariables[node->name] = evaluateNumber(node->value);
    }
}

// 执行条件语句
void Interpreter::executeIf(const std::shared_ptr<IfNode>& node) {
    bool conditionResult = evaluateNumber(node->condition) != 0;
    
    if (conditionResult) {
        execute(node->ifBranch);
    }
    else if (node->elseBranch) {
        execute(node->elseBranch);
    }
}

// 执行while循环
void Interpreter::executeWhileLoop(const std::shared_ptr<WhileLoopNode>& node) {
    while (evaluateNumber(node->condition) != 0) {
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
            if (evaluateNumber(node->condition) == 0) {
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

// 将表达式求值为数值
double Interpreter::evaluateNumber(const std::shared_ptr<ASTNode>& node) {
    if (auto numberNode = std::dynamic_pointer_cast<NumberNode>(node)) {
        return numberNode->value;
    }
    else if (auto identifierNode = std::dynamic_pointer_cast<IdentifierNode>(node)) {
        auto varName = identifierNode->name;
        if (numberVariables.find(varName) != numberVariables.end()) {
            return numberVariables[varName];
        } else if (boolVariables.find(varName) != boolVariables.end()) {
            return boolVariables[varName] ? 1.0 : 0.0;
        } else {
            throw std::runtime_error("Undefined variable: " + varName);
        }
    }
    else if (auto binOpNode = std::dynamic_pointer_cast<BinaryOperationNode>(node)) {
        double leftValue = evaluateNumber(binOpNode->left);
        double rightValue = evaluateNumber(binOpNode->right);
        
        // 算术运算符
        if (binOpNode->op == "+") return leftValue + rightValue;
        if (binOpNode->op == "-") return leftValue - rightValue;
        if (binOpNode->op == "*") return leftValue * rightValue;
        if (binOpNode->op == "/") return rightValue != 0 ? leftValue / rightValue : 0;
        
        // 比较运算符（返回布尔值：1表示true，0表示false）
        if (binOpNode->op == ">") return leftValue > rightValue ? 1 : 0;
        if (binOpNode->op == "<") return leftValue < rightValue ? 1 : 0;
        if (binOpNode->op == ">=") return leftValue >= rightValue ? 1 : 0;
        if (binOpNode->op == "<=") return leftValue <= rightValue ? 1 : 0;
        if (binOpNode->op == "==") return leftValue == rightValue ? 1 : 0;
        if (binOpNode->op == "!=") return leftValue != rightValue ? 1 : 0;
        
        throw std::runtime_error("Unknown operator: " + binOpNode->op);
    }
    else if (auto stringNode = std::dynamic_pointer_cast<StringNode>(node)) {
        // 尝试将字符串转换为数字
        try {
            return std::stod(stringNode->value);
        } catch (...) {
            return 0;
        }
    }
    else {
        throw std::runtime_error("Cannot evaluate as number");
    }
}

// 将表达式求值为字符串
std::string Interpreter::evaluateString(const std::shared_ptr<ASTNode>& node) {
    if (auto stringNode = std::dynamic_pointer_cast<StringNode>(node)) {
        return stringNode->value;
    }
    else if (auto identifierNode = std::dynamic_pointer_cast<IdentifierNode>(node)) {
        auto varName = identifierNode->name;
        if (stringVariables.find(varName) != stringVariables.end()) {
            return stringVariables[varName];
        } else {
            throw std::runtime_error("Undefined string variable: " + varName);
        }
    }
    else if (auto numberNode = std::dynamic_pointer_cast<NumberNode>(node)) {
        return std::to_string(numberNode->value);
    }
    else {
        return "Cannot evaluate as string";
    }
}

// 通用求值函数
std::string Interpreter::evaluate(const std::shared_ptr<ASTNode>& node) {
    try {
        return evaluateString(node);
    }
    catch (...) {
        try {
            return std::to_string(evaluateNumber(node));
        }
        catch (...) {
            return "Cannot evaluate";
        }
    }
}
