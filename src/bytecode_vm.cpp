// 版权声明
// 版权所有 (c) 2025 陈超
// 保留所有权利
//
// 本软件及其相关文档文件（以下简称"软件"）的版权归陈超所有。
// 陈超保留所有权利，除非明确授权，否则不得复制、修改、分发或使用本软件。

#include "bytecode_vm.h"
#include <iostream>
#include <sstream>
#include <cmath>
#include <cassert>

namespace CC_Bytecode {

// VMValue 方法实现

std::string VMValue::toString() const {
    switch (type) {
        case Type::NULL_TYPE:
            return "null";
        case Type::NUMBER: {
            std::ostringstream oss;
            oss << numberValue;
            return oss.str();
        }
        case Type::STRING:
            return stringValue;
        case Type::BOOL:
            return boolValue ? "true" : "false";
        case Type::ARRAY: {
            std::ostringstream oss;
            oss << "[";
            for (size_t i = 0; i < arrayValue.size(); ++i) {
                if (i > 0) oss << ", ";
                oss << arrayValue[i].toString();
            }
            oss << "]";
            return oss.str();
        }
        case Type::FUNCTION:
            return "<function:" + std::to_string(functionIndex) + ">";
        default:
            return "<unknown>";
    }
}

VMValue VMValue::toNumber() const {
    switch (type) {
        case Type::NUMBER:
            return *this;
        case Type::STRING:
            try {
                return VMValue(std::stod(stringValue));
            } catch (...) {
                return VMValue(0.0);
            }
        case Type::BOOL:
            return VMValue(boolValue ? 1.0 : 0.0);
        case Type::NULL_TYPE:
            return VMValue(0.0);
        case Type::ARRAY:
            return VMValue(static_cast<double>(arrayValue.size()));
        default:
            return VMValue(0.0);
    }
}

VMValue VMValue::toStringValue() const {
    return VMValue(toString());
}

VMValue VMValue::toBool() const {
    switch (type) {
        case Type::BOOL:
            return *this;
        case Type::NUMBER:
            return VMValue(numberValue != 0.0);
        case Type::STRING:
            return VMValue(!stringValue.empty());
        case Type::NULL_TYPE:
            return VMValue(false);
        case Type::ARRAY:
            return VMValue(true);
        case Type::FUNCTION:
            return VMValue(true);
        default:
            return VMValue(false);
    }
}

// BytecodeVM 方法实现

BytecodeVM::BytecodeVM() : running(false) {
    registerBuiltins();
}

void BytecodeVM::loadModule(const BytecodeModule& mod) {
    module = mod;
    globals.clear();
    stack.clear();
    callStack.clear();
}

VMValue BytecodeVM::execute(const std::string& entryFunction) {
    if (!module.hasFunction(entryFunction)) {
        throw std::runtime_error("Entry function '" + entryFunction + "' not found");
    }
    
    size_t funcIndex = module.getFunctionIndex(entryFunction);
    const BytecodeFunction& func = module.getFunction(funcIndex);
    
    // 清除之前的执行状态
    stack.clear();
    callStack.clear();
    
    // 创建初始调用帧
    callStack.emplace_back(&func, 0);
    running = true;
    returnValue = VMValue(nullptr);
    
    try {
        run();
    } catch (const std::exception& e) {
        running = false;
        throw std::runtime_error("VM execution error: " + std::string(e.what()));
    }
    
    running = false;
    return returnValue;
}

void BytecodeVM::run() {
    while (running && !callStack.empty()) {
        CallFrame& frame = callStack.back();
        const BytecodeFunction* func = frame.function;
        
        if (frame.pc >= func->code.size()) {
            // 函数执行完毕
            callStack.pop_back();
            if (!callStack.empty()) {
                // 返回值已经在栈顶
                VMValue retVal = pop();
                push(retVal);
            }
            continue;
        }
        
        const Instruction& instr = func->code[frame.pc];
        frame.pc++;
        
        executeInstruction(instr);
    }
}

void BytecodeVM::executeInstruction(const Instruction& instr) {
    switch (instr.opcode) {
        case Opcode::LOAD_CONST: {
            const ConstantValue& constVal = module.getConstant(instr.operand);
            VMValue vmVal;
            
            if (std::holds_alternative<double>(constVal)) {
                vmVal = VMValue(std::get<double>(constVal));
            } else if (std::holds_alternative<std::string>(constVal)) {
                vmVal = VMValue(std::get<std::string>(constVal));
            } else if (std::holds_alternative<bool>(constVal)) {
                vmVal = VMValue(std::get<bool>(constVal));
            } else if (std::holds_alternative<std::nullptr_t>(constVal)) {
                vmVal = VMValue(nullptr);
            }
            
            push(vmVal);
            break;
        }
        
        case Opcode::LOAD_NULL:
            push(VMValue(nullptr));
            break;
            
        case Opcode::LOAD_VAR: {
            CallFrame& frame = callStack.back();
            size_t varIndex = instr.operand;
            if (varIndex < frame.locals.size()) {
                push(frame.locals[varIndex]);
            } else {
                throw std::runtime_error("Variable index out of bounds");
            }
            break;
        }
        
        case Opcode::STORE_VAR: {
            CallFrame& frame = callStack.back();
            size_t varIndex = instr.operand;
            if (varIndex < frame.locals.size()) {
                frame.locals[varIndex] = pop();
            } else {
                throw std::runtime_error("Variable index out of bounds");
            }
            break;
        }
        
        case Opcode::DECLARE_VAR: {
            // 声明变量，初始化为null
            CallFrame& frame = callStack.back();
            size_t varIndex = instr.operand;
            if (varIndex >= frame.locals.size()) {
                frame.locals.resize(varIndex + 1);
            }
            frame.locals[varIndex] = VMValue(nullptr);
            break;
        }
        
        case Opcode::ADD: {
            VMValue right = pop();
            VMValue left = pop();
            
            if (left.isNumber() && right.isNumber()) {
                push(VMValue(left.asNumber() + right.asNumber()));
            } else if (left.isString() || right.isString()) {
                push(VMValue(left.toString() + right.toString()));
            } else {
                // 尝试转换为数字
                VMValue leftNum = left.toNumber();
                VMValue rightNum = right.toNumber();
                push(VMValue(leftNum.asNumber() + rightNum.asNumber()));
            }
            break;
        }
        
        case Opcode::SUB: {
            VMValue right = pop();
            VMValue left = pop();
            
            VMValue leftNum = left.toNumber();
            VMValue rightNum = right.toNumber();
            push(VMValue(leftNum.asNumber() - rightNum.asNumber()));
            break;
        }
        
        case Opcode::MUL: {
            VMValue right = pop();
            VMValue left = pop();
            
            VMValue leftNum = left.toNumber();
            VMValue rightNum = right.toNumber();
            push(VMValue(leftNum.asNumber() * rightNum.asNumber()));
            break;
        }
        
        case Opcode::DIV: {
            VMValue right = pop();
            VMValue left = pop();
            
            VMValue leftNum = left.toNumber();
            VMValue rightNum = right.toNumber();
            
            if (rightNum.asNumber() == 0.0) {
                throw std::runtime_error("Division by zero");
            }
            
            push(VMValue(leftNum.asNumber() / rightNum.asNumber()));
            break;
        }
        
        case Opcode::NEG: {
            VMValue val = pop();
            VMValue num = val.toNumber();
            push(VMValue(-num.asNumber()));
            break;
        }
        
        case Opcode::EQ: {
            VMValue right = pop();
            VMValue left = pop();
            
            bool equal = false;
            if (left.getType() == right.getType()) {
                switch (left.getType()) {
                    case VMValue::Type::NULL_TYPE:
                        equal = true;
                        break;
                    case VMValue::Type::NUMBER:
                        equal = left.asNumber() == right.asNumber();
                        break;
                    case VMValue::Type::STRING:
                        equal = left.asString() == right.asString();
                        break;
                    case VMValue::Type::BOOL:
                        equal = left.asBool() == right.asBool();
                        break;
                    default:
                        equal = false;
                }
            }
            
            push(VMValue(equal));
            break;
        }
        
        case Opcode::NE: {
            VMValue right = pop();
            VMValue left = pop();
            
            bool notEqual = false;
            if (left.getType() == right.getType()) {
                switch (left.getType()) {
                    case VMValue::Type::NULL_TYPE:
                        notEqual = false;
                        break;
                    case VMValue::Type::NUMBER:
                        notEqual = left.asNumber() != right.asNumber();
                        break;
                    case VMValue::Type::STRING:
                        notEqual = left.asString() != right.asString();
                        break;
                    case VMValue::Type::BOOL:
                        notEqual = left.asBool() != right.asBool();
                        break;
                    default:
                        notEqual = true;
                }
            } else {
                notEqual = true;
            }
            
            push(VMValue(notEqual));
            break;
        }
        
        case Opcode::LT: {
            VMValue right = pop();
            VMValue left = pop();
            
            VMValue leftNum = left.toNumber();
            VMValue rightNum = right.toNumber();
            push(VMValue(leftNum.asNumber() < rightNum.asNumber()));
            break;
        }
        
        case Opcode::LE: {
            VMValue right = pop();
            VMValue left = pop();
            
            VMValue leftNum = left.toNumber();
            VMValue rightNum = right.toNumber();
            push(VMValue(leftNum.asNumber() <= rightNum.asNumber()));
            break;
        }
        
        case Opcode::GT: {
            VMValue right = pop();
            VMValue left = pop();
            
            VMValue leftNum = left.toNumber();
            VMValue rightNum = right.toNumber();
            push(VMValue(leftNum.asNumber() > rightNum.asNumber()));
            break;
        }
        
        case Opcode::GE: {
            VMValue right = pop();
            VMValue left = pop();
            
            VMValue leftNum = left.toNumber();
            VMValue rightNum = right.toNumber();
            push(VMValue(leftNum.asNumber() >= rightNum.asNumber()));
            break;
        }
        
        case Opcode::AND: {
            VMValue right = pop();
            VMValue left = pop();
            
            VMValue leftBool = left.toBool();
            VMValue rightBool = right.toBool();
            push(VMValue(leftBool.asBool() && rightBool.asBool()));
            break;
        }
        
        case Opcode::OR: {
            VMValue right = pop();
            VMValue left = pop();
            
            VMValue leftBool = left.toBool();
            VMValue rightBool = right.toBool();
            push(VMValue(leftBool.asBool() || rightBool.asBool()));
            break;
        }
        
        case Opcode::NOT: {
            VMValue val = pop();
            VMValue boolVal = val.toBool();
            push(VMValue(!boolVal.asBool()));
            break;
        }
        
        case Opcode::JMP: {
            CallFrame& frame = callStack.back();
            frame.pc = instr.operand;
            break;
        }
        
        case Opcode::JMP_IF_TRUE: {
            VMValue cond = pop();
            VMValue boolCond = cond.toBool();
            if (boolCond.asBool()) {
                CallFrame& frame = callStack.back();
                frame.pc = instr.operand;
            }
            break;
        }
        
        case Opcode::JMP_IF_FALSE: {
            VMValue cond = pop();
            VMValue boolCond = cond.toBool();
            if (!boolCond.asBool()) {
                CallFrame& frame = callStack.back();
                frame.pc = instr.operand;
            }
            break;
        }
        
        case Opcode::CALL: {
            size_t funcIndex = instr.operand;
            size_t argCount = funcIndex; // 这里简化处理，实际应该从指令中获取参数数量
            
            // 收集参数
            std::vector<VMValue> args;
            for (size_t i = 0; i < argCount; ++i) {
                args.insert(args.begin(), pop()); // 逆序弹出
            }
            
            // 检查是否是内置函数
            if (funcIndex < 100) { // 假设内置函数索引小于100
                // 这里简化处理，实际应该根据函数名调用
                if (funcIndex == 0) { // print函数
                    VMValue result = builtinPrint(args);
                    push(result);
                }
            } else {
                // 用户函数调用
                VMValue result = callFunction(funcIndex - 100, args);
                push(result);
            }
            break;
        }
        
        case Opcode::RET: {
            if (callStack.size() > 1) {
                VMValue retVal = pop();
                callStack.pop_back();
                push(retVal);
            } else {
                // 顶层返回
                returnValue = pop();
                running = false;
            }
            break;
        }
        
        case Opcode::PRINT: {
            VMValue val = pop();
            std::cout << val.toString() << std::endl;
            push(VMValue(nullptr)); // print返回null
            break;
        }
        
        case Opcode::POP:
            pop();
            break;
            
        case Opcode::DUP: {
            VMValue val = top();
            push(val);
            break;
        }
        
        case Opcode::TO_NUMBER: {
            VMValue val = pop();
            push(val.toNumber());
            break;
        }
        
        case Opcode::TO_STRING: {
            VMValue val = pop();
            push(val.toStringValue());
            break;
        }
        
        case Opcode::TO_BOOL: {
            VMValue val = pop();
            push(val.toBool());
            break;
        }
        
        case Opcode::NEW_ARRAY: {
            size_t size = instr.operand;
            std::vector<VMValue> arr;
            for (size_t i = 0; i < size; ++i) {
                arr.insert(arr.begin(), pop()); // 逆序弹出
            }
            push(VMValue(arr));
            break;
        }
        
        case Opcode::ARRAY_GET: {
            VMValue indexVal = pop();
            VMValue arrayVal = pop();
            
            if (!arrayVal.isArray()) {
                throw std::runtime_error("Expected array");
            }
            
            VMValue indexNum = indexVal.toNumber();
            int64_t index = static_cast<int64_t>(indexNum.asNumber());
            
            if (index < 0 || index >= static_cast<int64_t>(arrayVal.asArray().size())) {
                throw std::runtime_error("Array index out of bounds");
            }
            
            push(arrayVal.asArray()[index]);
            break;
        }
        
        case Opcode::ARRAY_SET: {
            VMValue value = pop();
            VMValue indexVal = pop();
            VMValue arrayVal = pop();
            
            if (!arrayVal.isArray()) {
                throw std::runtime_error("Expected array");
            }
            
            VMValue indexNum = indexVal.toNumber();
            int64_t index = static_cast<int64_t>(indexNum.asNumber());
            
            if (index < 0 || index >= static_cast<int64_t>(arrayVal.asArray().size())) {
                throw std::runtime_error("Array index out of bounds");
            }
            
            arrayVal.asArray()[index] = value;
            push(value);
            break;
        }
        
        case Opcode::ARRAY_LEN: {
            VMValue arrayVal = pop();
            
            if (!arrayVal.isArray()) {
                throw std::runtime_error("Expected array");
            }
            
            push(VMValue(static_cast<double>(arrayVal.asArray().size())));
            break;
        }
        
        default:
            throw std::runtime_error("Unknown opcode");
    }
}

void BytecodeVM::push(const VMValue& value) {
    stack.push_back(value);
}

VMValue BytecodeVM::pop() {
    if (stack.empty()) {
        throw std::runtime_error("Stack underflow");
    }
    VMValue val = stack.back();
    stack.pop_back();
    return val;
}

VMValue& BytecodeVM::top() {
    if (stack.empty()) {
        throw std::runtime_error("Stack empty");
    }
    return stack.back();
}

VMValue BytecodeVM::callFunction(size_t funcIndex, const std::vector<VMValue>& args) {
    if (funcIndex >= module.getFunctions().size()) {
        throw std::runtime_error("Function index out of bounds");
    }
    
    const BytecodeFunction& func = module.getFunction(funcIndex);
    
    // 创建新的调用帧
    size_t framePtr = stack.size();
    callStack.emplace_back(&func, framePtr);
    
    // 设置参数
    CallFrame& newFrame = callStack.back();
    for (size_t i = 0; i < args.size() && i < func.params.size(); ++i) {
        size_t varIndex = i; // 简化：参数也是局部变量
        if (varIndex < newFrame.locals.size()) {
            newFrame.locals[varIndex] = args[i];
        }
    }
    
    // 执行函数
    run();
    
    // 获取返回值
    if (stack.size() > framePtr) {
        VMValue result = stack.back();
        stack.resize(framePtr);
        return result;
    }
    
    return VMValue(nullptr);
}

void BytecodeVM::registerBuiltins() {
    builtins["print"] = &BytecodeVM::builtinPrint;
    builtins["len"] = &BytecodeVM::builtinLen;
    builtins["type"] = &BytecodeVM::builtinType;
    builtins["toString"] = &BytecodeVM::builtinToString;
    builtins["toNumber"] = &BytecodeVM::builtinToNumber;
}

VMValue BytecodeVM::builtinPrint(const std::vector<VMValue>& args) {
    for (size_t i = 0; i < args.size(); ++i) {
        if (i > 0) std::cout << " ";
        std::cout << args[i].toString();
    }
    std::cout << std::endl;
    return VMValue(nullptr);
}

VMValue BytecodeVM::builtinLen(const std::vector<VMValue>& args) {
    if (args.size() != 1) {
        throw std::runtime_error("len() expects exactly 1 argument");
    }
    
    const VMValue& val = args[0];
    if (val.isString()) {
        return VMValue(static_cast<double>(val.asString().length()));
    } else if (val.isArray()) {
        return VMValue(static_cast<double>(val.asArray().size()));
    } else {
        throw std::runtime_error("len() expects string or array");
    }
}

VMValue BytecodeVM::builtinType(const std::vector<VMValue>& args) {
    if (args.size() != 1) {
        throw std::runtime_error("type() expects exactly 1 argument");
    }
    
    const VMValue& val = args[0];
    switch (val.getType()) {
        case VMValue::Type::NULL_TYPE:
            return VMValue("null");
        case VMValue::Type::NUMBER:
            return VMValue("number");
        case VMValue::Type::STRING:
            return VMValue("string");
        case VMValue::Type::BOOL:
            return VMValue("bool");
        case VMValue::Type::ARRAY:
            return VMValue("array");
        case VMValue::Type::FUNCTION:
            return VMValue("function");
        default:
            return VMValue("unknown");
    }
}

VMValue BytecodeVM::builtinToString(const std::vector<VMValue>& args) {
    if (args.size() != 1) {
        throw std::runtime_error("toString() expects exactly 1 argument");
    }
    
    return args[0].toStringValue();
}

VMValue BytecodeVM::builtinToNumber(const std::vector<VMValue>& args) {
    if (args.size() != 1) {
        throw std::runtime_error("toNumber() expects exactly 1 argument");
    }
    
    return args[0].toNumber();
}

VMValue BytecodeVM::getGlobal(const std::string& name) const {
    auto it = globals.find(name);
    if (it != globals.end()) {
        return it->second;
    }
    return VMValue(nullptr);
}

void BytecodeVM::setGlobal(const std::string& name, const VMValue& value) {
    globals[name] = value;
}

// BytecodeInterpreter 方法实现

BytecodeInterpreter::BytecodeInterpreter(bool useBytecodeMode) 
    : useBytecode(useBytecodeMode) {
}

void BytecodeInterpreter::executeProgram(const std::shared_ptr<ProgramNode>& program) {
    if (useBytecode) {
        // 使用字节码模式
        BytecodeModule module = compiler.compile(program);
        vm.loadModule(module);
        vm.execute("main");
    } else {
        // 使用原始解释器模式（调用基类方法）
        Interpreter::executeProgram(program);
    }
}

VMValue BytecodeInterpreter::executeBytecode(const BytecodeModule& module, const std::string& entryFunction) {
    vm.loadModule(module);
    return vm.execute(entryFunction);
}

} // namespace CC_Bytecode
