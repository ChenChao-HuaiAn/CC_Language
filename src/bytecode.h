// 版权声明
// 版权所有 (c) 2025 陈超
// 保留所有权利
//
// 本软件及其相关文档文件（以下简称"软件"）的版权归陈超所有。
// 陈超保留所有权利，除非明确授权，否则不得复制、修改、分发或使用本软件。

#ifndef BYTECODE_H
#define BYTECODE_H

#include <cstdint>
#include <vector>
#include <string>
#include <variant>
#include <memory>
#include <map>
#include "ast.h"

namespace CC_Bytecode {

// 字节码指令操作码
enum class Opcode : uint8_t {
    // 常量加载
    LOAD_CONST,     // 加载常量到栈顶
    LOAD_NULL,      // 加载null到栈顶
    
    // 变量操作
    LOAD_VAR,       // 加载变量到栈顶
    STORE_VAR,      // 从栈顶存储到变量
    DECLARE_VAR,    // 声明变量
    
    // 算术运算
    ADD,            // 加法
    SUB,            // 减法
    MUL,            // 乘法
    DIV,            // 除法
    NEG,            // 取负
    
    // 比较运算
    EQ,             // 等于
    NE,             // 不等于
    LT,             // 小于
    LE,             // 小于等于
    GT,             // 大于
    GE,             // 大于等于
    
    // 逻辑运算
    AND,            // 逻辑与
    OR,             // 逻辑或
    NOT,            // 逻辑非
    
    // 控制流
    JMP,            // 无条件跳转
    JMP_IF_TRUE,    // 如果为真则跳转
    JMP_IF_FALSE,   // 如果为假则跳转
    CALL,           // 函数调用
    RET,            // 函数返回
    
    // 内置操作
    PRINT,          // 打印栈顶值
    
    // 栈操作
    POP,            // 弹出栈顶值
    DUP,            // 复制栈顶值
    
    // 类型转换
    TO_NUMBER,      // 转换为数值
    TO_STRING,      // 转换为字符串
    TO_BOOL,        // 转换为布尔值
    
    // 数组操作
    NEW_ARRAY,      // 创建新数组
    ARRAY_GET,      // 获取数组元素
    ARRAY_SET,      // 设置数组元素
    ARRAY_LEN,      // 获取数组长度
};

// 字节码指令
struct Instruction {
    Opcode opcode;
    uint32_t operand;  // 操作数（常量索引、变量索引、跳转偏移等）
    
    Instruction(Opcode op, uint32_t opnd = 0) : opcode(op), operand(opnd) {}
};

// 常量池中的常量值
using ConstantValue = std::variant<
    double,         // 数值常量
    std::string,    // 字符串常量
    bool,           // 布尔常量
    std::nullptr_t  // null常量
>;

// 字节码函数
struct BytecodeFunction {
    std::string name;                   // 函数名
    std::vector<Instruction> code;      // 字节码指令序列
    std::vector<std::string> locals;    // 局部变量名
    std::vector<std::string> params;    // 参数名
    uint32_t maxStackSize;              // 最大栈深度
    
    BytecodeFunction(const std::string& n = "") : name(n), maxStackSize(0) {}
};

// 字节码模块
class BytecodeModule {
private:
    std::vector<ConstantValue> constants;           // 常量池
    std::vector<BytecodeFunction> functions;        // 函数定义
    std::map<std::string, size_t> functionIndex;    // 函数名到索引的映射
    
public:
    // 常量池操作
    size_t addConstant(const ConstantValue& value);
    const ConstantValue& getConstant(size_t index) const;
    
    // 函数操作
    size_t addFunction(const BytecodeFunction& func);
    BytecodeFunction& getFunction(size_t index);
    const BytecodeFunction& getFunction(size_t index) const;
    size_t getFunctionIndex(const std::string& name) const;
    bool hasFunction(const std::string& name) const;
    
    // 获取常量池和函数列表
    const std::vector<ConstantValue>& getConstants() const { return constants; }
    const std::vector<BytecodeFunction>& getFunctions() const { return functions; }
    
    // 序列化和反序列化
    void serializeToFile(const std::string& filename) const;
    static BytecodeModule deserializeFromFile(const std::string& filename);
};

// 字节码编译器：将AST编译为字节码
class BytecodeCompiler {
private:
    BytecodeModule module;
    BytecodeFunction* currentFunction;
    
    // 符号表：变量名到索引的映射
    std::map<std::string, size_t> localVars;
    std::vector<std::string> localVarNames;
    
    // 标签和跳转目标
    std::map<std::string, size_t> labels;
    std::vector<std::pair<size_t, std::string>> pendingJumps;
    
    // 常量折叠优化
    bool optimizeConstants;
    
public:
    BytecodeCompiler(bool optimize = true) : currentFunction(nullptr), optimizeConstants(optimize) {}
    
    // 编译AST为字节码
    BytecodeModule compile(const std::shared_ptr<ProgramNode>& ast);
    
    // 获取编译后的模块
    const BytecodeModule& getModule() const { return module; }
    
private:
    // 编译各种AST节点
    void compileNode(const std::shared_ptr<ASTNode>& node);
    void compileProgram(const std::shared_ptr<ProgramNode>& node);
    void compileVariableDeclaration(const std::shared_ptr<VariableDeclarationNode>& node);
    void compileAssignment(const std::shared_ptr<AssignmentNode>& node);
    void compileBinaryOperation(const std::shared_ptr<BinaryOperationNode>& node);
    void compileNumber(const std::shared_ptr<NumberNode>& node);
    void compileString(const std::shared_ptr<StringNode>& node);
    void compileBool(const std::shared_ptr<BoolNode>& node);
    void compileIdentifier(const std::shared_ptr<IdentifierNode>& node);
    void compilePrint(const std::shared_ptr<PrintNode>& node);
    void compileIf(const std::shared_ptr<IfNode>& node);
    void compileWhileLoop(const std::shared_ptr<WhileLoopNode>& node);
    void compileForLoop(const std::shared_ptr<ForLoopNode>& node);
    void compileFunctionDeclaration(const std::shared_ptr<FunctionDeclarationNode>& node);
    void compileFunctionCall(const std::shared_ptr<FunctionCallNode>& node);
    void compileReturn(const std::shared_ptr<ReturnNode>& node);
    void compileArrayLiteral(const std::shared_ptr<ArrayLiteralNode>& node);
    
    // 辅助方法
    size_t addConstantToPool(const ConstantValue& value);
    size_t getLocalVarIndex(const std::string& name);
    size_t declareLocalVar(const std::string& name);
    void emit(Opcode opcode, uint32_t operand = 0);
    void patchJumps();
    
    // 常量折叠优化
    std::shared_ptr<ASTNode> foldConstants(const std::shared_ptr<ASTNode>& node);
    bool isConstant(const std::shared_ptr<ASTNode>& node) const;
    std::shared_ptr<ASTNode> evaluateConstantExpression(const std::shared_ptr<BinaryOperationNode>& node);
};

} // namespace CC_Bytecode

#endif // BYTECODE_H
