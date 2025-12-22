#include "ast.h"
#include <iostream>
#include <string>

// 程序节点打印
void ProgramNode::print(int indent) const {
    std::cout << std::string(indent, ' ') << "ProgramNode [line:" << location.line << ", col:" << location.column << "]:" << std::endl;
    for (const auto& stmt : statements) {
        stmt->print(indent + 2);
    }
}

// 变量声明节点打印
void VariableDeclarationNode::print(int indent) const {
    std::cout << std::string(indent, ' ') << "VariableDeclaration [line:" << location.line << ", col:" << location.column << "]: " << type << " " << name;
    if (value) {
        std::cout << " = ";
        value->print(0);
    }
    std::cout << std::endl;
}

// 赋值节点打印
void AssignmentNode::print(int indent) const {
    std::cout << std::string(indent, ' ') << "Assignment [line:" << location.line << ", col:" << location.column << "]: " << name << " = ";
    value->print(0);
    std::cout << std::endl;
}

// 二元运算节点打印
void BinaryOperationNode::print(int indent) const {
    std::cout << std::string(indent, ' ') << "BinaryOperation [line:" << location.line << ", col:" << location.column << "]: " << op << std::endl;
    left->print(indent + 2);
    right->print(indent + 2);
}

// 数字字面量节点打印
void NumberNode::print(int indent) const {
    std::cout << std::string(indent, ' ') << "Number [line:" << location.line << ", col:" << location.column << "]: " << value;
}

// 字符串字面量节点打印
void StringNode::print(int indent) const {
    std::cout << std::string(indent, ' ') << "String [line:" << location.line << ", col:" << location.column << "]: \"" << value << "\"";
}

// 布尔字面量节点打印
void BoolNode::print(int indent) const {
    std::cout << std::string(indent, ' ') << "Bool [line:" << location.line << ", col:" << location.column << "]: " << (value ? "true" : "false");
}

// 标识符节点打印
void IdentifierNode::print(int indent) const {
    std::cout << std::string(indent, ' ') << "Identifier [line:" << location.line << ", col:" << location.column << "]: " << name;
}

// 打印语句节点打印
void PrintNode::print(int indent) const {
    std::cout << std::string(indent, ' ') << "PrintStatement [line:" << location.line << ", col:" << location.column << "]:" << std::endl;
    expression->print(indent + 2);
}

// 条件语句节点打印
void IfNode::print(int indent) const {
    std::cout << std::string(indent, ' ') << "IfStatement [line:" << location.line << ", col:" << location.column << "]:" << std::endl;
    std::cout << std::string(indent + 2, ' ') << "Condition:" << std::endl;
    condition->print(indent + 4);
    std::cout << std::string(indent + 2, ' ') << "IfBranch:" << std::endl;
    ifBranch->print(indent + 4);
    if (elseBranch) {
        std::cout << std::string(indent + 2, ' ') << "ElseBranch:" << std::endl;
        elseBranch->print(indent + 4);
    }
}

// while循环节点打印
void WhileLoopNode::print(int indent) const {
    std::cout << std::string(indent, ' ') << "WhileLoop [line:" << location.line << ", col:" << location.column << "]:" << std::endl;
    std::cout << std::string(indent + 2, ' ') << "Condition:" << std::endl;
    condition->print(indent + 4);
    std::cout << std::string(indent + 2, ' ') << "LoopBody:" << std::endl;
    if (loopBody) {
        loopBody->print(indent + 4);
    }
}

// for循环节点打印
void ForLoopNode::print(int indent) const {
    std::cout << std::string(indent, ' ') << "ForLoop [line:" << location.line << ", col:" << location.column << "]:" << std::endl;
    if (initialization) {
        std::cout << std::string(indent + 2, ' ') << "Initialization:" << std::endl;
        initialization->print(indent + 4);
    }
    if (condition) {
        std::cout << std::string(indent + 2, ' ') << "Condition:" << std::endl;
        condition->print(indent + 4);
    }
    if (increment) {
        std::cout << std::string(indent + 2, ' ') << "Increment:" << std::endl;
        increment->print(indent + 4);
    }
    std::cout << std::string(indent + 2, ' ') << "LoopBody:" << std::endl;
    if (loopBody) {
        loopBody->print(indent + 4);
    }
}
