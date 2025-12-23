// 版权声明
// 版权所有 (c) 2025 陈超
// 保留所有权利
//
// 本软件及其相关文档文件（以下简称"软件"）的版权归陈超所有。
// 陈超保留所有权利，除非明确授权，否则不得复制、修改、分发或使用本软件。

#include "bytecode.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <cmath>
#include <cstring>

namespace CC_Bytecode {

// BytecodeModule 方法实现

size_t BytecodeModule::addConstant(const ConstantValue& value) {
    constants.push_back(value);
    return constants.size() - 1;
}

const ConstantValue& BytecodeModule::getConstant(size_t index) const {
    if (index >= constants.size()) {
        throw std::out_of_range("常量索引越界");
    }
    return constants[index];
}

size_t BytecodeModule::addFunction(const BytecodeFunction& func) {
    functions.push_back(func);
    size_t index = functions.size() - 1;
    functionIndex[func.name] = index;
    return index;
}

BytecodeFunction& BytecodeModule::getFunction(size_t index) {
    if (index >= functions.size()) {
        throw std::out_of_range("函数索引越界");
    }
    return functions[index];
}

const BytecodeFunction& BytecodeModule::getFunction(size_t index) const {
    if (index >= functions.size()) {
        throw std::out_of_range("函数索引越界");
    }
    return functions[index];
}

size_t BytecodeModule::getFunctionIndex(const std::string& name) const {
    auto it = functionIndex.find(name);
    if (it == functionIndex.end()) {
        throw std::runtime_error("未找到函数: " + name);
    }
    return it->second;
}

bool BytecodeModule::hasFunction(const std::string& name) const {
    return functionIndex.find(name) != functionIndex.end();
}

void BytecodeModule::serializeToFile(const std::string& filename) const {
    // 简化实现：将常量池和函数信息写入文件
    std::ofstream file(filename, std::ios::binary);
    if (!file) {
        throw std::runtime_error("无法打开文件: " + filename);
    }
    
    // 写入常量池大小
    uint32_t constCount = constants.size();
    file.write(reinterpret_cast<const char*>(&constCount), sizeof(constCount));
    
    // 写入常量池
    for (const auto& constant : constants) {
        // 确定常量类型并写入
        if (std::holds_alternative<double>(constant)) {
            uint8_t type = 0; // 数值类型
            double value = std::get<double>(constant);
            file.write(reinterpret_cast<const char*>(&type), sizeof(type));
            file.write(reinterpret_cast<const char*>(&value), sizeof(value));
        } else if (std::holds_alternative<std::string>(constant)) {
            uint8_t type = 1; // 字符串类型
            const std::string& value = std::get<std::string>(constant);
            uint32_t len = value.size();
            file.write(reinterpret_cast<const char*>(&type), sizeof(type));
            file.write(reinterpret_cast<const char*>(&len), sizeof(len));
            file.write(value.data(), len);
        } else if (std::holds_alternative<bool>(constant)) {
            uint8_t type = 2; // 布尔类型
            bool value = std::get<bool>(constant);
            file.write(reinterpret_cast<const char*>(&type), sizeof(type));
            file.write(reinterpret_cast<const char*>(&value), sizeof(value));
        } else {
            uint8_t type = 3; // null类型
            file.write(reinterpret_cast<const char*>(&type), sizeof(type));
        }
    }
    
    // 写入函数数量
    uint32_t funcCount = functions.size();
    file.write(reinterpret_cast<const char*>(&funcCount), sizeof(funcCount));
    
    // 写入每个函数
    for (const auto& func : functions) {
        // 写入函数名
        uint32_t nameLen = func.name.size();
        file.write(reinterpret_cast<const char*>(&nameLen), sizeof(nameLen));
        file.write(func.name.data(), nameLen);
        
        // 写入指令数量
        uint32_t codeSize = func.code.size();
        file.write(reinterpret_cast<const char*>(&codeSize), sizeof(codeSize));
        
        // 写入指令
        for (const auto& instr : func.code) {
            uint8_t opcode = static_cast<uint8_t>(instr.opcode);
            file.write(reinterpret_cast<const char*>(&opcode), sizeof(opcode));
            file.write(reinterpret_cast<const char*>(&instr.operand), sizeof(instr.operand));
        }
        
        // 写入局部变量数量
        uint32_t localCount = func.locals.size();
        file.write(reinterpret_cast<const char*>(&localCount), sizeof(localCount));
        
        // 写入局部变量名
        for (const auto& local : func.locals) {
            uint32_t localLen = local.size();
            file.write(reinterpret_cast<const char*>(&localLen), sizeof(localLen));
            file.write(local.data(), localLen);
        }
        
        // 写入参数数量
        uint32_t paramCount = func.params.size();
        file.write(reinterpret_cast<const char*>(&paramCount), sizeof(paramCount));
        
        // 写入参数名
        for (const auto& param : func.params) {
            uint32_t paramLen = param.size();
            file.write(reinterpret_cast<const char*>(&paramLen), sizeof(paramLen));
            file.write(param.data(), paramLen);
        }
        
        // 写入最大栈深度
        file.write(reinterpret_cast<const char*>(&func.maxStackSize), sizeof(func.maxStackSize));
    }
}

BytecodeModule BytecodeModule::deserializeFromFile(const std::string& filename) {
    BytecodeModule module;
    std::ifstream file(filename, std::ios::binary);
    if (!file) {
        throw std::runtime_error("无法打开文件: " + filename);
    }
    
    // 读取常量池大小
    uint32_t constCount;
    file.read(reinterpret_cast<char*>(&constCount), sizeof(constCount));
    
    // 读取常量池
    for (uint32_t i = 0; i < constCount; i++) {
        uint8_t type;
        file.read(reinterpret_cast<char*>(&type), sizeof(type));
        
        switch (type) {
            case 0: { // 数值类型
                double value;
                file.read(reinterpret_cast<char*>(&value), sizeof(value));
                module.addConstant(value);
                break;
            }
            case 1: { // 字符串类型
                uint32_t len;
                file.read(reinterpret_cast<char*>(&len), sizeof(len));
                std::string value(len, '\0');
                file.read(&value[0], len);
                module.addConstant(value);
                break;
            }
            case 2: { // 布尔类型
                bool value;
                file.read(reinterpret_cast<char*>(&value), sizeof(value));
                module.addConstant(value);
                break;
            }
            case 3: { // null类型
                module.addConstant(nullptr);
                break;
            }
            default:
                throw std::runtime_error("未知的常量类型");
        }
    }
    
    // 读取函数数量
    uint32_t funcCount;
    file.read(reinterpret_cast<char*>(&funcCount), sizeof(funcCount));
    
    // 读取每个函数
    for (uint32_t i = 0; i < funcCount; i++) {
        BytecodeFunction func;
        
        // 读取函数名
        uint32_t nameLen;
        file.read(reinterpret_cast<char*>(&nameLen), sizeof(nameLen));
        func.name.resize(nameLen);
        file.read(&func.name[0], nameLen);
        
        // 读取指令数量
        uint32_t codeSize;
        file.read(reinterpret_cast<char*>(&codeSize), sizeof(codeSize));
        
        // 读取指令
        for (uint32_t j = 0; j < codeSize; j++) {
            uint8_t opcode;
            uint32_t operand;
            file.read(reinterpret_cast<char*>(&opcode), sizeof(opcode));
            file.read(reinterpret_cast<char*>(&operand), sizeof(operand));
            func.code.emplace_back(static_cast<Opcode>(opcode), operand);
        }
        
        // 读取局部变量数量
        uint32_t localCount;
        file.read(reinterpret_cast<char*>(&localCount), sizeof(localCount));
        
        // 读取局部变量名
        for (uint32_t j = 0; j < localCount; j++) {
            uint32_t localLen;
            file.read(reinterpret_cast<char*>(&localLen), sizeof(localLen));
            std::string local(localLen, '\0');
            file.read(&local[0], localLen);
            func.locals.push_back(local);
        }
        
        // 读取参数数量
        uint32_t paramCount;
        file.read(reinterpret_cast<char*>(&paramCount), sizeof(paramCount));
        
        // 读取参数名
        for (uint32_t j = 0; j < paramCount; j++) {
            uint32_t paramLen;
            file.read(reinterpret_cast<char*>(&paramLen), sizeof(paramLen));
            std::string param(paramLen, '\0');
            file.read(&param[0], paramLen);
            func.params.push_back(param);
        }
        
        // 读取最大栈深度
        file.read(reinterpret_cast<char*>(&func.maxStackSize), sizeof(func.maxStackSize));
        
        module.addFunction(func);
    }
    
    return module;
}

// BytecodeCompiler 方法实现

BytecodeModule BytecodeCompiler::compile(const std::shared_ptr<ProgramNode>& ast) {
    // 创建主函数
    BytecodeFunction mainFunc("main");
    currentFunction = &mainFunc;
    
    // 编译程序
    compileProgram(ast);
    
    // 添加返回指令
    emit(Opcode::RET);
    
    // 计算最大栈深度（简化实现）
    currentFunction->maxStackSize = 16; // 默认值
    
    // 添加主函数到模块
    module.addFunction(mainFunc);
    
    return module;
}

void BytecodeCompiler::compileNode(const std::shared_ptr<ASTNode>& node) {
    if (!node) return;
    
    // 应用常量折叠优化
    std::shared_ptr<ASTNode> optimizedNode = optimizeConstants ? foldConstants(node) : node;
    
    // 根据节点类型编译
    if (auto programNode = std::dynamic_pointer_cast<ProgramNode>(optimizedNode)) {
        compileProgram(programNode);
    } else if (auto varDeclNode = std::dynamic_pointer_cast<VariableDeclarationNode>(optimizedNode)) {
        compileVariableDeclaration(varDeclNode);
    } else if (auto assignNode = std::dynamic_pointer_cast<AssignmentNode>(optimizedNode)) {
        compileAssignment(assignNode);
    } else if (auto binOpNode = std::dynamic_pointer_cast<BinaryOperationNode>(optimizedNode)) {
        compileBinaryOperation(binOpNode);
    } else if (auto numberNode = std::dynamic_pointer_cast<NumberNode>(optimizedNode)) {
        compileNumber(numberNode);
    } else if (auto stringNode = std::dynamic_pointer_cast<StringNode>(optimizedNode)) {
        compileString(stringNode);
    } else if (auto boolNode = std::dynamic_pointer_cast<BoolNode>(optimizedNode)) {
        compileBool(boolNode);
    } else if (auto identifierNode = std::dynamic_pointer_cast<IdentifierNode>(optimizedNode)) {
        compileIdentifier(identifierNode);
    } else if (auto printNode = std::dynamic_pointer_cast<PrintNode>(optimizedNode)) {
        compilePrint(printNode);
    } else if (auto ifNode = std::dynamic_pointer_cast<IfNode>(optimizedNode)) {
        compileIf(ifNode);
    } else if (auto whileNode = std::dynamic_pointer_cast<WhileLoopNode>(optimizedNode)) {
        compileWhileLoop(whileNode);
    } else if (auto forNode = std::dynamic_pointer_cast<ForLoopNode>(optimizedNode)) {
        compileForLoop(forNode);
    } else if (auto funcDeclNode = std::dynamic_pointer_cast<FunctionDeclarationNode>(optimizedNode)) {
        compileFunctionDeclaration(funcDeclNode);
    } else if (auto funcCallNode = std::dynamic_pointer_cast<FunctionCallNode>(optimizedNode)) {
        compileFunctionCall(funcCallNode);
    } else if (auto returnNode = std::dynamic_pointer_cast<ReturnNode>(optimizedNode)) {
        compileReturn(returnNode);
    } else if (auto arrayNode = std::dynamic_pointer_cast<ArrayLiteralNode>(optimizedNode)) {
        compileArrayLiteral(arrayNode);
    } else {
        throw std::runtime_error("未知的AST节点类型");
    }
}

void BytecodeCompiler::compileProgram(const std::shared_ptr<ProgramNode>& node) {
    for (const auto& stmt : node->statements) {
        compileNode(stmt);
    }
}

void BytecodeCompiler::compileVariableDeclaration(const std::shared_ptr<VariableDeclarationNode>& node) {
    // 声明变量
    size_t varIndex = declareLocalVar(node->name);
    
    if (node->value) {
        // 编译初始值表达式
        compileNode(node->value);
        // 存储到变量
        emit(Opcode::STORE_VAR, varIndex);
    } else {
        // 没有初始值，加载null
        emit(Opcode::LOAD_NULL);
        emit(Opcode::STORE_VAR, varIndex);
    }
}

void BytecodeCompiler::compileAssignment(const std::shared_ptr<AssignmentNode>& node) {
    // 编译值表达式
    compileNode(node->value);
    
    // 获取变量索引
    size_t varIndex = getLocalVarIndex(node->name);
    
    // 存储到变量
    emit(Opcode::STORE_VAR, varIndex);
}

void BytecodeCompiler::compileBinaryOperation(const std::shared_ptr<BinaryOperationNode>& node) {
    // 处理逻辑运算符的短路求值
    if (node->op == "与" || node->op == "且" || node->op == "或") {
        // 编译左操作数
        compileNode(node->left);
        
        // 转换为布尔值
        emit(Opcode::TO_BOOL);
        
        // 创建标签
        std::string endLabel = "label_" + std::to_string(labels.size());
        std::string skipRightLabel = "skip_" + std::to_string(labels.size());
        
        if (node->op == "与" || node->op == "且") {
            // 如果左操作数为假，跳转到结束（结果为假）
            emit(Opcode::JMP_IF_FALSE, 0);
            pendingJumps.emplace_back(currentFunction->code.size() - 1, endLabel);
            
            // 编译右操作数
            compileNode(node->right);
            emit(Opcode::TO_BOOL);
            
            // 跳转到结束
            emit(Opcode::JMP, 0);
            pendingJumps.emplace_back(currentFunction->code.size() - 1, endLabel);
            
            // 左操作数为假的情况
            labels[skipRightLabel] = currentFunction->code.size();
            emit(Opcode::LOAD_CONST, addConstantToPool(false));
        } else if (node->op == "或") {
            // 如果左操作数为真，跳转到结束（结果为真）
            emit(Opcode::JMP_IF_TRUE, 0);
            pendingJumps.emplace_back(currentFunction->code.size() - 1, endLabel);
            
            // 编译右操作数
            compileNode(node->right);
            emit(Opcode::TO_BOOL);
            
            // 跳转到结束
            emit(Opcode::JMP, 0);
            pendingJumps.emplace_back(currentFunction->code.size() - 1, endLabel);
            
            // 左操作数为假的情况
            labels[skipRightLabel] = currentFunction->code.size();
            emit(Opcode::LOAD_CONST, addConstantToPool(true));
        }
        
        // 结束标签
        labels[endLabel] = currentFunction->code.size();
        return;
    }
    
    // 处理非运算符
    if (node->op == "非") {
        compileNode(node->right);
        emit(Opcode::TO_BOOL);
        emit(Opcode::NOT);
        return;
    }
    
    // 处理普通二元运算符
    compileNode(node->left);
    compileNode(node->right);
    
    // 根据运算符生成对应的字节码
    if (node->op == "+") {
        emit(Opcode::ADD);
    } else if (node->op == "-") {
        emit(Opcode::SUB);
    } else if (node->op == "*") {
        emit(Opcode::MUL);
    } else if (node->op == "/") {
        emit(Opcode::DIV);
    } else if (node->op == ">") {
        emit(Opcode::GT);
    } else if (node->op == "<") {
        emit(Opcode::LT);
    } else if (node->op == ">=") {
        emit(Opcode::GE);
    } else if (node->op == "<=") {
        emit(Opcode::LE);
    } else if (node->op == "==") {
        emit(Opcode::EQ);
    } else if (node->op == "!=") {
        emit(Opcode::NE);
    } else {
        throw std::runtime_error("未知的运算符: " + node->op);
    }
}

void BytecodeCompiler::compileNumber(const std::shared_ptr<NumberNode>& node) {
    size_t constIndex = addConstantToPool(node->value);
    emit(Opcode::LOAD_CONST, constIndex);
}

void BytecodeCompiler::compileString(const std::shared_ptr<StringNode>& node) {
    size_t constIndex = addConstantToPool(node->value);
    emit(Opcode::LOAD_CONST, constIndex);
}

void BytecodeCompiler::compileBool(const std::shared_ptr<BoolNode>& node) {
    size_t constIndex = addConstantToPool(node->value);
    emit(Opcode::LOAD_CONST, constIndex);
}

void BytecodeCompiler::compileIdentifier(const std::shared_ptr<IdentifierNode>& node) {
    size_t varIndex = getLocalVarIndex(node->name);
    emit(Opcode::LOAD_VAR, varIndex);
}

void BytecodeCompiler::compilePrint(const std::shared_ptr<PrintNode>& node) {
    compileNode(node->expression);
    emit(Opcode::PRINT);
}

void BytecodeCompiler::compileIf(const std::shared_ptr<IfNode>& node) {
    // 编译条件表达式
    compileNode(node->condition);
    emit(Opcode::TO_BOOL);
    
    // 创建标签
    std::string elseLabel = "else_" + std::to_string(labels.size());
    std::string endLabel = "endif_" + std::to_string(labels.size());
    
    // 如果条件为假，跳转到else分支或结束
    emit(Opcode::JMP_IF_FALSE, 0);
    pendingJumps.emplace_back(currentFunction->code.size() - 1, elseLabel);
    
    // 编译if分支
    compileNode(node->ifBranch);
    
    // 跳转到结束
    emit(Opcode::JMP, 0);
    pendingJumps.emplace_back(currentFunction->code.size() - 1, endLabel);
    
    // else标签
    labels[elseLabel] = currentFunction->code.size();
    
    // 编译else分支（如果有）
    if (node->elseBranch) {
        compileNode(node->elseBranch);
    }
    
    // 结束标签
    labels[endLabel] = currentFunction->code.size();
}

void BytecodeCompiler::compileWhileLoop(const std::shared_ptr<WhileLoopNode>& node) {
    // 创建标签
    std::string startLabel = "while_start_" + std::to_string(labels.size());
    std::string endLabel = "while_end_" + std::to_string(labels.size());
    
    // 开始标签
    labels[startLabel] = currentFunction->code.size();
    
    // 编译条件表达式
    compileNode(node->condition);
    emit(Opcode::TO_BOOL);
    
    // 如果条件为假，跳转到结束
    emit(Opcode::JMP_IF_FALSE, 0);
    pendingJumps.emplace_back(currentFunction->code.size() - 1, endLabel);
    
    // 编译循环体
    compileProgram(node->loopBody);
    
    // 跳回开始
    emit(Opcode::JMP, 0);
    pendingJumps.emplace_back(currentFunction->code.size() - 1, startLabel);
    
    // 结束标签
    labels[endLabel] = currentFunction->code.size();
}

void BytecodeCompiler::compileForLoop(const std::shared_ptr<ForLoopNode>& node) {
    // 创建标签
    std::string startLabel = "for_start_" + std::to_string(labels.size());
    std::string endLabel = "for_end_" + std::to_string(labels.size());
    
    // 编译初始化表达式
    if (node->initialization) {
        compileNode(node->initialization);
        emit(Opcode::POP); // 丢弃初始化结果
    }
    
    // 开始标签
    labels[startLabel] = currentFunction->code.size();
    
    // 编译条件表达式（如果有）
    if (node->condition) {
        compileNode(node->condition);
        emit(Opcode::TO_BOOL);
        
        // 如果条件为假，跳转到结束
        emit(Opcode::JMP_IF_FALSE, 0);
        pendingJumps.emplace_back(currentFunction->code.size() - 1, endLabel);
    }
    
    // 编译循环体
    compileProgram(node->loopBody);
    
    // 编译递增表达式（如果有）
    if (node->increment) {
        compileNode(node->increment);
        emit(Opcode::POP); // 丢弃递增结果
    }
    
    // 跳回开始
    emit(Opcode::JMP, 0);
    pendingJumps.emplace_back(currentFunction->code.size() - 1, startLabel);
    
    // 结束标签
    labels[endLabel] = currentFunction->code.size();
}

void BytecodeCompiler::compileFunctionDeclaration(const std::shared_ptr<FunctionDeclarationNode>& node) {
    // 创建新函数
    BytecodeFunction func(node->name);
    currentFunction = &func;
    
    // 清空局部变量表
    localVars.clear();
    localVarNames.clear();
    
    // 添加参数到局部变量
    for (const auto& param : node->parameters) {
        size_t paramIndex = declareLocalVar(param->name);
        func.params.push_back(param->name);
    }
    
    // 编译函数体
    compileProgram(node->body);
    
    // 添加返回指令（如果没有显式返回）
    emit(Opcode::RET);
    
    // 计算最大栈深度
    func.maxStackSize = 16; // 简化实现
    
    // 添加函数到模块
    module.addFunction(func);
    
    // 恢复当前函数（如果有）
    // 注意：这里简化处理，实际需要更复杂的作用域管理
}

void BytecodeCompiler::compileFunctionCall(const std::shared_ptr<FunctionCallNode>& node) {
    // 编译参数
    for (const auto& arg : node->arguments) {
        compileNode(arg);
    }
    
    // 调用函数
    emit(Opcode::CALL, module.getFunctionIndex(node->name));
}

void BytecodeCompiler::compileReturn(const std::shared_ptr<ReturnNode>& node) {
    if (node->value) {
        compileNode(node->value);
    } else {
        emit(Opcode::LOAD_NULL);
    }
    emit(Opcode::RET);
}

void BytecodeCompiler::compileArrayLiteral(const std::shared_ptr<ArrayLiteralNode>& node) {
    // 创建新数组
    emit(Opcode::NEW_ARRAY);
    
    // 添加元素
    for (size_t i = 0; i < node->elements.size(); i++) {
        // 复制数组引用
        emit(Opcode::DUP);
        
        // 编译元素值
        compileNode(node->elements[i]);
        
        // 设置数组元素
        emit(Opcode::ARRAY_SET, i);
    }
}

// 辅助方法实现

size_t BytecodeCompiler::addConstantToPool(const ConstantValue& value) {
    return module.addConstant(value);
}

size_t BytecodeCompiler::getLocalVarIndex(const std::string& name) {
    auto it = localVars.find(name);
    if (it == localVars.end()) {
        throw std::runtime_error("未定义的变量: " + name);
    }
    return it->second;
}

size_t BytecodeCompiler::declareLocalVar(const std::string& name) {
    auto it = localVars.find(name);
    if (it != localVars.end()) {
        // 变量已声明，返回现有索引
        return it->second;
    }
    
    // 添加新变量
    size_t index = localVarNames.size();
    localVars[name] = index;
    localVarNames.push_back(name);
    
    // 更新当前函数的局部变量列表
    if (currentFunction) {
        currentFunction->locals.push_back(name);
    }
    
    return index;
}

void BytecodeCompiler::emit(Opcode opcode, uint32_t operand) {
    if (!currentFunction) {
        throw std::runtime_error("没有当前函数");
    }
    currentFunction->code.emplace_back(opcode, operand);
}

void BytecodeCompiler::patchJumps() {
    for (const auto& [instrIndex, label] : pendingJumps) {
        auto it = labels.find(label);
        if (it == labels.end()) {
            throw std::runtime_error("未定义的标签: " + label);
        }
        
        // 计算跳转偏移
        uint32_t target = it->second;
        currentFunction->code[instrIndex].operand = target;
    }
    pendingJumps.clear();
}

// 常量折叠优化实现

std::shared_ptr<ASTNode> BytecodeCompiler::foldConstants(const std::shared_ptr<ASTNode>& node) {
    if (!node) return nullptr;
    
    // 检查是否是常量表达式
    if (isConstant(node)) {
        return node;
    }
    
    // 尝试折叠二元运算
    if (auto binOpNode = std::dynamic_pointer_cast<BinaryOperationNode>(node)) {
        auto folded = evaluateConstantExpression(binOpNode);
        if (folded) {
            return folded;
        }
        
        // 递归折叠子表达式
        auto leftFolded = foldConstants(binOpNode->left);
        auto rightFolded = foldConstants(binOpNode->right);
        
        if (leftFolded != binOpNode->left || rightFolded != binOpNode->right) {
            // 创建新的节点
            auto newNode = std::make_shared<BinaryOperationNode>(
                binOpNode->op, leftFolded, rightFolded,
                binOpNode->location.line, binOpNode->location.column);
            
            // 尝试再次折叠
            return foldConstants(newNode);
        }
    }
    
    // 对于其他节点类型，递归处理子节点
    if (auto programNode = std::dynamic_pointer_cast<ProgramNode>(node)) {
        auto newProgram = std::make_shared<ProgramNode>(
            programNode->location.line, programNode->location.column);
        
        for (const auto& stmt : programNode->statements) {
            newProgram->statements.push_back(foldConstants(stmt));
        }
        return newProgram;
    }
    
    if (auto varDeclNode = std::dynamic_pointer_cast<VariableDeclarationNode>(node)) {
        auto newValue = foldConstants(varDeclNode->value);
        return std::make_shared<VariableDeclarationNode>(
            varDeclNode->type, varDeclNode->name, newValue,
            varDeclNode->location.line, varDeclNode->location.column);
    }
    
    if (auto assignNode = std::dynamic_pointer_cast<AssignmentNode>(node)) {
        auto newValue = foldConstants(assignNode->value);
        return std::make_shared<AssignmentNode>(
            assignNode->name, newValue,
            assignNode->location.line, assignNode->location.column);
    }
    
    if (auto ifNode = std::dynamic_pointer_cast<IfNode>(node)) {
        auto newCondition = foldConstants(ifNode->condition);
        auto newIfBranch = foldConstants(ifNode->ifBranch);
        auto newElseBranch = foldConstants(ifNode->elseBranch);
        
        return std::make_shared<IfNode>(
            newCondition, newIfBranch, newElseBranch,
            ifNode->location.line, ifNode->location.column);
    }
    
    if (auto printNode = std::dynamic_pointer_cast<PrintNode>(node)) {
        auto newExpr = foldConstants(printNode->expression);
        return std::make_shared<PrintNode>(
            newExpr, printNode->location.line, printNode->location.column);
    }
    
    // 对于其他节点类型，返回原节点
    return node;
}

bool BytecodeCompiler::isConstant(const std::shared_ptr<ASTNode>& node) const {
    if (!node) return false;
    
    return std::dynamic_pointer_cast<NumberNode>(node) != nullptr ||
           std::dynamic_pointer_cast<StringNode>(node) != nullptr ||
           std::dynamic_pointer_cast<BoolNode>(node) != nullptr;
}

std::shared_ptr<ASTNode> BytecodeCompiler::evaluateConstantExpression(
    const std::shared_ptr<BinaryOperationNode>& node) {
    
    // 检查两个操作数是否都是常量
    if (!isConstant(node->left) || !isConstant(node->right)) {
        return nullptr;
    }
    
    // 获取常量值
    auto leftNum = std::dynamic_pointer_cast<NumberNode>(node->left);
    auto rightNum = std::dynamic_pointer_cast<NumberNode>(node->right);
    auto leftStr = std::dynamic_pointer_cast<StringNode>(node->left);
    auto rightStr = std::dynamic_pointer_cast<StringNode>(node->right);
    auto leftBool = std::dynamic_pointer_cast<BoolNode>(node->left);
    auto rightBool = std::dynamic_pointer_cast<BoolNode>(node->right);
    
    // 数值运算
    if (leftNum && rightNum) {
        double leftVal = leftNum->value;
        double rightVal = rightNum->value;
        double result = 0.0;
        
        if (node->op == "+") {
            result = leftVal + rightVal;
        } else if (node->op == "-") {
            result = leftVal - rightVal;
        } else if (node->op == "*") {
            result = leftVal * rightVal;
        } else if (node->op == "/") {
            if (rightVal == 0) return nullptr; // 除零错误，不折叠
            result = leftVal / rightVal;
        } else if (node->op == ">") {
            return std::make_shared<BoolNode>(leftVal > rightVal,
                node->location.line, node->location.column);
        } else if (node->op == "<") {
            return std::make_shared<BoolNode>(leftVal < rightVal,
                node->location.line, node->location.column);
        } else if (node->op == ">=") {
            return std::make_shared<BoolNode>(leftVal >= rightVal,
                node->location.line, node->location.column);
        } else if (node->op == "<=") {
            return std::make_shared<BoolNode>(leftVal <= rightVal,
                node->location.line, node->location.column);
        } else if (node->op == "==") {
            return std::make_shared<BoolNode>(leftVal == rightVal,
                node->location.line, node->location.column);
        } else if (node->op == "!=") {
            return std::make_shared<BoolNode>(leftVal != rightVal,
                node->location.line, node->location.column);
        } else {
            return nullptr;
        }
        
        return std::make_shared<NumberNode>(result,
            node->location.line, node->location.column);
    }
    
    // 字符串连接
    if (leftStr && rightStr && node->op == "+") {
        std::string result = leftStr->value + rightStr->value;
        return std::make_shared<StringNode>(result,
            node->location.line, node->location.column);
    }
    
    // 布尔运算
    if (leftBool && rightBool) {
        bool leftVal = leftBool->value;
        bool rightVal = rightBool->value;
        bool result = false;
        
        if (node->op == "与" || node->op == "且") {
            result = leftVal && rightVal;
        } else if (node->op == "或") {
            result = leftVal || rightVal;
        } else if (node->op == "==") {
            result = leftVal == rightVal;
        } else if (node->op == "!=") {
            result = leftVal != rightVal;
        } else {
            return nullptr;
        }
        
        return std::make_shared<BoolNode>(result,
            node->location.line, node->location.column);
    }
    
    // 非运算符
    if (node->op == "非" && rightBool) {
        bool result = !rightBool->value;
        return std::make_shared<BoolNode>(result,
            node->location.line, node->location.column);
    }
    
    return nullptr;
}

} // namespace CC_Bytecode
