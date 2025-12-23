// 版权声明
// 版权所有 (c) 2025 陈超
// 保留所有权利
//
// 本软件及其相关文档文件（以下简称"软件"）的版权归陈超所有。
// 陈超保留所有权利，除非明确授权，否则不得复制、修改、分发或使用本软件。

#include "jit_compiler.h"
#include <iostream>
#include <cstring>

// 平台特定的内存分配
#ifdef _WIN32
#include <windows.h>
#else
#include <sys/mman.h>
#include <unistd.h>
#endif

namespace CC_Bytecode {

// JITCodeBlock 实现

JITCodeBlock::JITCodeBlock(uint8_t* codePtr, size_t codeSize)
    : code(codePtr), size(codeSize), executable(true) {
}

JITCodeBlock::~JITCodeBlock() {
    if (code) {
        JITCompiler::freeExecutableMemory(code, size);
    }
}

JITCodeBlock::JITCodeBlock(JITCodeBlock&& other) noexcept
    : code(other.code), size(other.size), executable(other.executable) {
    other.code = nullptr;
    other.size = 0;
    other.executable = false;
}

JITCodeBlock& JITCodeBlock::operator=(JITCodeBlock&& other) noexcept {
    if (this != &other) {
        if (code) {
            JITCompiler::freeExecutableMemory(code, size);
        }
        
        code = other.code;
        size = other.size;
        executable = other.executable;
        
        other.code = nullptr;
        other.size = 0;
        other.executable = false;
    }
    return *this;
}

JITCodeBlock::JITFunction JITCodeBlock::getFunction() const {
    return reinterpret_cast<JITFunction>(code);
}

// JITCompiler 实现

JITCompiler::JITCompiler(const JITConfig& cfg)
    : config(cfg), totalCodeSize(0) {
}

std::unique_ptr<JITCodeBlock> JITCompiler::compileFunction(const BytecodeFunction& func, const BytecodeModule& module) {
    // 根据平台生成机器码
    std::vector<uint8_t> machineCode;
    
#if defined(__x86_64__) || defined(_M_X64)
    machineCode = generateX64Code(func, module);
#elif defined(__aarch64__) || defined(_M_ARM64)
    machineCode = generateARM64Code(func, module);
#else
    // 不支持JIT的平台返回空指针
    std::cerr << "JIT compilation not supported on this platform" << std::endl;
    return nullptr;
#endif
    
    if (machineCode.empty()) {
        return nullptr;
    }
    
    // 分配可执行内存
    uint8_t* execMemory = allocateExecutableMemory(machineCode.size());
    if (!execMemory) {
        std::cerr << "Failed to allocate executable memory" << std::endl;
        return nullptr;
    }
    
    // 复制机器码到可执行内存
    std::memcpy(execMemory, machineCode.data(), machineCode.size());
    
    // 创建代码块
    auto codeBlock = std::make_unique<JITCodeBlock>(execMemory, machineCode.size());
    totalCodeSize += machineCode.size();
    
    return codeBlock;
}

JITCodeBlock* JITCompiler::getCompiledFunction(size_t funcIndex) {
    auto it = codeCache.find(funcIndex);
    if (it != codeCache.end()) {
        return it->second.get();
    }
    return nullptr;
}

bool JITCompiler::recordExecution(size_t funcIndex) {
    // 增加计数器
    hotCounters[funcIndex]++;
    
    // 检查是否达到热点阈值且尚未编译
    if (hotCounters[funcIndex] >= config.hotThreshold && 
        codeCache.find(funcIndex) == codeCache.end() &&
        totalCodeSize < config.maxCodeCacheSize) {
        return true;  // 应该编译
    }
    
    return false;
}

void JITCompiler::clearCache() {
    codeCache.clear();
    hotCounters.clear();
    totalCodeSize = 0;
}

    // 简化的x86_64代码生成
    std::vector<uint8_t> JITCompiler::generateX64Code(const BytecodeFunction& func, const BytecodeModule& module) {
        std::vector<uint8_t> code;
        
        // 这是一个简化的示例，只支持LOAD_CONST和ADD指令
        // 函数返回double值（在xmm0中），而不是VMValue对象
        
        // 添加调试：在代码开头插入一个断点指令（int3）
        // 这可以帮助调试，但在生产代码中应该移除
        // code.push_back(0xCC);  // int3
        
        // 函数序言
        // push rbp
        code.push_back(0x55);
        // mov rbp, rsp
        code.push_back(0x48); code.push_back(0x89); code.push_back(0xE5);
        
        // 保存参数
        // 注意：对于double(*)(void* context, const std::vector<VMValue>& args)签名，
        // 在Windows x64调用约定中：
        // 1. context参数在rcx中（因为double是小对象，直接通过xmm0返回）
        // 2. args参数在rdx中
        
        // 为影子空间（shadow space）分配栈空间（Windows x64要求至少32字节）
        // sub rsp, 32
        code.push_back(0x48); code.push_back(0x83); code.push_back(0xEC); code.push_back(0x20);
        
        // 保存context参数（在rcx中）
        // mov [rbp-8], rcx  (保存context)
        code.push_back(0x48); code.push_back(0x89); code.push_back(0x4D); code.push_back(0xF8);
        
        // 保存args参数（在rdx中）
        // mov [rbp-16], rdx  (保存args)
        code.push_back(0x48); code.push_back(0x89); code.push_back(0x55); code.push_back(0xF0);
    
    // 为局部变量分配栈空间
    size_t stackSize = func.locals.size() * 8;
    if (stackSize > 0) {
        if (stackSize <= 128) {
            // sub rsp, imm8
            code.push_back(0x48); code.push_back(0x83); code.push_back(0xEC);
            code.push_back(static_cast<uint8_t>(stackSize));
        } else {
            // sub rsp, imm32
            code.push_back(0x48); code.push_back(0x81); code.push_back(0xEC);
            uint32_t stackSize32 = static_cast<uint32_t>(stackSize);
            code.push_back(static_cast<uint8_t>(stackSize32 & 0xFF));
            code.push_back(static_cast<uint8_t>((stackSize32 >> 8) & 0xFF));
            code.push_back(static_cast<uint8_t>((stackSize32 >> 16) & 0xFF));
            code.push_back(static_cast<uint8_t>((stackSize32 >> 24) & 0xFF));
        }
    }
    
    // 模拟栈（使用xmm寄存器）
    // xmm0-xmm7用于浮点运算
    // 我们使用简单的寄存器分配：xmm0作为栈顶，xmm1作为次栈顶
    
    // 跟踪栈深度
    int stackDepth = 0;
    
    // 跟踪内存栈偏移量（用于保存临时值）
    int stackOffset = 0;
    
    // 跟踪是否已经处理了RET指令
    bool hasReturned = false;
    
    // 记录RET指令中跳转占位符的位置
    std::vector<size_t> retJumpPositions;
    
    // 遍历字节码指令
    for (const auto& instr : func.code) {
        switch (instr.opcode) {
            case Opcode::LOAD_CONST: {
                // 加载常量到xmm0（栈顶）
                size_t constIndex = instr.operand;
                const auto& constants = module.getConstants();
                if (constIndex < constants.size()) {
                    const ConstantValue& constVal = constants[constIndex];
                    
                    // 从variant中提取double值
                    double constValue = 0.0;
                    if (std::holds_alternative<double>(constVal)) {
                        constValue = std::get<double>(constVal);
                    } else if (std::holds_alternative<bool>(constVal)) {
                        constValue = std::get<bool>(constVal) ? 1.0 : 0.0;
                    } else if (std::holds_alternative<std::nullptr_t>(constVal)) {
                        constValue = 0.0;
                    }
                    // 字符串常量不支持转换为double
                    
                    // 如果栈不为空，需要将当前栈顶值移动到xmm1
                    if (stackDepth > 0) {
                        // 将当前栈顶值（xmm0）移动到xmm1
                        // movsd xmm1, xmm0
                        code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x10); code.push_back(0xC8);
                    }
                    
                    // 将常量值加载到xmm0
                    // 首先将常量值存储在代码中
                    uint64_t doubleBits;
                    std::memcpy(&doubleBits, &constValue, sizeof(double));
                    
                    // mov rax, constValueBits
                    code.push_back(0x48); code.push_back(0xB8);
                    for (int i = 0; i < 8; i++) {
                        code.push_back(static_cast<uint8_t>((doubleBits >> (i * 8)) & 0xFF));
                    }
                    
                    // movq xmm0, rax
                    code.push_back(0x66); code.push_back(0x48); code.push_back(0x0F); code.push_back(0x6E); code.push_back(0xC0);
                    
                    // 如果栈不为空，需要将xmm1（之前的栈顶值）保存到内存
                    if (stackDepth > 0) {
                        // 为临时值分配空间（如果需要）
                        if (stackOffset == 0) {
                            // 第一次保存值，需要分配空间
                            // sub rsp, 8
                            code.push_back(0x48); code.push_back(0x83); code.push_back(0xEC); code.push_back(0x08);
                        }
                        
                        // 保存之前的栈顶值到正确的偏移量
                        // movsd [rsp+stackOffset], xmm1
                        if (stackOffset == 0) {
                            // [rsp]
                            code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x11); code.push_back(0x0C); code.push_back(0x24);
                        } else {
                            // [rsp+offset]
                            code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x11); code.push_back(0x4C); code.push_back(0x24);
                            code.push_back(static_cast<uint8_t>(stackOffset));
                        }
                        
                        // 增加偏移量
                        stackOffset += 8;
                    }
                    
                    stackDepth++;
                }
                break;
            }
            
            case Opcode::ADD: {
                // 加法指令：从栈顶弹出两个值，相加，结果压栈
                if (stackDepth >= 2) {
                    // 计算次栈顶值的偏移量（stackOffset - 8，因为当前栈顶值还没有保存）
                    int secondOffset = stackOffset - 8;
                    
                    // 将xmm0（栈顶）保存到临时位置
                    // sub rsp, 8
                    code.push_back(0x48); code.push_back(0x83); code.push_back(0xEC); code.push_back(0x08);
                    // movsd [rsp], xmm0
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x11); code.push_back(0x04); code.push_back(0x24);
                    
                    // 从内存加载次栈顶到xmm1
                    // movsd xmm1, [rsp+secondOffset+8] (因为我们已经分配了8字节用于保存xmm0)
                    if (secondOffset == 0) {
                        // [rsp+8]
                        code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x10); code.push_back(0x4C); code.push_back(0x24); code.push_back(0x08);
                    } else {
                        // [rsp+secondOffset+8]
                        code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x10); code.push_back(0x4C); code.push_back(0x24);
                        code.push_back(static_cast<uint8_t>(secondOffset + 8));
                    }
                    
                    // 执行加法：xmm1 = xmm1 + xmm0
                    // addsd xmm1, xmm0
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x58); code.push_back(0xC8);
                    
                    // 将结果移动到xmm0
                    // movsd xmm0, xmm1
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x10); code.push_back(0xC1);
                    
                    // 恢复栈指针（释放临时存储）
                    // add rsp, 8
                    code.push_back(0x48); code.push_back(0x83); code.push_back(0xC4); code.push_back(0x08);
                    
                    // 减少stackOffset，因为我们弹出了一个值
                    stackOffset -= 8;
                    
                    stackDepth--;  // 弹出两个值，压入一个结果
                } else {
                    // 栈深度不足，生成错误处理代码
                    std::cerr << "Warning: Stack underflow in ADD instruction" << std::endl;
                }
                break;
            }
            
            case Opcode::SUB: {
                // 减法指令：从栈顶弹出两个值，相减，结果压栈
                if (stackDepth >= 2) {
                    // 计算次栈顶值的偏移量（stackOffset - 8，因为当前栈顶值还没有保存）
                    int secondOffset = stackOffset - 8;
                    
                    // 将xmm0（栈顶）保存到临时位置
                    // sub rsp, 8
                    code.push_back(0x48); code.push_back(0x83); code.push_back(0xEC); code.push_back(0x08);
                    // movsd [rsp], xmm0
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x11); code.push_back(0x04); code.push_back(0x24);
                    
                    // 从内存加载次栈顶到xmm1
                    // movsd xmm1, [rsp+secondOffset+8] (因为我们已经分配了8字节用于保存xmm0)
                    if (secondOffset == 0) {
                        // [rsp+8]
                        code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x10); code.push_back(0x4C); code.push_back(0x24); code.push_back(0x08);
                    } else {
                        // [rsp+secondOffset+8]
                        code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x10); code.push_back(0x4C); code.push_back(0x24);
                        code.push_back(static_cast<uint8_t>(secondOffset + 8));
                    }
                    
                    // 执行减法：xmm1 = xmm1 - xmm0
                    // subsd xmm1, xmm0
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x5C); code.push_back(0xC8);
                    
                    // 将结果移动到xmm0
                    // movsd xmm0, xmm1
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x10); code.push_back(0xC1);
                    
                    // 恢复栈指针（释放临时存储）
                    // add rsp, 8
                    code.push_back(0x48); code.push_back(0x83); code.push_back(0xC4); code.push_back(0x08);
                    
                    // 减少stackOffset，因为我们弹出了一个值
                    stackOffset -= 8;
                    
                    stackDepth--;  // 弹出两个值，压入一个结果
                } else {
                    std::cerr << "Warning: Stack underflow in SUB instruction" << std::endl;
                }
                break;
            }
            
            case Opcode::MUL: {
                // 乘法指令：从栈顶弹出两个值，相乘，结果压栈
                if (stackDepth >= 2) {
                    // 计算次栈顶值的偏移量（stackOffset - 8，因为当前栈顶值还没有保存）
                    int secondOffset = stackOffset - 8;
                    
                    // 将xmm0（栈顶）保存到临时位置
                    // sub rsp, 8
                    code.push_back(0x48); code.push_back(0x83); code.push_back(0xEC); code.push_back(0x08);
                    // movsd [rsp], xmm0
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x11); code.push_back(0x04); code.push_back(0x24);
                    
                    // 从内存加载次栈顶到xmm1
                    // movsd xmm1, [rsp+secondOffset+8] (因为我们已经分配了8字节用于保存xmm0)
                    if (secondOffset == 0) {
                        // [rsp+8]
                        code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x10); code.push_back(0x4C); code.push_back(0x24); code.push_back(0x08);
                    } else {
                        // [rsp+secondOffset+8]
                        code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x10); code.push_back(0x4C); code.push_back(0x24);
                        code.push_back(static_cast<uint8_t>(secondOffset + 8));
                    }
                    
                    // 执行乘法：xmm1 = xmm1 * xmm0
                    // mulsd xmm1, xmm0
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x59); code.push_back(0xC8);
                    
                    // 将结果移动到xmm0
                    // movsd xmm0, xmm1
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x10); code.push_back(0xC1);
                    
                    // 恢复栈指针（释放临时存储）
                    // add rsp, 8
                    code.push_back(0x48); code.push_back(0x83); code.push_back(0xC4); code.push_back(0x08);
                    
                    // 减少stackOffset，因为我们弹出了一个值
                    stackOffset -= 8;
                    
                    stackDepth--;  // 弹出两个值，压入一个结果
                } else {
                    std::cerr << "Warning: Stack underflow in MUL instruction" << std::endl;
                }
                break;
            }
            
            case Opcode::DIV: {
                // 除法指令：从栈顶弹出两个值，相除，结果压栈
                if (stackDepth >= 2) {
                    // 计算次栈顶值的偏移量（stackOffset - 8，因为当前栈顶值还没有保存）
                    int secondOffset = stackOffset - 8;
                    
                    // 将xmm0（栈顶）保存到临时位置
                    // sub rsp, 8
                    code.push_back(0x48); code.push_back(0x83); code.push_back(0xEC); code.push_back(0x08);
                    // movsd [rsp], xmm0
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x11); code.push_back(0x04); code.push_back(0x24);
                    
                    // 从内存加载次栈顶到xmm1
                    // movsd xmm1, [rsp+secondOffset+8] (因为我们已经分配了8字节用于保存xmm0)
                    if (secondOffset == 0) {
                        // [rsp+8]
                        code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x10); code.push_back(0x4C); code.push_back(0x24); code.push_back(0x08);
                    } else {
                        // [rsp+secondOffset+8]
                        code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x10); code.push_back(0x4C); code.push_back(0x24);
                        code.push_back(static_cast<uint8_t>(secondOffset + 8));
                    }
                    
                    // 执行除法：xmm1 = xmm1 / xmm0
                    // divsd xmm1, xmm0
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x5E); code.push_back(0xC8);
                    
                    // 将结果移动到xmm0
                    // movsd xmm0, xmm1
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x10); code.push_back(0xC1);
                    
                    // 恢复栈指针（释放临时存储）
                    // add rsp, 8
                    code.push_back(0x48); code.push_back(0x83); code.push_back(0xC4); code.push_back(0x08);
                    
                    // 减少stackOffset，因为我们弹出了一个值
                    stackOffset -= 8;
                    
                    stackDepth--;  // 弹出两个值，压入一个结果
                } else {
                    std::cerr << "Warning: Stack underflow in DIV instruction" << std::endl;
                }
                break;
            }
            
            case Opcode::NEG: {
                // 取负指令：对栈顶值取负
                if (stackDepth >= 1) {
                    // 加载常量 -1.0
                    // 首先保存当前xmm0
                    if (stackDepth > 1) {
                        // sub rsp, 8
                        code.push_back(0x48); code.push_back(0x83); code.push_back(0xEC); code.push_back(0x08);
                        // movsd [rsp], xmm0
                        code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x11); code.push_back(0x04); code.push_back(0x24);
                    }
                    
                    // 加载-1.0到xmm1
                    // mov rax, 0xBFF0000000000000 (-1.0的IEEE 754表示)
                    code.push_back(0x48); code.push_back(0xB8);
                    code.push_back(0x00); code.push_back(0x00); code.push_back(0x00); code.push_back(0x00);
                    code.push_back(0x00); code.push_back(0x00); code.push_back(0xF0); code.push_back(0xBF);
                    // movq xmm1, rax
                    code.push_back(0x66); code.push_back(0x48); code.push_back(0x0F); code.push_back(0x6E); code.push_back(0xC8);
                    
                    // 恢复xmm0（如果需要）
                    if (stackDepth > 1) {
                        // movsd xmm0, [rsp]
                        code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x10); code.push_back(0x04); code.push_back(0x24);
                        // add rsp, 8
                        code.push_back(0x48); code.push_back(0x83); code.push_back(0xC4); code.push_back(0x08);
                    }
                    
                    // 执行乘法：xmm0 = xmm0 * -1.0
                    // mulsd xmm0, xmm1
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x59); code.push_back(0xC1);
                    
                    // 栈深度不变
                } else {
                    std::cerr << "Warning: Stack underflow in NEG instruction" << std::endl;
                }
                break;
            }
            
            // 比较运算指令
            case Opcode::EQ: {
                // 等于比较：从栈顶弹出两个值，比较是否相等，结果压栈（1.0表示true，0.0表示false）
                if (stackDepth >= 2) {
                    // 将xmm0（栈顶）保存到临时位置
                    // sub rsp, 8
                    code.push_back(0x48); code.push_back(0x83); code.push_back(0xEC); code.push_back(0x08);
                    // movsd [rsp], xmm0
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x11); code.push_back(0x04); code.push_back(0x24);
                    
                    // 从内存加载次栈顶到xmm1
                    // movsd xmm1, [rsp+8]
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x10); code.push_back(0x4C); code.push_back(0x24); code.push_back(0x08);
                    
                    // 比较xmm1和xmm0
                    // comisd xmm1, xmm0
                    code.push_back(0x66); code.push_back(0x0F); code.push_back(0x2F); code.push_back(0xC8);
                    
                    // 设置结果：如果相等，xmm0 = 1.0，否则xmm0 = 0.0
                    // sete al (如果ZF=1则设置al=1)
                    code.push_back(0x0F); code.push_back(0x94); code.push_back(0xC0);
                    
                    // 将al转换为double
                    // movzx eax, al
                    code.push_back(0x0F); code.push_back(0xB6); code.push_back(0xC0);
                    // cvtsi2sd xmm0, eax
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x2A); code.push_back(0xC0);
                    
                    // 恢复栈指针（释放临时存储）
                    // add rsp, 8
                    code.push_back(0x48); code.push_back(0x83); code.push_back(0xC4); code.push_back(0x08);
                    
                    stackDepth--;  // 弹出两个值，压入一个结果
                } else {
                    std::cerr << "Warning: Stack underflow in EQ instruction" << std::endl;
                }
                break;
            }
            
            case Opcode::NE: {
                // 不等于比较
                if (stackDepth >= 2) {
                    // 将xmm0（栈顶）保存到临时位置
                    // sub rsp, 8
                    code.push_back(0x48); code.push_back(0x83); code.push_back(0xEC); code.push_back(0x08);
                    // movsd [rsp], xmm0
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x11); code.push_back(0x04); code.push_back(0x24);
                    
                    // 从内存加载次栈顶到xmm1
                    // movsd xmm1, [rsp+8]
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x10); code.push_back(0x4C); code.push_back(0x24); code.push_back(0x08);
                    
                    // 比较xmm1和xmm0
                    // comisd xmm1, xmm0
                    code.push_back(0x66); code.push_back(0x0F); code.push_back(0x2F); code.push_back(0xC8);
                    
                    // setne al (如果ZF=0则设置al=1)
                    code.push_back(0x0F); code.push_back(0x95); code.push_back(0xC0);
                    
                    // 将al转换为double
                    // movzx eax, al
                    code.push_back(0x0F); code.push_back(0xB6); code.push_back(0xC0);
                    // cvtsi2sd xmm0, eax
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x2A); code.push_back(0xC0);
                    
                    // 恢复栈指针（释放临时存储）
                    // add rsp, 8
                    code.push_back(0x48); code.push_back(0x83); code.push_back(0xC4); code.push_back(0x08);
                    
                    stackDepth--;
                } else {
                    std::cerr << "Warning: Stack underflow in NE instruction" << std::endl;
                }
                break;
            }
            
            case Opcode::LT: {
                // 小于比较
                if (stackDepth >= 2) {
                    // 将xmm0（栈顶）保存到临时位置
                    // sub rsp, 8
                    code.push_back(0x48); code.push_back(0x83); code.push_back(0xEC); code.push_back(0x08);
                    // movsd [rsp], xmm0
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x11); code.push_back(0x04); code.push_back(0x24);
                    
                    // 从内存加载次栈顶到xmm1
                    // movsd xmm1, [rsp+8]
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x10); code.push_back(0x4C); code.push_back(0x24); code.push_back(0x08);
                    
                    // 比较xmm1和xmm0 (xmm1 < xmm0?)
                    // comisd xmm1, xmm0
                    code.push_back(0x66); code.push_back(0x0F); code.push_back(0x2F); code.push_back(0xC8);
                    
                    // setb al (如果CF=1则设置al=1，表示小于)
                    code.push_back(0x0F); code.push_back(0x92); code.push_back(0xC0);
                    
                    // 将al转换为double
                    // movzx eax, al
                    code.push_back(0x0F); code.push_back(0xB6); code.push_back(0xC0);
                    // cvtsi2sd xmm0, eax
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x2A); code.push_back(0xC0);
                    
                    // 恢复栈指针（释放临时存储）
                    // add rsp, 8
                    code.push_back(0x48); code.push_back(0x83); code.push_back(0xC4); code.push_back(0x08);
                    
                    stackDepth--;
                } else {
                    std::cerr << "Warning: Stack underflow in LT instruction" << std::endl;
                }
                break;
            }
            
            case Opcode::LE: {
                // 小于等于比较
                if (stackDepth >= 2) {
                    // 将xmm0（栈顶）保存到临时位置
                    // sub rsp, 8
                    code.push_back(0x48); code.push_back(0x83); code.push_back(0xEC); code.push_back(0x08);
                    // movsd [rsp], xmm0
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x11); code.push_back(0x04); code.push_back(0x24);
                    
                    // 从内存加载次栈顶到xmm1
                    // movsd xmm1, [rsp+8]
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x10); code.push_back(0x4C); code.push_back(0x24); code.push_back(0x08);
                    
                    // 比较xmm1和xmm0 (xmm1 <= xmm0?)
                    // comisd xmm1, xmm0
                    code.push_back(0x66); code.push_back(0x0F); code.push_back(0x2F); code.push_back(0xC8);
                    
                    // setbe al (如果CF=1或ZF=1则设置al=1，表示小于等于)
                    code.push_back(0x0F); code.push_back(0x96); code.push_back(0xC0);
                    
                    // 将al转换为double
                    // movzx eax, al
                    code.push_back(0x0F); code.push_back(0xB6); code.push_back(0xC0);
                    // cvtsi2sd xmm0, eax
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x2A); code.push_back(0xC0);
                    
                    // 恢复栈指针（释放临时存储）
                    // add rsp, 8
                    code.push_back(0x48); code.push_back(0x83); code.push_back(0xC4); code.push_back(0x08);
                    
                    stackDepth--;
                } else {
                    std::cerr << "Warning: Stack underflow in LE instruction" << std::endl;
                }
                break;
            }
            
            case Opcode::GT: {
                // 大于比较
                if (stackDepth >= 2) {
                    // 将xmm0（栈顶）保存到临时位置
                    // sub rsp, 8
                    code.push_back(0x48); code.push_back(0x83); code.push_back(0xEC); code.push_back(0x08);
                    // movsd [rsp], xmm0
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x11); code.push_back(0x04); code.push_back(0x24);
                    
                    // 从内存加载次栈顶到xmm1
                    // movsd xmm1, [rsp+8]
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x10); code.push_back(0x4C); code.push_back(0x24); code.push_back(0x08);
                    
                    // 比较xmm1和xmm0 (xmm1 > xmm0?)
                    // comisd xmm1, xmm0
                    code.push_back(0x66); code.push_back(0x0F); code.push_back(0x2F); code.push_back(0xC8);
                    
                    // seta al (如果CF=0且ZF=0则设置al=1，表示大于)
                    code.push_back(0x0F); code.push_back(0x97); code.push_back(0xC0);
                    
                    // 将al转换为double
                    // movzx eax, al
                    code.push_back(0x0F); code.push_back(0xB6); code.push_back(0xC0);
                    // cvtsi2sd xmm0, eax
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x2A); code.push_back(0xC0);
                    
                    // 恢复栈指针（释放临时存储）
                    // add rsp, 8
                    code.push_back(0x48); code.push_back(0x83); code.push_back(0xC4); code.push_back(0x08);
                    
                    stackDepth--;
                } else {
                    std::cerr << "Warning: Stack underflow in GT instruction" << std::endl;
                }
                break;
            }
            
            case Opcode::GE: {
                // 大于等于比较
                if (stackDepth >= 2) {
                    // 将xmm0（栈顶）保存到临时位置
                    // sub rsp, 8
                    code.push_back(0x48); code.push_back(0x83); code.push_back(0xEC); code.push_back(0x08);
                    // movsd [rsp], xmm0
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x11); code.push_back(0x04); code.push_back(0x24);
                    
                    // 从内存加载次栈顶到xmm1
                    // movsd xmm1, [rsp+8]
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x10); code.push_back(0x4C); code.push_back(0x24); code.push_back(0x08);
                    
                    // 比较xmm1和xmm0 (xmm1 >= xmm0?)
                    // comisd xmm1, xmm0
                    code.push_back(0x66); code.push_back(0x0F); code.push_back(0x2F); code.push_back(0xC8);
                    
                    // setae al (如果CF=0则设置al=1，表示大于等于)
                    code.push_back(0x0F); code.push_back(0x93); code.push_back(0xC0);
                    
                    // 将al转换为double
                    // movzx eax, al
                    code.push_back(0x0F); code.push_back(0xB6); code.push_back(0xC0);
                    // cvtsi2sd xmm0, eax
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x2A); code.push_back(0xC0);
                    
                    // 恢复栈指针（释放临时存储）
                    // add rsp, 8
                    code.push_back(0x48); code.push_back(0x83); code.push_back(0xC4); code.push_back(0x08);
                    
                    stackDepth--;
                } else {
                    std::cerr << "Warning: Stack underflow in GE instruction" << std::endl;
                }
                break;
            }
            
            case Opcode::AND: {
                // 逻辑与运算：从栈顶弹出两个值，执行逻辑与，结果压栈
                if (stackDepth >= 2) {
                    // 将xmm0（栈顶）保存到临时位置
                    // sub rsp, 8
                    code.push_back(0x48); code.push_back(0x83); code.push_back(0xEC); code.push_back(0x08);
                    // movsd [rsp], xmm0
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x11); code.push_back(0x04); code.push_back(0x24);
                    
                    // 从内存加载次栈顶到xmm1
                    // movsd xmm1, [rsp+8]
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x10); code.push_back(0x4C); code.push_back(0x24); code.push_back(0x08);
                    
                    // 将double值转换为布尔值（非零为真，零为假）
                    // 比较xmm0与0.0
                    // pxor xmm2, xmm2  (清零xmm2)
                    code.push_back(0x66); code.push_back(0x0F); code.push_back(0xEF); code.push_back(0xD2);
                    // comisd xmm0, xmm2
                    code.push_back(0x66); code.push_back(0x0F); code.push_back(0x2F); code.push_back(0xC2);
                    // setne al (如果xmm0 != 0.0，设置al=1)
                    code.push_back(0x0F); code.push_back(0x95); code.push_back(0xC0);
                    // movzx eax, al
                    code.push_back(0x0F); code.push_back(0xB6); code.push_back(0xC0);
                    // cvtsi2sd xmm0, eax (将布尔值转换回double)
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x2A); code.push_back(0xC0);
                    
                    // 比较xmm1与0.0
                    // comisd xmm1, xmm2
                    code.push_back(0x66); code.push_back(0x0F); code.push_back(0x2F); code.push_back(0xCA);
                    // setne bl (如果xmm1 != 0.0，设置bl=1)
                    code.push_back(0x0F); code.push_back(0x95); code.push_back(0xC3);
                    // movzx ebx, bl
                    code.push_back(0x0F); code.push_back(0xB6); code.push_back(0xDB);
                    // cvtsi2sd xmm1, ebx (将布尔值转换回double)
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x2A); code.push_back(0xCB);
                    
                    // 执行逻辑与：如果两个操作数都为真，则结果为真
                    // 将xmm0和xmm1转换为整数进行比较
                    // cvttsd2si eax, xmm0 (将double转换为整数)
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x2C); code.push_back(0xC0);
                    // cvttsd2si ebx, xmm1
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x2C); code.push_back(0xD9);
                    // and eax, ebx
                    code.push_back(0x21); code.push_back(0xD8);
                    // cvtsi2sd xmm0, eax (将结果转换回double)
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x2A); code.push_back(0xC0);
                    
                    // 恢复栈指针（释放临时存储）
                    // add rsp, 8
                    code.push_back(0x48); code.push_back(0x83); code.push_back(0xC4); code.push_back(0x08);
                    
                    stackDepth--;  // 弹出两个值，压入一个结果
                } else {
                    std::cerr << "Warning: Stack underflow in AND instruction" << std::endl;
                }
                break;
            }
            
            case Opcode::OR: {
                // 逻辑或运算：从栈顶弹出两个值，执行逻辑或，结果压栈
                if (stackDepth >= 2) {
                    // 将xmm0（栈顶）保存到临时位置
                    // sub rsp, 8
                    code.push_back(0x48); code.push_back(0x83); code.push_back(0xEC); code.push_back(0x08);
                    // movsd [rsp], xmm0
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x11); code.push_back(0x04); code.push_back(0x24);
                    
                    // 从内存加载次栈顶到xmm1
                    // movsd xmm1, [rsp+8]
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x10); code.push_back(0x4C); code.push_back(0x24); code.push_back(0x08);
                    
                    // 将double值转换为布尔值（非零为真，零为假）
                    // 比较xmm0与0.0
                    // pxor xmm2, xmm2  (清零xmm2)
                    code.push_back(0x66); code.push_back(0x0F); code.push_back(0xEF); code.push_back(0xD2);
                    // comisd xmm0, xmm2
                    code.push_back(0x66); code.push_back(0x0F); code.push_back(0x2F); code.push_back(0xC2);
                    // setne al (如果xmm0 != 0.0，设置al=1)
                    code.push_back(0x0F); code.push_back(0x95); code.push_back(0xC0);
                    // movzx eax, al
                    code.push_back(0x0F); code.push_back(0xB6); code.push_back(0xC0);
                    // cvtsi2sd xmm0, eax (将布尔值转换回double)
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x2A); code.push_back(0xC0);
                    
                    // 比较xmm1与0.0
                    // comisd xmm1, xmm2
                    code.push_back(0x66); code.push_back(0x0F); code.push_back(0x2F); code.push_back(0xCA);
                    // setne bl (如果xmm1 != 0.0，设置bl=1)
                    code.push_back(0x0F); code.push_back(0x95); code.push_back(0xC3);
                    // movzx ebx, bl
                    code.push_back(0x0F); code.push_back(0xB6); code.push_back(0xDB);
                    // cvtsi2sd xmm1, ebx (将布尔值转换回double)
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x2A); code.push_back(0xCB);
                    
                    // 执行逻辑或：如果至少一个操作数为真，则结果为真
                    // 将xmm0和xmm1转换为整数进行比较
                    // cvttsd2si eax, xmm0 (将double转换为整数)
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x2C); code.push_back(0xC0);
                    // cvttsd2si ebx, xmm1
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x2C); code.push_back(0xD9);
                    // or eax, ebx
                    code.push_back(0x09); code.push_back(0xD8);
                    // cvtsi2sd xmm0, eax (将结果转换回double)
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x2A); code.push_back(0xC0);
                    
                    // 恢复栈指针（释放临时存储）
                    // add rsp, 8
                    code.push_back(0x48); code.push_back(0x83); code.push_back(0xC4); code.push_back(0x08);
                    
                    stackDepth--;  // 弹出两个值，压入一个结果
                } else {
                    std::cerr << "Warning: Stack underflow in OR instruction" << std::endl;
                }
                break;
            }
            
            case Opcode::NOT: {
                // 逻辑非运算：对栈顶值取逻辑非
                if (stackDepth >= 1) {
                    // 将double值转换为布尔值（非零为真，零为假）
                    // 比较xmm0与0.0
                    // pxor xmm1, xmm1  (清零xmm1)
                    code.push_back(0x66); code.push_back(0x0F); code.push_back(0xEF); code.push_back(0xC9);
                    // comisd xmm0, xmm1
                    code.push_back(0x66); code.push_back(0x0F); code.push_back(0x2F); code.push_back(0xC1);
                    // sete al (如果xmm0 == 0.0，设置al=1)
                    code.push_back(0x0F); code.push_back(0x94); code.push_back(0xC0);
                    // movzx eax, al
                    code.push_back(0x0F); code.push_back(0xB6); code.push_back(0xC0);
                    // cvtsi2sd xmm0, eax (将布尔值转换回double)
                    code.push_back(0xF2); code.push_back(0x0F); code.push_back(0x2A); code.push_back(0xC0);
                    
                    // 栈深度不变
                } else {
                    std::cerr << "Warning: Stack underflow in NOT instruction" << std::endl;
                }
                break;
            }
            
            case Opcode::RET: {
                // 函数返回指令
                // 现在函数返回double值（在xmm0寄存器中），而不是通过隐藏参数
                // 如果有返回值（栈顶有值），xmm0已经包含返回值
                if (stackDepth >= 1) {
                    // xmm0已经包含返回值，不需要额外操作
                    // 弹出返回值
                    stackDepth--;
                } else {
                    // 没有返回值，返回0.0
                    // 加载0.0到xmm0
                    // pxor xmm0, xmm0
                    code.push_back(0x66); code.push_back(0x0F); code.push_back(0xEF); code.push_back(0xC0);
                }
                
                // 设置已返回标志
                hasReturned = true;
                
                // 生成跳转到函数结尾的代码
                // jmp .function_end
                code.push_back(0xE9);
                // 记录跳转占位符的位置（跳转指令后的4字节偏移量）
                retJumpPositions.push_back(code.size());
                // 跳转偏移量占位符（4字节），稍后填充
                code.push_back(0x00); code.push_back(0x00); code.push_back(0x00); code.push_back(0x00);
                
                break;
            }
            
            default: {
                // 不支持的操作码
                std::cerr << "Warning: Unsupported opcode in JIT compilation: " << static_cast<int>(instr.opcode) << std::endl;
                break;
            }
        }
    }
    
    // 如果没有遇到RET指令，生成默认返回
    if (!hasReturned) {
        // 返回0.0（double值）
        // 加载0.0到xmm0
        // pxor xmm0, xmm0
        code.push_back(0x66); code.push_back(0x0F); code.push_back(0xEF); code.push_back(0xC0);
    }
    
    // 函数结尾标签位置（在生成函数结尾代码之前）
    size_t functionEndLabelPos = code.size();
    
    // 填充RET指令中的跳转偏移量
    for (size_t jumpPos : retJumpPositions) {
        // 计算跳转偏移量：目标地址 - 跳转指令结束地址
        // 跳转指令是5字节：0xE9（1字节） + 偏移量（4字节）
        // 跳转偏移量是从跳转指令结束地址（jumpPos + 4）到目标地址（functionEndLabelPos）的偏移量
        int32_t jumpOffset = static_cast<int32_t>(functionEndLabelPos - (jumpPos + 4));
        
        // 将偏移量写入代码
        code[jumpPos] = static_cast<uint8_t>(jumpOffset & 0xFF);
        code[jumpPos + 1] = static_cast<uint8_t>((jumpOffset >> 8) & 0xFF);
        code[jumpPos + 2] = static_cast<uint8_t>((jumpOffset >> 16) & 0xFF);
        code[jumpPos + 3] = static_cast<uint8_t>((jumpOffset >> 24) & 0xFF);
    }
    
    // 函数结尾
    // 恢复栈指针（首先恢复局部变量空间）
    if (stackSize > 0) {
        if (stackSize <= 128) {
            code.push_back(0x48); code.push_back(0x83); code.push_back(0xC4);
            code.push_back(static_cast<uint8_t>(stackSize));
        } else {
            code.push_back(0x48); code.push_back(0x81); code.push_back(0xC4);
            uint32_t stackSize32 = static_cast<uint32_t>(stackSize);
            code.push_back(static_cast<uint8_t>(stackSize32 & 0xFF));
            code.push_back(static_cast<uint8_t>((stackSize32 >> 8) & 0xFF));
            code.push_back(static_cast<uint8_t>((stackSize32 >> 16) & 0xFF));
            code.push_back(static_cast<uint8_t>((stackSize32 >> 24) & 0xFF));
        }
    }
    
    // 恢复影子空间
    // add rsp, 32
    code.push_back(0x48); code.push_back(0x83); code.push_back(0xC4); code.push_back(0x20);
    
    // mov rsp, rbp
    code.push_back(0x48); code.push_back(0x89); code.push_back(0xEC);
    // pop rbp
    code.push_back(0x5D);
    // ret
    code.push_back(0xC3);
    
    return code;
}

std::vector<uint8_t> JITCompiler::generateARM64Code(const BytecodeFunction& func, const BytecodeModule& module) {
    // ARM64代码生成占位符
    std::vector<uint8_t> code;
    
    // 实际实现需要生成ARM64机器码
    // 这里返回空向量表示不支持
    std::cerr << "ARM64 JIT compilation not yet implemented" << std::endl;
    
    return code;
}

uint8_t* JITCompiler::allocateExecutableMemory(size_t size) {
#ifdef _WIN32
    // Windows实现
    return static_cast<uint8_t*>(VirtualAlloc(
        nullptr,
        size,
        MEM_COMMIT | MEM_RESERVE,
        PAGE_EXECUTE_READWRITE
    ));
#else
    // Linux/macOS实现
    void* mem = mmap(
        nullptr,
        size,
        PROT_READ | PROT_WRITE | PROT_EXEC,
        MAP_PRIVATE | MAP_ANONYMOUS,
        -1,
        0
    );
    
    if (mem == MAP_FAILED) {
        return nullptr;
    }
    
    return static_cast<uint8_t*>(mem);
#endif
}

void JITCompiler::freeExecutableMemory(uint8_t* ptr, size_t size) {
    if (!ptr) return;
    
#ifdef _WIN32
    VirtualFree(ptr, 0, MEM_RELEASE);
#else
    munmap(ptr, size);
#endif
}

// JITBytecodeVM 实现

JITBytecodeVM::JITBytecodeVM(bool enableJIT)
    : vm(std::make_unique<BytecodeVM>()), 
      jitCompiler(std::make_unique<JITCompiler>()),
      jitEnabled(enableJIT) {
}

void JITBytecodeVM::loadModule(const BytecodeModule& mod) {
    vm->loadModule(mod);
}

VMValue JITBytecodeVM::execute(const std::string& entryFunction) {
    if (!jitEnabled) {
        // 禁用JIT，使用普通虚拟机
        return vm->execute(entryFunction);
    }
    
    // 启用JIT，但首先使用解释器执行
    // 在实际实现中，我们会监控热点函数并在适当时编译它们
    VMValue result = vm->execute(entryFunction);
    
    // 检查是否有热点函数需要编译
    checkAndCompileHotFunctions();
    
    return result;
}

VMValue JITBytecodeVM::executeJITFunction(size_t funcIndex, const std::vector<VMValue>& args) {
    // 获取JIT编译的代码
    JITCodeBlock* codeBlock = jitCompiler->getCompiledFunction(funcIndex);
    if (!codeBlock) {
        // 如果没有JIT编译的代码，回退到解释器
        // 这里需要调用底层虚拟机的callFunction方法
        // 由于callFunction是私有的，我们需要重新设计或使用其他方法
        // 简化：返回null
        return VMValue(nullptr);
    }
    
    // 执行JIT编译的函数
    auto jitFunc = codeBlock->getFunction();
    // 注意：这里需要传递适当的上下文
    return jitFunc(nullptr, args);
}

void JITBytecodeVM::checkAndCompileHotFunctions() {
    // 在实际实现中，这里会检查热点计数器并编译热点函数
    // 简化实现：不执行任何操作
}

} // namespace CC_Bytecode
