// 版权声明
// 版权所有 (c) 2025 陈超
// 保留所有权利
//
// 本软件及其相关文档文件（以下简称"软件"）的版权归陈超所有。
// 陈超保留所有权利，除非明确授权，否则不得复制、修改、分发或使用本软件。

#ifndef JIT_COMPILER_H
#define JIT_COMPILER_H

#include <cstdint>
#include <vector>
#include <memory>
#include <functional>
#include <map>
#include "bytecode.h"
#include "bytecode_vm.h"

namespace CC_Bytecode {

// JIT编译的代码块
class JITCodeBlock {
private:
    uint8_t* code;          // 生成的机器码
    size_t size;            // 代码大小
    bool executable;        // 是否可执行
    
public:
    JITCodeBlock(uint8_t* codePtr, size_t codeSize);
    ~JITCodeBlock();
    
    // 禁止复制
    JITCodeBlock(const JITCodeBlock&) = delete;
    JITCodeBlock& operator=(const JITCodeBlock&) = delete;
    
    // 允许移动
    JITCodeBlock(JITCodeBlock&& other) noexcept;
    JITCodeBlock& operator=(JITCodeBlock&& other) noexcept;
    
    // 获取代码指针
    uint8_t* getCode() const { return code; }
    size_t getSize() const { return size; }
    
    // 执行代码
    // 注意：返回double而不是VMValue，以避免Windows x64调用约定问题
    using JITFunction = double(*)(void* context, const std::vector<VMValue>& args);
    JITFunction getFunction() const;
};

// JIT编译器配置
struct JITConfig {
    bool enableOptimizations;       // 是否启用优化
    size_t hotThreshold;            // 热点阈值（执行次数）
    size_t maxCodeCacheSize;        // 最大代码缓存大小（字节）
    
    JITConfig() : enableOptimizations(true), hotThreshold(1000), maxCodeCacheSize(10 * 1024 * 1024) {} // 10MB
};

// JIT编译器：将字节码编译为机器码
class JITCompiler {
private:
    JITConfig config;
    
    // 代码缓存：函数索引 -> JIT代码块
    std::map<size_t, std::unique_ptr<JITCodeBlock>> codeCache;
    
    // 热点计数器：函数索引 -> 执行次数
    std::map<size_t, size_t> hotCounters;
    
    // 总生成的代码大小
    size_t totalCodeSize;
    
public:
    JITCompiler(const JITConfig& cfg = JITConfig());
    
    // 编译字节码函数为机器码
    std::unique_ptr<JITCodeBlock> compileFunction(const BytecodeFunction& func, const BytecodeModule& module);
    
    // 获取函数的JIT代码（如果已编译）
    JITCodeBlock* getCompiledFunction(size_t funcIndex);
    
    // 记录函数执行，返回是否应该编译为JIT
    bool recordExecution(size_t funcIndex);
    
    // 清除代码缓存
    void clearCache();
    
    // 获取统计信息
    size_t getCacheSize() const { return codeCache.size(); }
    size_t getTotalCodeSize() const { return totalCodeSize; }
    
    // 分配和释放可执行内存（静态方法）
    static uint8_t* allocateExecutableMemory(size_t size);
    static void freeExecutableMemory(uint8_t* ptr, size_t size);
    
private:
    // 生成x86_64机器码（简化版本）
    std::vector<uint8_t> generateX64Code(const BytecodeFunction& func, const BytecodeModule& module);
    
    // 生成ARM64机器码（占位符）
    std::vector<uint8_t> generateARM64Code(const BytecodeFunction& func, const BytecodeModule& module);
};

// 支持JIT的字节码虚拟机（包装器）
class JITBytecodeVM {
private:
    std::unique_ptr<BytecodeVM> vm;
    std::unique_ptr<JITCompiler> jitCompiler;
    bool jitEnabled;
    
public:
    JITBytecodeVM(bool enableJIT = true);
    
    // 加载字节码模块
    void loadModule(const BytecodeModule& mod);
    
    // 执行入口函数
    VMValue execute(const std::string& entryFunction = "main");
    
    // 设置JIT启用状态
    void setJITEnabled(bool enabled) { jitEnabled = enabled; }
    
    // 获取JIT编译器
    JITCompiler* getJITCompiler() const { return jitCompiler.get(); }
    
    // 获取底层虚拟机（用于访问全局变量等）
    BytecodeVM* getVM() const { return vm.get(); }
    
private:
    // 执行JIT编译的函数
    VMValue executeJITFunction(size_t funcIndex, const std::vector<VMValue>& args);
    
    // 检查并编译热点函数
    void checkAndCompileHotFunctions();
};

} // namespace CC_Bytecode

#endif // JIT_COMPILER_H
