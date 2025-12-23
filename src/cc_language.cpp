#include "cc_language.h"
#include "lexer.h"
#include "parser.h"
#include "interpreter.h"
#include "debug.h"
#include <iostream>

// 运行CC语言程序
void CC_Language::run(const std::string& sourceCode) {
    try {
        Lexer lexer(sourceCode);
        Parser parser(lexer);
        auto ast = parser.parseProgram();
        
        // 使用调试宏控制输出
        DEBUG_PARSE_SUCCESS();
        DEBUG_AST_PRINT(ast);
        DEBUG_EXECUTION_RESULT();
        
        Interpreter interpreter;
        interpreter.executeProgram(ast);
        std::cout << std::endl; // 添加换行
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
    catch (...) {
        std::cerr << "Unknown error occurred!" << std::endl;
    }
}
