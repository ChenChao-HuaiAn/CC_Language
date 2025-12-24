#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"
#include "ast.h"
#include <memory>

// 语法分析器
class Parser {
private:
    Lexer& lexer;               // 词法分析器引用
    Lexer::Token currentToken;  // 当前令牌

    // 获取下一个令牌
    void getNextToken();

    // 匹配令牌类型
    bool match(Lexer::TokenType type);

    // 匹配关键字
    bool matchKeyword(const std::string& keyword);

    // 匹配分隔符
    bool matchSeparator(const std::string& separator);

    // 匹配运算符
    bool matchOperator(const std::string& op);

    // 期望关键字（如果不是则抛出异常）
    void expectKeyword(const std::string& keyword);

    // 期望分隔符
    void expectSeparator(const std::string& separator);

    // 期望运算符
    void expectOperator(const std::string& op);

public:
    // 构造函数
    Parser(Lexer& lex);

    // 解析整个程序
    std::shared_ptr<ProgramNode> parseProgram();

private:
    // 解析语句
    std::shared_ptr<ASTNode> parseStatement();

    // 解析打印语句
    std::shared_ptr<ASTNode> parsePrintStatement();

    // 解析变量声明
    std::shared_ptr<ASTNode> parseVariableDeclaration();

    // 解析赋值语句
    std::shared_ptr<ASTNode> parseAssignmentStatement();

    // 解析条件语句
    std::shared_ptr<ASTNode> parseIfStatement();

    // 解析while循环语句
    std::shared_ptr<ASTNode> parseWhileLoopStatement();

    // 解析for循环语句
    std::shared_ptr<ASTNode> parseForLoopStatement();

    // 解析函数声明
    std::shared_ptr<ASTNode> parseFunctionDeclaration();

    // 解析返回语句
    std::shared_ptr<ASTNode> parseReturnStatement();

    // 解析语句块
    std::shared_ptr<ProgramNode> parseStatementBlock();

    // 解析表达式
    std::shared_ptr<ASTNode> parseExpression();

    // 解析逻辑表达式（与、或、非）
    std::shared_ptr<ASTNode> parseLogicalExpression();

    // 解析逻辑或表达式（或）
    std::shared_ptr<ASTNode> parseLogicalOrExpression();

    // 解析逻辑与表达式（与）
    std::shared_ptr<ASTNode> parseLogicalAndExpression();

    // 解析可能带有"非"前缀的比较表达式
    std::shared_ptr<ASTNode> parseComparisonExpressionWithNot();

    // 解析比较表达式
    std::shared_ptr<ASTNode> parseComparisonExpression();

    // 解析加减表达式
    std::shared_ptr<ASTNode> parseAdditiveExpression();

    // 解析乘除表达式
    std::shared_ptr<ASTNode> parseMultiplicativeExpression();

    // 解析基本表达式（数字、字符串、标识符、括号表达式、函数调用）
    std::shared_ptr<ASTNode> parsePrimaryExpression();

    // 解析数组字面量
    std::shared_ptr<ASTNode> parseArrayLiteral();

    // 解析函数调用
    std::shared_ptr<ASTNode> parseFunctionCall(const std::string& functionName);

    // 解析主程序声明
    std::shared_ptr<ASTNode> parseMainProgramDeclaration();

    // 解析结构体声明
    std::shared_ptr<ASTNode> parseStructDeclaration();

    // 解析成员访问表达式
    std::shared_ptr<ASTNode> parseMemberAccess();

    // 解析方法调用表达式
    std::shared_ptr<ASTNode> parseMethodCall(std::shared_ptr<ASTNode> object, const std::string& methodName);

    // 解析结构体类型变量声明
    std::shared_ptr<ASTNode> parseStructVariableDeclaration();

    // 解析成员赋值语句（如 obj.member = value）
    std::shared_ptr<ASTNode> parseMemberAssignment(std::shared_ptr<ASTNode> leftExpr);
};

#endif // PARSER_H
