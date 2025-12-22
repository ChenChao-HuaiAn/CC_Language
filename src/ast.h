#ifndef AST_H
#define AST_H

#include <iostream>
#include <string>
#include <vector>
#include <memory>

// 抽象语法树节点基类
class ASTNode {
public:
    virtual ~ASTNode() = default;
    virtual void print(int indent = 0) const = 0;
};

// 程序节点
class ProgramNode : public ASTNode {
public:
    std::vector<std::shared_ptr<ASTNode>> statements; // 语句列表

    void print(int indent) const override;
};

// 变量声明节点
class VariableDeclarationNode : public ASTNode {
public:
    std::string type;  // 变量类型
    std::string name;  // 变量名
    std::shared_ptr<ASTNode> value; // 初始值

    VariableDeclarationNode(const std::string& t, const std::string& n, std::shared_ptr<ASTNode> v = nullptr)
        : type(t), name(n), value(v) {}

    void print(int indent) const override;
};

// 赋值节点
class AssignmentNode : public ASTNode {
public:
    std::string name;  // 变量名
    std::shared_ptr<ASTNode> value; // 赋值表达式

    AssignmentNode(const std::string& n, std::shared_ptr<ASTNode> v)
        : name(n), value(v) {}

    void print(int indent) const override;
};

// 二元运算节点
class BinaryOperationNode : public ASTNode {
public:
    std::string op; // 运算符
    std::shared_ptr<ASTNode> left;  // 左操作数
    std::shared_ptr<ASTNode> right; // 右操作数

    BinaryOperationNode(const std::string& op, std::shared_ptr<ASTNode> l, std::shared_ptr<ASTNode> r)
        : op(op), left(l), right(r) {}

    void print(int indent) const override;
};

// 数字字面量节点
class NumberNode : public ASTNode {
public:
    double value; // 数值

    NumberNode(double v) : value(v) {}

    void print(int indent) const override;
};

// 字符串字面量节点
class StringNode : public ASTNode {
public:
    std::string value; // 字符串值

    StringNode(const std::string& v) : value(v) {}

    void print(int indent) const override;
};

// 布尔字面量节点
class BoolNode : public ASTNode {
public:
    bool value; // 布尔值

    BoolNode(bool v) : value(v) {}

    void print(int indent) const override;
};

// 标识符节点
class IdentifierNode : public ASTNode {
public:
    std::string name; // 标识符名

    IdentifierNode(const std::string& n) : name(n) {}

    void print(int indent) const override;
};

// 打印语句节点
class PrintNode : public ASTNode {
public:
    std::shared_ptr<ASTNode> expression; // 要打印的表达式

    PrintNode(std::shared_ptr<ASTNode> expr) : expression(expr) {}

    void print(int indent) const override;
};

// 条件语句节点
class IfNode : public ASTNode {
public:
    std::shared_ptr<ASTNode> condition;   // 条件表达式
    std::shared_ptr<ASTNode> ifBranch;    // if分支
    std::shared_ptr<ASTNode> elseBranch;  // else分支

    IfNode(std::shared_ptr<ASTNode> cond, std::shared_ptr<ASTNode> ifBranch, std::shared_ptr<ASTNode> elseBranch = nullptr)
        : condition(cond), ifBranch(ifBranch), elseBranch(elseBranch) {}

    void print(int indent) const override;
};

// while循环节点
class WhileLoopNode : public ASTNode {
public:
    std::shared_ptr<ASTNode> condition;       // 循环条件
    std::shared_ptr<ProgramNode> loopBody;    // 循环体

    WhileLoopNode(std::shared_ptr<ASTNode> cond, std::shared_ptr<ProgramNode> body)
        : condition(cond), loopBody(body) {}

    void print(int indent) const override;
};

// for循环节点
class ForLoopNode : public ASTNode {
public:
    std::shared_ptr<ASTNode> initialization; // 初始化表达式
    std::shared_ptr<ASTNode> condition;      // 循环条件
    std::shared_ptr<ASTNode> increment;      // 递增表达式
    std::shared_ptr<ProgramNode> loopBody;   // 循环体

    ForLoopNode(std::shared_ptr<ASTNode> init, std::shared_ptr<ASTNode> cond, 
               std::shared_ptr<ASTNode> inc, std::shared_ptr<ProgramNode> body)
        : initialization(init), condition(cond), increment(inc), loopBody(body) {}

    void print(int indent) const override;
};

#endif // AST_H
