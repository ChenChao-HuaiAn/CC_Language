// 版权声明
// 版权所有 (c) 2025 陈超
// 保留所有权利
//
// 本软件及其相关文档文件（以下简称"软件"）的版权归陈超所有。
// 陈超保留所有权利，除非明确授权，否则不得复制、修改、分发或使用本软件。

#ifndef BYTECODE_VM_H
#define BYTECODE_VM_H

#include <cstdint>
#include <vector>
#include <string>
#include <stack>
#include <map>
#include <memory>
#include <functional>
#include "bytecode.h"
#include "interpreter.h"

namespace CC_Bytecode {

// 虚拟机执行时的值类型
class VMValue {
public:
    enum class Type {
        NULL_TYPE,
        NUMBER,
        STRING,
        BOOL,
        ARRAY,
        FUNCTION
    };
    
private:
    Type type;
    union {
        double numberValue;
        bool boolValue;
    };
    std::string stringValue;
    std::vector<VMValue> arrayValue;
    size_t functionIndex;  // 函数在模块中的索引
    
public:
    // 构造函数
    VMValue() : type(Type::NULL_TYPE), numberValue(0) {}
    VMValue(double value) : type(Type::NUMBER), numberValue(value) {}
    VMValue(const std::string& value) : type(Type::STRING), numberValue(0), stringValue(value) {}
    VMValue(bool value) : type(Type::BOOL), boolValue(value) {}
    VMValue(std::nullptr_t) : type(Type::NULL_TYPE), numberValue(0) {}
    VMValue(const std::vector<VMValue>& arr) : type(Type::ARRAY), numberValue(0), arrayValue(arr) {}
    VMValue(size_t funcIdx) : type(Type::FUNCTION), numberValue(0), functionIndex(funcIdx) {}
    
    // 复制构造函数
    VMValue(const VMValue& other) : type(other.type), numberValue(0) {
        switch (type) {
            case Type::NUMBER:
                numberValue = other.numberValue;
                break;
            case Type::STRING:
                new (&stringValue) std::string(other.stringValue);
                break;
            case Type::BOOL:
                boolValue = other.boolValue;
                break;
            case Type::ARRAY:
                new (&arrayValue) std::vector<VMValue>(other.arrayValue);
                break;
            case Type::FUNCTION:
                functionIndex = other.functionIndex;
                break;
            default:
                break;
        }
    }
    
    // 赋值运算符
    VMValue& operator=(const VMValue& other) {
        if (this != &other) {
            // 清理当前资源
            if (type == Type::STRING) {
                stringValue.~basic_string();
            } else if (type == Type::ARRAY) {
                arrayValue.~vector();
            }
            
            type = other.type;
            switch (type) {
                case Type::NUMBER:
                    numberValue = other.numberValue;
                    break;
                case Type::STRING:
                    new (&stringValue) std::string(other.stringValue);
                    break;
                case Type::BOOL:
                    boolValue = other.boolValue;
                    break;
                case Type::ARRAY:
                    new (&arrayValue) std::vector<VMValue>(other.arrayValue);
                    break;
                case Type::FUNCTION:
                    functionIndex = other.functionIndex;
                    break;
                default:
                    numberValue = 0;
                    break;
            }
        }
        return *this;
    }
    
    // 析构函数
    ~VMValue() {
        if (type == Type::STRING) {
            stringValue.~basic_string();
        } else if (type == Type::ARRAY) {
            arrayValue.~vector();
        }
    }
    
    // 类型检查
    Type getType() const { return type; }
    bool isNumber() const { return type == Type::NUMBER; }
    bool isString() const { return type == Type::STRING; }
    bool isBool() const { return type == Type::BOOL; }
    bool isNull() const { return type == Type::NULL_TYPE; }
    bool isArray() const { return type == Type::ARRAY; }
    bool isFunction() const { return type == Type::FUNCTION; }
    
    // 值获取
    double asNumber() const { return numberValue; }
    const std::string& asString() const { return stringValue; }
    bool asBool() const { return boolValue; }
    const std::vector<VMValue>& asArray() const { return arrayValue; }
    std::vector<VMValue>& asArray() { return arrayValue; }
    size_t asFunction() const { return functionIndex; }
    
    // 转换为字符串表示
    std::string toString() const;
    
    // 类型转换
    VMValue toNumber() const;
    VMValue toStringValue() const;
    VMValue toBool() const;
};

// 调用帧（Call Frame）
struct CallFrame {
    const BytecodeFunction* function;  // 当前执行的函数
    size_t pc;                         // 程序计数器
    size_t fp;                         // 帧指针（局部变量起始位置）
    std::vector<VMValue> locals;       // 局部变量
    
    CallFrame(const BytecodeFunction* func, size_t framePtr)
        : function(func), pc(0), fp(framePtr), locals(func->locals.size()) {}
};

// 字节码虚拟机
class BytecodeVM {
private:
    BytecodeModule module;                     // 字节码模块
    std::vector<VMValue> stack;                // 值栈
    std::vector<CallFrame> callStack;          // 调用栈
    std::map<std::string, VMValue> globals;    // 全局变量
    
    // 内置函数
    std::map<std::string, std::function<VMValue(const std::vector<VMValue>&)>> builtins;
    
    // 执行状态
    bool running;
    VMValue returnValue;
    
public:
    BytecodeVM();
    
    // 加载字节码模块
    void loadModule(const BytecodeModule& mod);
    
    // 执行入口函数
    VMValue execute(const std::string& entryFunction = "main");
    
    // 获取全局变量
    VMValue getGlobal(const std::string& name) const;
    
    // 设置全局变量
    void setGlobal(const std::string& name, const VMValue& value);
    
private:
    // 执行循环
    void run();
    
    // 指令执行方法
    void executeInstruction(const Instruction& instr);
    
    // 栈操作
    void push(const VMValue& value);
    VMValue pop();
    VMValue& top();
    
    // 辅助方法
    VMValue callFunction(size_t funcIndex, const std::vector<VMValue>& args);
    void registerBuiltins();
    
    // 内置函数实现
    static VMValue builtinPrint(const std::vector<VMValue>& args);
    static VMValue builtinLen(const std::vector<VMValue>& args);
    static VMValue builtinType(const std::vector<VMValue>& args);
    static VMValue builtinToString(const std::vector<VMValue>& args);
    static VMValue builtinToNumber(const std::vector<VMValue>& args);
};

// 集成到现有解释器的适配器
class BytecodeInterpreter : public Interpreter {
private:
    BytecodeCompiler compiler;
    BytecodeVM vm;
    bool useBytecode;
    
public:
    BytecodeInterpreter(bool useBytecodeMode = true);
    
    // 重写Interpreter的方法
    void executeProgram(const std::shared_ptr<ProgramNode>& program) override;
    
    // 设置是否使用字节码模式
    void setUseBytecode(bool use) { useBytecode = use; }
    
    // 获取编译后的模块
    const BytecodeModule& getModule() const { return compiler.getModule(); }
    
    // 直接执行字节码
    VMValue executeBytecode(const BytecodeModule& module, const std::string& entryFunction = "main");
};

} // namespace CC_Bytecode

#endif // BYTECODE_VM_H
