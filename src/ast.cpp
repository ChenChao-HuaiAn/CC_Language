// 版权声明
// 版权所有 (c) 2025 陈超
// 保留所有权利
//
// 本软件及其相关文档文件（以下简称"软件"）的版权归陈超所有。
// 陈超保留所有权利，除非明确授权，否则不得复制、修改、分发或使用本软件。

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
    if (left) {
        left->print(indent + 2);
    } else {
        std::cout << std::string(indent + 2, ' ') << "(null)" << std::endl;
    }
    if (right) {
        right->print(indent + 2);
    } else {
        std::cout << std::string(indent + 2, ' ') << "(null)" << std::endl;
    }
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

// 函数参数节点打印
void FunctionParameterNode::print(int indent) const {
    std::cout << std::string(indent, ' ') << "FunctionParameter [line:" << location.line << ", col:" << location.column << "]: " << type << " " << name << std::endl;
}

// 函数声明节点打印
void FunctionDeclarationNode::print(int indent) const {
    std::cout << std::string(indent, ' ') << "FunctionDeclaration [line:" << location.line << ", col:" << location.column << "]: " << returnType << " " << name << std::endl;
    if (!parameters.empty()) {
        std::cout << std::string(indent + 2, ' ') << "Parameters:" << std::endl;
        for (const auto& param : parameters) {
            param->print(indent + 4);
        }
    }
    std::cout << std::string(indent + 2, ' ') << "Body:" << std::endl;
    if (body) {
        body->print(indent + 4);
    }
}

// 函数调用节点打印
void FunctionCallNode::print(int indent) const {
    std::cout << std::string(indent, ' ') << "FunctionCall [line:" << location.line << ", col:" << location.column << "]: " << name << std::endl;
    if (!arguments.empty()) {
        std::cout << std::string(indent + 2, ' ') << "Arguments:" << std::endl;
        for (const auto& arg : arguments) {
            arg->print(indent + 4);
        }
    }
}

// 返回语句节点打印
void ReturnNode::print(int indent) const {
    std::cout << std::string(indent, ' ') << "ReturnStatement [line:" << location.line << ", col:" << location.column << "]:" << std::endl;
    if (value) {
        value->print(indent + 2);
    } else {
        std::cout << std::string(indent + 2, ' ') << "(void)" << std::endl;
    }
}

// 数组字面量节点打印
void ArrayLiteralNode::print(int indent) const {
    std::cout << std::string(indent, ' ') << "ArrayLiteral [line:" << location.line << ", col:" << location.column << "]:" << std::endl;
    for (size_t i = 0; i < elements.size(); i++) {
        std::cout << std::string(indent + 2, ' ') << "[" << i << "]: ";
        elements[i]->print(0);
        std::cout << std::endl;
    }
}

// 结构体成员节点打印
void StructMemberNode::print(int indent) const {
    std::cout << std::string(indent, ' ') << "StructMember [line:" << location.line << ", col:" << location.column << "]: " << type << " " << name;
    if (defaultValue) {
        std::cout << " = ";
        defaultValue->print(0);
    }
    std::cout << std::endl;
}

// 方法定义节点打印
void MethodDefinitionNode::print(int indent) const {
    std::cout << std::string(indent, ' ') << "MethodDefinition [line:" << location.line << ", col:" << location.column << "]: " << returnType << " " << name << std::endl;
    if (!parameters.empty()) {
        std::cout << std::string(indent + 2, ' ') << "Parameters:" << std::endl;
        for (const auto& param : parameters) {
            param->print(indent + 4);
        }
    }
    std::cout << std::string(indent + 2, ' ') << "Body:" << std::endl;
    if (body) {
        body->print(indent + 4);
    }
}

// 结构体声明节点打印
void StructDeclarationNode::print(int indent) const {
    std::cout << std::string(indent, ' ') << "StructDeclaration [line:" << location.line << ", col:" << location.column << "]: " << name << std::endl;
    if (!members.empty()) {
        std::cout << std::string(indent + 2, ' ') << "Members:" << std::endl;
        for (const auto& member : members) {
            member->print(indent + 4);
        }
    }
    if (!methods.empty()) {
        std::cout << std::string(indent + 2, ' ') << "Methods:" << std::endl;
        for (const auto& method : methods) {
            method->print(indent + 4);
        }
    }
}

// 成员访问节点打印
void MemberAccessNode::print(int indent) const {
    std::cout << std::string(indent, ' ') << "MemberAccess [line:" << location.line << ", col:" << location.column << "]:" << std::endl;
    std::cout << std::string(indent + 2, ' ') << "Object:" << std::endl;
    object->print(indent + 4);
    std::cout << std::string(indent + 2, ' ') << "Member: " << memberName << std::endl;
}

// 方法调用节点打印
void MethodCallNode::print(int indent) const {
    std::cout << std::string(indent, ' ') << "MethodCall [line:" << location.line << ", col:" << location.column << "]:" << std::endl;
    std::cout << std::string(indent + 2, ' ') << "Object:" << std::endl;
    object->print(indent + 4);
    std::cout << std::string(indent + 2, ' ') << "Method: " << methodName << std::endl;
    if (!arguments.empty()) {
        std::cout << std::string(indent + 2, ' ') << "Arguments:" << std::endl;
        for (const auto& arg : arguments) {
            arg->print(indent + 4);
        }
    }
}

// 成员赋值节点打印
void MemberAssignmentNode::print(int indent) const {
    std::cout << std::string(indent, ' ') << "MemberAssignment [line:" << location.line << ", col:" << location.column << "]:" << std::endl;
    std::cout << std::string(indent + 2, ' ') << "Object:" << std::endl;
    object->print(indent + 4);
    std::cout << std::string(indent + 2, ' ') << "Member: " << memberName << std::endl;
    std::cout << std::string(indent + 2, ' ') << "Value:" << std::endl;
    value->print(indent + 4);
}
