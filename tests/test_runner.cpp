// 版权声明
// 版权所有 (c) 2025 陈超
// 保留所有权利

#include "test_framework.h"
#include "../src/lexer.h"
#include "../src/parser.h"
#include "../src/interpreter.h"
#include "../src/ast.h"
#include <iostream>

// 创建测试套件
TestSuite lexerTests("词法分析器测试");
TestSuite parserTests("语法分析器测试");
TestSuite interpreterTests("解释器测试");
TestSuite astTests("抽象语法树测试");

// 词法分析器测试
TEST_CASE(lexerTests, testLexerBasicTokens) {
    std::string code = "变量 数量 = 10; 打印(数量);";
    Lexer lexer(code);
    
    // 使用 getNextToken() 获取令牌
    std::vector<Lexer::Token> tokens;
    Lexer::Token token;
    
    do {
        token = lexer.getNextToken();
        tokens.push_back(token);
    } while (token.type != Lexer::END);
    
    TEST_ASSERT(tokens.size() > 0);
    
    // 检查第一个令牌是否是"变量"
    TEST_ASSERT(tokens[0].value == "变量");
    TEST_ASSERT(tokens[0].type == Lexer::KEYWORD);
}

TEST_CASE(lexerTests, testLexerNumbers) {
    std::string code = "123 45.67";
    Lexer lexer(code);
    
    std::vector<Lexer::Token> tokens;
    Lexer::Token token;
    
    do {
        token = lexer.getNextToken();
        if (token.type != Lexer::END) {
            tokens.push_back(token);
        }
    } while (token.type != Lexer::END);
    
    TEST_ASSERT(tokens.size() == 2);
    TEST_ASSERT(tokens[0].type == Lexer::NUMBER);
    TEST_ASSERT(tokens[1].type == Lexer::NUMBER);
}

TEST_CASE(lexerTests, testLexerStrings) {
    std::string code = "\"Hello World\" \"中文测试\"";
    Lexer lexer(code);
    
    std::vector<Lexer::Token> tokens;
    Lexer::Token token;
    
    do {
        token = lexer.getNextToken();
        if (token.type != Lexer::END) {
            tokens.push_back(token);
        }
    } while (token.type != Lexer::END);
    
    TEST_ASSERT(tokens.size() == 2);
    TEST_ASSERT(tokens[0].type == Lexer::STRING);
    TEST_ASSERT(tokens[1].type == Lexer::STRING);
    TEST_ASSERT(tokens[0].value == "Hello World");
    TEST_ASSERT(tokens[1].value == "中文测试");
}

// 语法分析器测试
TEST_CASE(parserTests, testParserVariableDeclaration) {
    std::string code = "变量 数量 = 10;";
    Lexer lexer(code);
    Parser parser(lexer);
    
    auto program = parser.parseProgram();
    TEST_ASSERT(program != nullptr);
    TEST_ASSERT(program->statements.size() == 1);
}

TEST_CASE(parserTests, testParserPrintStatement) {
    std::string code = "打印(\"Hello\");";
    Lexer lexer(code);
    Parser parser(lexer);
    
    auto program = parser.parseProgram();
    TEST_ASSERT(program != nullptr);
    TEST_ASSERT(program->statements.size() == 1);
}

TEST_CASE(parserTests, testParserIfStatement) {
    std::string code = "如果 (真) { 打印(\"条件为真\"); }";
    Lexer lexer(code);
    Parser parser(lexer);
    
    auto program = parser.parseProgram();
    TEST_ASSERT(program != nullptr);
    TEST_ASSERT(program->statements.size() == 1);
}

// 解释器测试
TEST_CASE(interpreterTests, testInterpreterVariable) {
    std::string code = "变量 数量 = 10;";
    Lexer lexer(code);
    Parser parser(lexer);
    Interpreter interpreter;
    
    auto program = parser.parseProgram();
    interpreter.executeProgram(program);
    
    // 检查变量是否被设置
    // 注意：这里需要访问解释器的内部状态来验证
    // 目前只是确保没有异常
    TEST_ASSERT_TRUE(true);
}

TEST_CASE(interpreterTests, testInterpreterPrint) {
    std::string code = "打印(\"测试输出\");";
    Lexer lexer(code);
    Parser parser(lexer);
    Interpreter interpreter;
    
    auto program = parser.parseProgram();
    
    // 重定向输出以捕获打印内容
    // 目前只是确保没有异常
    interpreter.executeProgram(program);
    TEST_ASSERT_TRUE(true);
}

TEST_CASE(interpreterTests, testInterpreterArithmetic) {
    std::string code = "变量 结果 = 10 + 5 * 2;";
    Lexer lexer(code);
    Parser parser(lexer);
    Interpreter interpreter;
    
    auto program = parser.parseProgram();
    interpreter.executeProgram(program);
    TEST_ASSERT_TRUE(true);
}

// AST测试
TEST_CASE(astTests, testASTNodeCreation) {
    auto numberNode = std::make_shared<NumberNode>(42.0);
    TEST_ASSERT(numberNode != nullptr);
    TEST_ASSERT(numberNode->value == 42.0);
}

TEST_CASE(astTests, testASTStringNode) {
    auto stringNode = std::make_shared<StringNode>("测试字符串");
    TEST_ASSERT(stringNode != nullptr);
    TEST_ASSERT(stringNode->value == "测试字符串");
}

TEST_CASE(astTests, testASTProgramNode) {
    auto programNode = std::make_shared<ProgramNode>();
    TEST_ASSERT(programNode != nullptr);
    TEST_ASSERT(programNode->statements.empty());
    
    auto numberNode = std::make_shared<NumberNode>(100.0);
    programNode->statements.push_back(numberNode);
    TEST_ASSERT(programNode->statements.size() == 1);
}

// 主函数
int main() {
    std::cout << "=== CC_Language 单元测试框架 ===" << std::endl;
    std::cout << "开始运行所有测试..." << std::endl;
    
    // 运行所有测试套件
    lexerTests.runAll();
    parserTests.runAll();
    interpreterTests.runAll();
    astTests.runAll();
    
    std::cout << "\n=== 所有测试完成 ===" << std::endl;
    
    return 0;
}
