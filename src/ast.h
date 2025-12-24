#ifndef AST_H
#define AST_H

#include <iostream>
#include <string>
#include <vector>
#include <memory>

// 位置信息结构
struct SourceLocation {
    int line;   // 行号
    int column; // 列号
    
    SourceLocation() : line(0), column(0) {}
    SourceLocation(int l, int c) : line(l), column(c) {}
};

// 抽象语法树节点基类
class ASTNode {
public:
    SourceLocation location; // 源代码位置
    
    ASTNode() : location(0, 0) {}
    ASTNode(int line, int col) : location(line, col) {}
    virtual ~ASTNode() = default;
    virtual void print(int indent = 0) const = 0;
};

// 程序节点
class ProgramNode : public ASTNode {
public:
    std::vector<std::shared_ptr<ASTNode>> statements; // 语句列表

    ProgramNode() = default;
    ProgramNode(int line, int col) : ASTNode(line, col) {}
    void print(int indent) const override;
};

// 变量声明节点
class VariableDeclarationNode : public ASTNode {
public:
    std::string type;  // 变量类型
    std::string name;  // 变量名
    std::shared_ptr<ASTNode> value; // 初始值

    VariableDeclarationNode(const std::string& t, const std::string& n, std::shared_ptr<ASTNode> v = nullptr, int line = 0, int col = 0)
        : ASTNode(line, col), type(t), name(n), value(v) {}

    void print(int indent) const override;
};

// 赋值节点
class AssignmentNode : public ASTNode {
public:
    std::string name;  // 变量名
    std::shared_ptr<ASTNode> value; // 赋值表达式

    AssignmentNode(const std::string& n, std::shared_ptr<ASTNode> v, int line = 0, int col = 0)
        : ASTNode(line, col), name(n), value(v) {}

    void print(int indent) const override;
};

// 二元运算节点
class BinaryOperationNode : public ASTNode {
public:
    std::string op; // 运算符
    std::shared_ptr<ASTNode> left;  // 左操作数
    std::shared_ptr<ASTNode> right; // 右操作数

    BinaryOperationNode(const std::string& op, std::shared_ptr<ASTNode> l, std::shared_ptr<ASTNode> r, int line = 0, int col = 0)
        : ASTNode(line, col), op(op), left(l), right(r) {}

    void print(int indent) const override;
};

// 数字字面量节点
class NumberNode : public ASTNode {
public:
    double value; // 数值

    NumberNode(double v, int line = 0, int col = 0) : ASTNode(line, col), value(v) {}

    void print(int indent) const override;
};

// 字符串字面量节点
class StringNode : public ASTNode {
public:
    std::string value; // 字符串值

    StringNode(const std::string& v, int line = 0, int col = 0) : ASTNode(line, col), value(v) {}

    void print(int indent) const override;
};

// 布尔字面量节点
class BoolNode : public ASTNode {
public:
    bool value; // 布尔值

    BoolNode(bool v, int line = 0, int col = 0) : ASTNode(line, col), value(v) {}

    void print(int indent) const override;
};

// 标识符节点
class IdentifierNode : public ASTNode {
public:
    std::string name; // 标识符名

    IdentifierNode(const std::string& n, int line = 0, int col = 0) : ASTNode(line, col), name(n) {}

    std::string getName() const { return name; }
    void print(int indent) const override;
};

// 打印语句节点
class PrintNode : public ASTNode {
public:
    std::shared_ptr<ASTNode> expression; // 要打印的表达式

    PrintNode(std::shared_ptr<ASTNode> expr, int line = 0, int col = 0) : ASTNode(line, col), expression(expr) {}

    void print(int indent) const override;
};

// 条件语句节点
class IfNode : public ASTNode {
public:
    std::shared_ptr<ASTNode> condition;   // 条件表达式
    std::shared_ptr<ASTNode> ifBranch;    // if分支
    std::shared_ptr<ASTNode> elseBranch;  // else分支

    IfNode(std::shared_ptr<ASTNode> cond, std::shared_ptr<ASTNode> ifBranch, std::shared_ptr<ASTNode> elseBranch = nullptr, int line = 0, int col = 0)
        : ASTNode(line, col), condition(cond), ifBranch(ifBranch), elseBranch(elseBranch) {}

    void print(int indent) const override;
};

// while循环节点
class WhileLoopNode : public ASTNode {
public:
    std::shared_ptr<ASTNode> condition;       // 循环条件
    std::shared_ptr<ProgramNode> loopBody;    // 循环体

    WhileLoopNode(std::shared_ptr<ASTNode> cond, std::shared_ptr<ProgramNode> body, int line = 0, int col = 0)
        : ASTNode(line, col), condition(cond), loopBody(body) {}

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
               std::shared_ptr<ASTNode> inc, std::shared_ptr<ProgramNode> body, int line = 0, int col = 0)
        : ASTNode(line, col), initialization(init), condition(cond), increment(inc), loopBody(body) {}

    void print(int indent) const override;
};

// 函数参数节点
class FunctionParameterNode : public ASTNode {
public:
    std::string type;  // 参数类型
    std::string name;  // 参数名

    FunctionParameterNode(const std::string& t, const std::string& n, int line = 0, int col = 0)
        : ASTNode(line, col), type(t), name(n) {}

    void print(int indent) const override;
};

// 函数声明节点
class FunctionDeclarationNode : public ASTNode {
public:
    std::string returnType;  // 返回类型
    std::string name;        // 函数名
    std::vector<std::shared_ptr<FunctionParameterNode>> parameters; // 参数列表
    std::shared_ptr<ProgramNode> body; // 函数体

    FunctionDeclarationNode(const std::string& retType, const std::string& n, 
                          const std::vector<std::shared_ptr<FunctionParameterNode>>& params,
                          std::shared_ptr<ProgramNode> b, int line = 0, int col = 0)
        : ASTNode(line, col), returnType(retType), name(n), parameters(params), body(b) {}

    void print(int indent) const override;
};

// 函数调用节点
class FunctionCallNode : public ASTNode {
public:
    std::string name;  // 函数名
    std::vector<std::shared_ptr<ASTNode>> arguments; // 参数列表

    FunctionCallNode(const std::string& n, const std::vector<std::shared_ptr<ASTNode>>& args, int line = 0, int col = 0)
        : ASTNode(line, col), name(n), arguments(args) {}

    void print(int indent) const override;
};

// 返回语句节点
class ReturnNode : public ASTNode {
public:
    std::shared_ptr<ASTNode> value; // 返回值表达式

    ReturnNode(std::shared_ptr<ASTNode> v = nullptr, int line = 0, int col = 0)
        : ASTNode(line, col), value(v) {}

    void print(int indent) const override;
};

// 数组字面量节点
class ArrayLiteralNode : public ASTNode {
public:
    std::vector<std::shared_ptr<ASTNode>> elements; // 数组元素列表

    ArrayLiteralNode(const std::vector<std::shared_ptr<ASTNode>>& elems, int line = 0, int col = 0)
        : ASTNode(line, col), elements(elems) {}

    void print(int indent) const override;
};

// 结构体成员节点
class StructMemberNode : public ASTNode {
public:
    std::string type;  // 成员类型
    std::string name;  // 成员名
    std::shared_ptr<ASTNode> defaultValue; // 默认值（可选）

    StructMemberNode(const std::string& t, const std::string& n, std::shared_ptr<ASTNode> defaultValue = nullptr, int line = 0, int col = 0)
        : ASTNode(line, col), type(t), name(n), defaultValue(defaultValue) {}

    void print(int indent) const override;
};

// 方法定义节点
class MethodDefinitionNode : public ASTNode {
public:
    std::string returnType;  // 返回类型
    std::string name;        // 方法名
    std::vector<std::shared_ptr<FunctionParameterNode>> parameters; // 参数列表
    std::shared_ptr<ProgramNode> body; // 方法体

    MethodDefinitionNode(const std::string& retType, const std::string& n, 
                        const std::vector<std::shared_ptr<FunctionParameterNode>>& params,
                        std::shared_ptr<ProgramNode> b, int line = 0, int col = 0)
        : ASTNode(line, col), returnType(retType), name(n), parameters(params), body(b) {}

    void print(int indent) const override;
};

// 结构体声明节点
class StructDeclarationNode : public ASTNode {
public:
    std::string name;  // 结构体名
    std::vector<std::shared_ptr<StructMemberNode>> members; // 成员列表
    std::vector<std::shared_ptr<MethodDefinitionNode>> methods; // 方法列表

    StructDeclarationNode(const std::string& n, 
                         const std::vector<std::shared_ptr<StructMemberNode>>& mems,
                         const std::vector<std::shared_ptr<MethodDefinitionNode>>& meths,
                         int line = 0, int col = 0)
        : ASTNode(line, col), name(n), members(mems), methods(meths) {}

    void print(int indent) const override;
};

// 成员访问节点
class MemberAccessNode : public ASTNode {
public:
    std::shared_ptr<ASTNode> object;  // 对象表达式
    std::string memberName;           // 成员名

    MemberAccessNode(std::shared_ptr<ASTNode> obj, const std::string& member, int line = 0, int col = 0)
        : ASTNode(line, col), object(obj), memberName(member) {}

    void setObject(std::shared_ptr<ASTNode> obj) { object = obj; }
    std::shared_ptr<ASTNode> getObject() const { return object; }
    std::string getMemberName() const { return memberName; }
    
    void print(int indent) const override;
};

// 方法调用节点
class MethodCallNode : public ASTNode {
public:
    std::shared_ptr<ASTNode> object;  // 对象表达式
    std::string methodName;           // 方法名
    std::vector<std::shared_ptr<ASTNode>> arguments; // 参数列表

    MethodCallNode(std::shared_ptr<ASTNode> obj, const std::string& method, 
                  const std::vector<std::shared_ptr<ASTNode>>& args, int line = 0, int col = 0)
        : ASTNode(line, col), object(obj), methodName(method), arguments(args) {}

    void print(int indent) const override;
};

// 成员赋值节点
class MemberAssignmentNode : public ASTNode {
public:
    std::shared_ptr<ASTNode> object;  // 对象表达式
    std::string memberName;           // 成员名
    std::shared_ptr<ASTNode> value;   // 赋值表达式

    MemberAssignmentNode(std::shared_ptr<ASTNode> obj, const std::string& member, 
                        std::shared_ptr<ASTNode> val, int line = 0, int col = 0)
        : ASTNode(line, col), object(obj), memberName(member), value(val) {}

    void print(int indent) const override;
};

#endif // AST_H
