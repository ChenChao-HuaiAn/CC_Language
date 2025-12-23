// 版权声明
// 版权所有 (c) 2025 陈超
// 保留所有权利
//
// 本软件及其相关文档文件（以下简称"软件"）的版权归陈超所有。
// 陈超保留所有权利，除非明确授权，否则不得复制、修改、分发或使用本软件。

#include "cc_language.h"
#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "bytecode_vm.h"
#include "debug.h"
#include <iostream>

// 运行CC语言程序
void CC_Language::run(const std::string& sourceCode, bool useBytecode) {
    try {
        Lexer lexer(sourceCode);
        Parser parser(lexer);
        auto ast = parser.parseProgram();
        
        // 使用调试宏控制输出
        DEBUG_PARSE_SUCCESS();
        DEBUG_AST_PRINT(ast);
        DEBUG_EXECUTION_RESULT();
        
        if (useBytecode) {
            std::cout << "=== 使用字节码模式 ===" << std::endl;
            CC_Bytecode::BytecodeInterpreter bytecodeInterpreter(true);
            bytecodeInterpreter.executeProgram(ast);
        } else {
            std::cout << "=== 使用原始解释器模式 ===" << std::endl;
            Interpreter interpreter;
            interpreter.executeProgram(ast);
        }
        std::cout << std::endl; // 添加换行
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
    catch (...) {
        std::cerr << "Unknown error occurred!" << std::endl;
    }
}
