#ifndef INTERPRETER_H
#define INTERPRETER_H

#include "ast.h"
#include <map>
#include <string>
#include <memory>

// 解释器
class Interpreter {
private:
    // 变量存储空间
    std::map<std::string, double> numberVariables;      // 数值变量
    std::map<std::string, std::string> stringVariables; // 字符串变量
    std::map<std::string, bool> boolVariables;          // 布尔变量

public:
    // 执行AST节点
    void execute(const std::shared_ptr<ASTNode>& node);
    
    // 执行程序
    void executeProgram(const std::shared_ptr<ProgramNode>& program);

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

    // 将表达式求值为数值
    double evaluateNumber(const std::shared_ptr<ASTNode>& node);

    // 将表达式求值为字符串
    std::string evaluateString(const std::shared_ptr<ASTNode>& node);

    // 通用求值函数
    std::string evaluate(const std::shared_ptr<ASTNode>& node);
};

#endif // INTERPRETER_H
