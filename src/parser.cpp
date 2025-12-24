#include "parser.h"
#include "debug.h"
#include <stdexcept>
#include <iostream>

// 构造函数
Parser::Parser(Lexer& lex) : lexer(lex) {
    getNextToken();
}

// 获取下一个令牌
void Parser::getNextToken() {
    currentToken = lexer.getNextToken();
}

// 匹配令牌类型
bool Parser::match(Lexer::TokenType type) {
    return currentToken.type == type;
}

// 匹配关键字
bool Parser::matchKeyword(const std::string& keyword) {
    return currentToken.type == Lexer::KEYWORD && currentToken.value == keyword;
}

// 匹配分隔符
bool Parser::matchSeparator(const std::string& separator) {
    return currentToken.type == Lexer::SEPARATOR && currentToken.value == separator;
}

// 匹配运算符
bool Parser::matchOperator(const std::string& op) {
    return currentToken.type == Lexer::OPERATOR && currentToken.value == op;
}

// 期望关键字（如果不是则抛出异常）
void Parser::expectKeyword(const std::string& keyword) {
    if (!matchKeyword(keyword)) {
        throw std::runtime_error("Expected keyword: " + keyword);
    }
    getNextToken();
}

// 期望分隔符
void Parser::expectSeparator(const std::string& separator) {
    // 调试：打印当前令牌
    DEBUG_LOG("expectSeparator: expecting '" << separator 
              << "', currentToken.value = '" << currentToken.value 
              << "', currentToken.type = " << (int)currentToken.type);
    
    if (!matchSeparator(separator)) {
        throw std::runtime_error("Expected separator: " + separator);
    }
    getNextToken();
}

// 期望运算符
void Parser::expectOperator(const std::string& op) {
    if (!matchOperator(op)) {
        throw std::runtime_error("Expected operator: " + op);
    }
    getNextToken();
}

// 解析整个程序
std::shared_ptr<ProgramNode> Parser::parseProgram() {
    auto program = std::make_shared<ProgramNode>();
    
    // 解析所有语句直到结束
    while (!match(Lexer::TokenType::END)) {
        program->statements.push_back(parseStatement());
    }
    
    return program;
}

// 解析语句
std::shared_ptr<ASTNode> Parser::parseStatement() {
    // 调试：打印当前令牌
    DEBUG_LOG("parseStatement: currentToken = '" << currentToken.value 
              << "', type = " << (int)currentToken.type);
    
    // 打印语句
    if (matchKeyword("打印") || matchKeyword("输出")) {
        DEBUG_LOG("parseStatement: matched 打印/输出 keyword");
        return parsePrintStatement();
    }
    // 变量声明
    else if (matchKeyword("整数") || matchKeyword("小数") || matchKeyword("字符串") || matchKeyword("布尔") || matchKeyword("数组") || matchKeyword("变量")) {
        DEBUG_LOG("parseStatement: matched variable declaration keyword: " << currentToken.value);
        return parseVariableDeclaration();
    }
    // 条件语句
    else if (matchKeyword("如果")) {
        return parseIfStatement();
    }
    // while循环
    else if (matchKeyword("当")) {
        return parseWhileLoopStatement();
    }
    // for循环
    else if (matchKeyword("循环")) {
        return parseForLoopStatement();
    }
    // 函数声明
    else if (matchKeyword("函数")) {
        return parseFunctionDeclaration();
    }
    // 返回语句
    else if (matchKeyword("返回")) {
        return parseReturnStatement();
    }
    // 主程序声明（特殊函数）
    else if (matchKeyword("主程序")) {
        return parseMainProgramDeclaration();
    }
    // 结构体声明
    else if (matchKeyword("结构体")) {
        auto structDecl = parseStructDeclaration();
        // 结构体声明后可能有一个分号，需要消耗它
        if (matchSeparator(";")) {
            getNextToken();
        }
        return structDecl;
    }
    // 检查是否是标识符，需要区分赋值语句、函数调用表达式和结构体类型变量声明
    else if (match(Lexer::TokenType::IDENTIFIER) || match(Lexer::TokenType::KEYWORD)) {
        // 保存当前令牌以便检查下一个令牌
        std::string identifierName = currentToken.value;
        
        // 使用peekToken()查看下一个令牌，而不改变状态
        Lexer::Token nextToken = lexer.peekToken();
        bool isFunctionCall = (nextToken.type == Lexer::SEPARATOR && nextToken.value == "(");
        
        // 调试：打印检查结果
        DEBUG_LOG("parseStatement: identifierName = '" << identifierName 
                  << "', isFunctionCall = " << (isFunctionCall ? "true" : "false") 
                  << ", currentToken = '" << currentToken.value 
                  << "', type = " << (int)currentToken.type 
                  << ", nextToken = '" << nextToken.value 
                  << "', nextToken.type = " << (int)nextToken.type);
        
        if (isFunctionCall) {
            // 这是一个函数调用表达式语句
            // 直接调用parsePrimaryExpression，它会处理函数调用
            auto expr = parsePrimaryExpression();
            // 调试：在expectSeparator之前打印当前令牌
            DEBUG_LOG("parseStatement: before expectSeparator(';'), currentToken = '" 
                      << currentToken.value << "', type = " << (int)currentToken.type);
            expectSeparator(";");
            return expr;
        } else {
            // 检查是否是结构体类型变量声明（标识符后跟标识符）
            // 例如：点 p1; 或 矩形 rect;
            if (nextToken.type == Lexer::TokenType::IDENTIFIER) {
                // 这是一个结构体类型变量声明
                // 我们需要手动解析它，因为parseVariableDeclaration只处理关键字类型
                return parseStructVariableDeclaration();
            } else if (nextToken.type == Lexer::SEPARATOR && nextToken.value == ".") {
                // 这是一个成员访问表达式，可能是赋值语句的一部分
                // 例如：p1.x = 10;
                // 我们需要解析整个表达式，然后检查是否有赋值
                auto expr = parsePrimaryExpression();
                // 检查当前令牌是否是赋值运算符
                if (matchOperator("=")) {
                    // 这是一个赋值语句，但我们需要特殊处理
                    // 因为parseAssignmentStatement期望标识符后面直接是"="
                    // 这里我们手动解析赋值
                    return parseMemberAssignment(expr);
                } else {
                    // 只是一个成员访问表达式语句
                    expectSeparator(";");
                    return expr;
                }
            } else {
                // 这是一个赋值语句
                return parseAssignmentStatement();
            }
        }
    }
    // 表达式语句（以分号结束的表达式）
    else {
        auto expr = parseExpression();
        expectSeparator(";");
        return expr;
    }
}

// 解析打印语句
std::shared_ptr<ASTNode> Parser::parsePrintStatement() {
    // 检查当前令牌是"打印"还是"输出"
    if (!matchKeyword("打印") && !matchKeyword("输出")) {
        throw std::runtime_error("Expected keyword: 打印 or 输出");
    }
    
    // 保存关键字的位置
    int line = currentToken.line;
    int column = currentToken.column;
    
    getNextToken(); // 消耗关键字
    
    std::shared_ptr<ASTNode> expression;
    
    // 检查是否有左括号（支持带括号和不带括号的语法）
    if (matchSeparator("(")) {
        getNextToken(); // 消耗左括号
        expression = parseExpression();
        expectSeparator(")");
    } else {
        // 不带括号的语法，直接解析表达式
        expression = parseExpression();
    }
    
    // 调试：打印当前令牌
    DEBUG_LOG("parsePrintStatement: before expectSeparator(';'), currentToken = " 
              << currentToken.value << ", type = " << (int)currentToken.type);
    
    expectSeparator(";");
    return std::make_shared<PrintNode>(expression, line, column);
}

// 解析变量声明
std::shared_ptr<ASTNode> Parser::parseVariableDeclaration() {
    // 保存类型关键字的位置
    int line = currentToken.line;
    int column = currentToken.column;
    
    std::string type = currentToken.value;
    getNextToken();
    
    if (!match(Lexer::TokenType::IDENTIFIER)) {
        throw std::runtime_error("Expected identifier");
    }
    std::string name = currentToken.value;
    getNextToken();
    
    std::shared_ptr<ASTNode> value = nullptr;
    // 检查是否有初始值
    if (matchOperator("=")) {
        getNextToken();
        value = parseExpression();
    } else if (type == "变量") {
        // 使用"变量"关键字必须提供初始值以便进行类型推断
        throw std::runtime_error("Variable declaration with '变量' keyword must have an initial value for type inference");
    }
    
    expectSeparator(";");
    
    // 如果类型是"变量"，我们需要根据初始值推断类型
    if (type == "变量" && value != nullptr) {
        // 类型推断：类型设为"推断"，解释器会根据初始值推断实际类型
        type = "推断";
    }
    
    return std::make_shared<VariableDeclarationNode>(type, name, value, line, column);
}

// 解析赋值语句
std::shared_ptr<ASTNode> Parser::parseAssignmentStatement() {
    // 保存标识符的位置
    int line = currentToken.line;
    int column = currentToken.column;
    
    std::string name = currentToken.value;
    getNextToken();
    
    expectOperator("=");
    auto value = parseExpression();
    expectSeparator(";");
    
    return std::make_shared<AssignmentNode>(name, value, line, column);
}

// 解析条件语句
std::shared_ptr<ASTNode> Parser::parseIfStatement() {
    // 保存"如果"关键字的位置
    int line = currentToken.line;
    int column = currentToken.column;
    
    expectKeyword("如果");
    expectSeparator("(");
    auto condition = parseExpression();
    expectSeparator(")");
    
    expectSeparator("{");
    auto ifBranch = parseStatementBlock();
    expectSeparator("}");
    
    std::shared_ptr<ASTNode> elseBranch = nullptr;
    // 检查是否有else分支
    if (matchKeyword("否则")) {
        getNextToken();
        expectSeparator("{");
        elseBranch = parseStatementBlock();
        expectSeparator("}");
    }
    
    return std::make_shared<IfNode>(condition, ifBranch, elseBranch, line, column);
}

// 解析while循环语句
std::shared_ptr<ASTNode> Parser::parseWhileLoopStatement() {
    // 保存"当"关键字的位置
    int line = currentToken.line;
    int column = currentToken.column;
    
    expectKeyword("当");
    expectSeparator("(");
    auto condition = parseExpression();
    expectSeparator(")");
    
    expectSeparator("{");
    auto loopBody = parseStatementBlock();
    expectSeparator("}");
    
    return std::make_shared<WhileLoopNode>(condition, loopBody, line, column);
}

// 解析for循环语句
std::shared_ptr<ASTNode> Parser::parseForLoopStatement() {
    // 保存"循环"关键字的位置
    int line = currentToken.line;
    int column = currentToken.column;
    
    expectKeyword("循环");
    expectSeparator("(");
    
    // 解析初始化表达式 - 可能是变量声明或赋值
    std::shared_ptr<ASTNode> initialization = nullptr;
    if (!matchSeparator(";")) {
        // 检查是否是变量声明
        if (matchKeyword("整数") || matchKeyword("小数") || matchKeyword("字符串") || matchKeyword("布尔") || matchKeyword("数组")) {
            // 保存类型关键字的位置
            int varLine = currentToken.line;
            int varColumn = currentToken.column;
            
            std::string type = currentToken.value;
            getNextToken();
            
            if (!match(Lexer::TokenType::IDENTIFIER)) {
                throw std::runtime_error("Expected identifier in for loop initialization");
            }
            std::string name = currentToken.value;
            getNextToken();
            
            std::shared_ptr<ASTNode> value = nullptr;
            // 检查是否有初始值
            if (matchOperator("=")) {
                getNextToken();
                value = parseExpression();
            }
            
            initialization = std::make_shared<VariableDeclarationNode>(type, name, value, varLine, varColumn);
        } else {
            initialization = parseExpression();
        }
    }
    expectSeparator(";");
    
    // 解析循环条件
    std::shared_ptr<ASTNode> condition = nullptr;
    if (!matchSeparator(";")) {
        condition = parseExpression();
    }
    expectSeparator(";");
    
    // 解析递增表达式 - 可能是赋值表达式
    std::shared_ptr<ASTNode> increment = nullptr;
    if (!matchSeparator(")")) {
        // 检查是否是赋值表达式（标识符 = 表达式）
        if (match(Lexer::TokenType::IDENTIFIER)) {
            // 保存标识符的位置
            int assignLine = currentToken.line;
            int assignColumn = currentToken.column;
            
            std::string name = currentToken.value;
            getNextToken();
            
            if (matchOperator("=")) {
                // 这是一个赋值表达式
                getNextToken();
                auto value = parseExpression();
                increment = std::make_shared<AssignmentNode>(name, value, assignLine, assignColumn);
            } else {
                // 不是赋值表达式，回退到普通表达式
                // 我们需要回退令牌位置，但这里简化处理：重新解析为表达式
                // 实际上，我们应该将令牌放回，但这里简化处理
                throw std::runtime_error("Expected assignment operator in for loop increment");
            }
        } else {
            increment = parseExpression();
        }
    }
    expectSeparator(")");
    
    expectSeparator("{");
    auto loopBody = parseStatementBlock();
    expectSeparator("}");
    
    return std::make_shared<ForLoopNode>(initialization, condition, increment, loopBody, line, column);
}

// 解析语句块
std::shared_ptr<ProgramNode> Parser::parseStatementBlock() {
    auto block = std::make_shared<ProgramNode>();
    
    // 解析所有语句直到遇到}
    while (!matchSeparator("}")) {
        block->statements.push_back(parseStatement());
    }
    
    return block;
}

// 解析表达式
std::shared_ptr<ASTNode> Parser::parseExpression() {
    return parseLogicalExpression();
}

// 解析逻辑表达式（与、或、非）
std::shared_ptr<ASTNode> Parser::parseLogicalExpression() {
    // 解析逻辑或表达式
    return parseLogicalOrExpression();
}

// 解析逻辑或表达式（或）
std::shared_ptr<ASTNode> Parser::parseLogicalOrExpression() {
    auto leftNode = parseLogicalAndExpression();
    
    // 处理逻辑或运算符
    while (matchKeyword("或")) {
        std::string op = currentToken.value;
        int line = currentToken.line;
        int column = currentToken.column;
        getNextToken();
        auto rightNode = parseLogicalAndExpression();
        leftNode = std::make_shared<BinaryOperationNode>(op, leftNode, rightNode, line, column);
    }
    
    return leftNode;
}

// 解析逻辑与表达式（与）
std::shared_ptr<ASTNode> Parser::parseLogicalAndExpression() {
    // 解析比较表达式作为左操作数（可能带有"非"前缀）
    auto leftNode = parseComparisonExpressionWithNot();
    
    // 处理逻辑与运算符（支持"与"和"且"）
    while (matchKeyword("与") || matchKeyword("且")) {
        std::string op = currentToken.value;
        int line = currentToken.line;
        int column = currentToken.column;
        getNextToken();
        auto rightNode = parseComparisonExpressionWithNot();
        leftNode = std::make_shared<BinaryOperationNode>(op, leftNode, rightNode, line, column);
    }
    
    return leftNode;
}

// 解析可能带有"非"前缀的比较表达式
std::shared_ptr<ASTNode> Parser::parseComparisonExpressionWithNot() {
    // 首先处理"非"运算符（一元运算符）
    if (matchKeyword("非")) {
        int line = currentToken.line;
        int column = currentToken.column;
        getNextToken(); // 消耗"非"
        auto operand = parseComparisonExpression(); // 解析比较表达式作为操作数
        // 创建一个特殊的二元操作节点，左操作数为空，操作符为"非"
        return std::make_shared<BinaryOperationNode>("非", nullptr, operand, line, column);
    }
    
    // 如果没有"非"，直接解析比较表达式
    return parseComparisonExpression();
}

// 解析比较表达式
std::shared_ptr<ASTNode> Parser::parseComparisonExpression() {
    auto leftNode = parseAdditiveExpression();
    
    // 处理比较运算符
    while (matchOperator(">") || matchOperator("<") || matchOperator(">=") || 
           matchOperator("<=") || matchOperator("==") || matchOperator("!=")) {
        std::string op = currentToken.value;
        int line = currentToken.line;
        int column = currentToken.column;
        getNextToken();
        auto rightNode = parseAdditiveExpression();
        leftNode = std::make_shared<BinaryOperationNode>(op, leftNode, rightNode, line, column);
    }
    
    return leftNode;
}

// 解析加减表达式
std::shared_ptr<ASTNode> Parser::parseAdditiveExpression() {
    auto leftNode = parseMultiplicativeExpression();
    
    // 处理连续的加减运算
    while (matchOperator("+") || matchOperator("-")) {
        std::string op = currentToken.value;
        int line = currentToken.line;
        int column = currentToken.column;
        getNextToken();
        auto rightNode = parseMultiplicativeExpression();
        leftNode = std::make_shared<BinaryOperationNode>(op, leftNode, rightNode, line, column);
    }
    
    return leftNode;
}

// 解析乘除表达式
std::shared_ptr<ASTNode> Parser::parseMultiplicativeExpression() {
    auto leftNode = parsePrimaryExpression();
    
    // 处理连续的乘除运算
    while (matchOperator("*") || matchOperator("/")) {
        std::string op = currentToken.value;
        int line = currentToken.line;
        int column = currentToken.column;
        getNextToken();
        auto rightNode = parsePrimaryExpression();
        leftNode = std::make_shared<BinaryOperationNode>(op, leftNode, rightNode, line, column);
    }
    
    return leftNode;
}

// 解析基本表达式（数字、字符串、标识符、括号表达式、布尔字面量、函数调用、数组字面量）
std::shared_ptr<ASTNode> Parser::parsePrimaryExpression() {
    if (match(Lexer::TokenType::NUMBER)) {
        int line = currentToken.line;
        int column = currentToken.column;
        auto node = std::make_shared<NumberNode>(std::stod(currentToken.value), line, column);
        getNextToken();
        return node;
    }
    else if (match(Lexer::TokenType::STRING)) {
        int line = currentToken.line;
        int column = currentToken.column;
        auto node = std::make_shared<StringNode>(currentToken.value, line, column);
        getNextToken();
        return node;
    }
    else if (matchKeyword("真") || matchKeyword("假")) {
        // 布尔字面量：真 -> true, 假 -> false
        int line = currentToken.line;
        int column = currentToken.column;
        bool boolValue = (currentToken.value == "真");
        auto node = std::make_shared<BoolNode>(boolValue, line, column);
        getNextToken();
        return node;
    }
    else if (match(Lexer::TokenType::IDENTIFIER) || match(Lexer::TokenType::KEYWORD)) {
        // 保存标识符或关键字信息
        std::string name = currentToken.value;
        int line = currentToken.line;
        int column = currentToken.column;
        
        // 调试：打印标识符信息
        DEBUG_LOG("parsePrimaryExpression: identifier name = '" << name 
                  << "', currentToken = '" << currentToken.value 
                  << "', type = " << (int)currentToken.type);
        
        getNextToken();
        
        // 调试：在getNextToken之后打印当前令牌
        DEBUG_LOG("parsePrimaryExpression: after getNextToken, currentToken = '" 
                  << currentToken.value << "', type = " << (int)currentToken.type);
        
        // 检查是否是函数调用（标识符或关键字后跟左括号）
        if (matchSeparator("(")) {
            // 调试：匹配到左括号
            DEBUG_LOG("parsePrimaryExpression: matchSeparator('(') returned true");
            // 这是一个函数调用
            return parseFunctionCall(name);
        } else {
            // 调试：没有匹配到左括号
            DEBUG_LOG("parsePrimaryExpression: matchSeparator('(') returned false");
            // 普通标识符或关键字，但可能需要处理成员访问
            std::shared_ptr<ASTNode> currentNode = std::make_shared<IdentifierNode>(name, line, column);
            
            // 处理成员访问链：obj.member1.member2.method()
            while (matchSeparator(".")) {
                // 解析成员访问
                auto memberAccess = parseMemberAccess();
                // 设置成员访问的对象为当前节点
                auto memberAccessNode = std::dynamic_pointer_cast<MemberAccessNode>(memberAccess);
                if (memberAccessNode) {
                    memberAccessNode->setObject(currentNode);
                }
                currentNode = memberAccess;
                
                // 检查成员访问后是否是方法调用（如 obj.method()）
                if (matchSeparator("(")) {
                    // 这是一个方法调用
                    auto methodCall = parseMethodCall(currentNode, memberAccessNode->getMemberName());
                    currentNode = methodCall;
                }
                
                // 方法调用后可能还有成员访问（如 obj.method().member）
                // 或者成员访问后可能还有成员访问（如 obj.member1.member2）
                // 这将在下一次循环中处理
            }
            
            return currentNode;
        }
    }
    else if (matchSeparator("(")) {
        getNextToken();
        auto node = parseExpression();
        expectSeparator(")");
        return node;
    }
    else if (matchSeparator("[")) {
        // 数组字面量
        return parseArrayLiteral();
    }
    else {
        throw std::runtime_error("Expected expression, got: " + currentToken.value);
    }
}

// 解析函数声明
std::shared_ptr<ASTNode> Parser::parseFunctionDeclaration() {
    // 保存"函数"关键字的位置
    int line = currentToken.line;
    int column = currentToken.column;
    
    expectKeyword("函数");
    
    // 解析返回类型
    std::string returnType = "空";
    if (matchKeyword("整数") || matchKeyword("小数") || matchKeyword("字符串") || matchKeyword("布尔") || matchKeyword("空")) {
        returnType = currentToken.value;
        getNextToken();
    }
    
// 解析函数名 - 可以是标识符或关键字（如"主程序"）
if (!match(Lexer::TokenType::IDENTIFIER) && !match(Lexer::TokenType::KEYWORD)) {
    throw std::runtime_error("Expected function name (identifier or keyword)");
}
std::string name = currentToken.value;
getNextToken();
    
    // 解析参数列表
    expectSeparator("(");
    std::vector<std::shared_ptr<FunctionParameterNode>> parameters;
    
    // 检查是否有参数
    if (!matchSeparator(")")) {
        // 解析第一个参数
        while (true) {
            // 解析参数类型
            if (!matchKeyword("整数") && !matchKeyword("小数") && !matchKeyword("字符串") && !matchKeyword("布尔")) {
                throw std::runtime_error("Expected parameter type");
            }
            std::string paramType = currentToken.value;
            getNextToken();
            
            // 解析参数名
            if (!match(Lexer::TokenType::IDENTIFIER)) {
                throw std::runtime_error("Expected parameter name");
            }
            std::string paramName = currentToken.value;
            getNextToken();
            
            // 创建参数节点
            parameters.push_back(std::make_shared<FunctionParameterNode>(paramType, paramName, currentToken.line, currentToken.column));
            
            // 检查是否有更多参数
            if (matchSeparator(",")) {
                getNextToken();
                continue;
            } else {
                break;
            }
        }
    }
    expectSeparator(")");
    
    // 解析函数体
    expectSeparator("{");
    auto body = parseStatementBlock();
    expectSeparator("}");
    
    return std::make_shared<FunctionDeclarationNode>(returnType, name, parameters, body, line, column);
}

// 解析返回语句
std::shared_ptr<ASTNode> Parser::parseReturnStatement() {
    // 保存"返回"关键字的位置
    int line = currentToken.line;
    int column = currentToken.column;
    
    expectKeyword("返回");
    
    std::shared_ptr<ASTNode> value = nullptr;
    // 检查是否有返回值
    if (!matchSeparator(";")) {
        value = parseExpression();
    }
    
    expectSeparator(";");
    return std::make_shared<ReturnNode>(value, line, column);
}

// 解析函数调用
std::shared_ptr<ASTNode> Parser::parseFunctionCall(const std::string& functionName) {
    // 保存函数名的位置（注意：这里使用当前令牌的位置，因为左括号紧跟在函数名后面）
    int line = currentToken.line;
    int column = currentToken.column;
    
    // 我们已经知道当前令牌是左括号，因为这是在parsePrimaryExpression中检查的
    expectSeparator("(");
    
    std::vector<std::shared_ptr<ASTNode>> arguments;
    
    // 检查是否有参数
    if (!matchSeparator(")")) {
        // 解析第一个参数
        while (true) {
            arguments.push_back(parseExpression());
            
            // 检查是否有更多参数
            if (matchSeparator(",")) {
                getNextToken();
                continue;
            } else {
                break;
            }
        }
    }
    
    // 调试：在expectSeparator(")")之前打印当前令牌
    DEBUG_LOG("parseFunctionCall: before expectSeparator(')'), currentToken = " 
              << currentToken.value << ", type = " << (int)currentToken.type);
    
    expectSeparator(")");
    
    // 调试：在expectSeparator(")")之后打印当前令牌
    DEBUG_LOG("parseFunctionCall: after expectSeparator(')'), currentToken = " 
              << currentToken.value << ", type = " << (int)currentToken.type);
    
    return std::make_shared<FunctionCallNode>(functionName, arguments, line, column);
}

// 解析主程序声明
std::shared_ptr<ASTNode> Parser::parseMainProgramDeclaration() {
    // 保存"主程序"关键字的位置
    int line = currentToken.line;
    int column = currentToken.column;
    
    expectKeyword("主程序");
    
    // 解析参数列表（主程序没有参数，但可能有空括号）
    expectSeparator("(");
    expectSeparator(")");
    
    // 解析函数体
    expectSeparator("{");
    auto body = parseStatementBlock();
    expectSeparator("}");
    
    // 主程序本质上是一个特殊的函数声明，返回类型为"空"，函数名为"主程序"，没有参数
    std::vector<std::shared_ptr<FunctionParameterNode>> parameters; // 空参数列表
    return std::make_shared<FunctionDeclarationNode>("空", "主程序", parameters, body, line, column);
}

// 解析数组字面量
std::shared_ptr<ASTNode> Parser::parseArrayLiteral() {
    // 保存"["的位置
    int line = currentToken.line;
    int column = currentToken.column;
    
    expectSeparator("[");
    
    std::vector<std::shared_ptr<ASTNode>> elements;
    
    // 检查数组是否为空
    if (!matchSeparator("]")) {
        // 解析第一个元素
        while (true) {
            elements.push_back(parseExpression());
            
            // 检查是否有更多元素
            if (matchSeparator(",")) {
                getNextToken();
                continue;
            } else {
                break;
            }
        }
    }
    
    expectSeparator("]");
    
    return std::make_shared<ArrayLiteralNode>(elements, line, column);
}

// 解析结构体声明
std::shared_ptr<ASTNode> Parser::parseStructDeclaration() {
    // 保存"结构体"关键字的位置
    int line = currentToken.line;
    int column = currentToken.column;

    DEBUG_LOG("parseStructDeclaration: entering, currentToken = '" << currentToken.value 
              << "', type = " << (int)currentToken.type);
    
    expectKeyword("结构体");
    
    // 解析结构体名
    if (!match(Lexer::TokenType::IDENTIFIER)) {
        throw std::runtime_error("Expected struct name");
    }
    std::string name = currentToken.value;
    getNextToken();
    
    // 解析结构体体
    expectSeparator("{");
    
    std::vector<std::shared_ptr<StructMemberNode>> members;
    std::vector<std::shared_ptr<MethodDefinitionNode>> methods;
    
    // 解析成员和方法直到遇到}
    while (!matchSeparator("}")) {
        DEBUG_LOG("parseStructDeclaration: in while loop, currentToken = '" << currentToken.value 
                  << "', type = " << (int)currentToken.type);
        
        // 检查是否是方法定义（以函数关键字开头）
        if (matchKeyword("函数")) {
            DEBUG_LOG("parseStructDeclaration: found method definition");
            // 解析方法定义
            getNextToken(); // 消耗"函数"

            // 解析返回类型
            std::string returnType = "空";
            if (matchKeyword("整数") || matchKeyword("小数") || matchKeyword("字符串") || matchKeyword("布尔") || matchKeyword("空")) {
                returnType = currentToken.value;
                DEBUG_LOG("parseStructDeclaration: returnType = " << returnType);
                getNextToken();
            }

            // 解析方法名
            DEBUG_LOG("parseStructDeclaration: before checking method name, currentToken = '" 
                      << currentToken.value << "', type = " << (int)currentToken.type);
            
            if (!match(Lexer::TokenType::IDENTIFIER)) {
                DEBUG_LOG("parseStructDeclaration: ERROR - Expected method name, got '" 
                          << currentToken.value << "', type = " << (int)currentToken.type);
                throw std::runtime_error("Expected method name");
            }
            std::string methodName = currentToken.value;
            DEBUG_LOG("parseStructDeclaration: methodName = " << methodName);
            getNextToken();
            
            // 解析参数列表
            DEBUG_LOG("parseStructDeclaration: before expectSeparator('('), currentToken = '" 
                      << currentToken.value << "', type = " << (int)currentToken.type);
            expectSeparator("(");
            std::vector<std::shared_ptr<FunctionParameterNode>> parameters;

            // 检查是否有参数
            if (!matchSeparator(")")) {
                // 解析第一个参数
                while (true) {
                    // 解析参数类型
                    if (!matchKeyword("整数") && !matchKeyword("小数") && !matchKeyword("字符串") && !matchKeyword("布尔")) {
                        throw std::runtime_error("Expected parameter type");
                    }
                    std::string paramType = currentToken.value;
                    getNextToken();

                    // 解析参数名
                    if (!match(Lexer::TokenType::IDENTIFIER)) {
                        throw std::runtime_error("Expected parameter name");
                    }
                    std::string paramName = currentToken.value;
                    getNextToken();

                    // 创建参数节点
                    parameters.push_back(std::make_shared<FunctionParameterNode>(paramType, paramName, currentToken.line, currentToken.column));

                    // 检查是否有更多参数
                    if (matchSeparator(",")) {
                        getNextToken();
                        continue;
                    } else {
                        break;
                    }
                }
            }
            DEBUG_LOG("parseStructDeclaration: before expectSeparator(')'), currentToken = '" 
                      << currentToken.value << "', type = " << (int)currentToken.type);
            expectSeparator(")");

            // 解析方法体
            DEBUG_LOG("parseStructDeclaration: before expectSeparator('{'), currentToken = '" 
                      << currentToken.value << "', type = " << (int)currentToken.type);
            expectSeparator("{");
            auto body = parseStatementBlock();
            DEBUG_LOG("parseStructDeclaration: after parseStatementBlock, currentToken = '" 
                      << currentToken.value << "', type = " << (int)currentToken.type);
            expectSeparator("}");

            // 创建方法定义节点
            DEBUG_LOG("parseStructDeclaration: creating method definition for " << methodName);
            methods.push_back(std::make_shared<MethodDefinitionNode>(returnType, methodName, parameters, body, line, column));
        } else {
            // 解析成员声明
            // 解析成员类型 - 可以是内置类型关键字或用户定义的结构体类型（标识符）
            std::string memberType;
            
            // 检查是否是内置类型关键字
            if (matchKeyword("整数") || matchKeyword("小数") || matchKeyword("字符串") || matchKeyword("布尔") || matchKeyword("数组")) {
                memberType = currentToken.value;
                getNextToken();
            } 
            // 检查是否是用户定义的结构体类型（标识符）
            else if (match(Lexer::TokenType::IDENTIFIER)) {
                memberType = currentToken.value;
                getNextToken();
            } else {
                throw std::runtime_error("Expected member type (built-in type or user-defined struct type)");
            }
            
            // 解析成员名
            if (!match(Lexer::TokenType::IDENTIFIER)) {
                throw std::runtime_error("Expected member name");
            }
            std::string memberName = currentToken.value;
            getNextToken();
            
            std::shared_ptr<ASTNode> defaultValue = nullptr;
            // 检查是否有默认值
            if (matchOperator("=")) {
                getNextToken();
                defaultValue = parseExpression();
            }
            
            expectSeparator(";");
            
            // 创建成员节点
            members.push_back(std::make_shared<StructMemberNode>(memberType, memberName, defaultValue, line, column));
        }
    }
    
    expectSeparator("}");
    
    return std::make_shared<StructDeclarationNode>(name, members, methods, line, column);
}

// 解析成员访问表达式
std::shared_ptr<ASTNode> Parser::parseMemberAccess() {
    // 这个方法应该从parsePrimaryExpression中调用
    // 我们已经知道当前令牌是"."，并且已经有一个对象表达式
    
    // 保存"."的位置
    int line = currentToken.line;
    int column = currentToken.column;
    
    expectSeparator("."); // 消耗"."
    
    // 解析成员名
    if (!match(Lexer::TokenType::IDENTIFIER)) {
        throw std::runtime_error("Expected member name after '.'");
    }
    std::string memberName = currentToken.value;
    getNextToken();
    
    // 返回一个占位符节点，实际的对象表达式将在调用者中设置
    // 注意：这里我们返回一个MemberAccessNode，但对象表达式是nullptr
    // 调用者需要设置正确的对象表达式
    return std::make_shared<MemberAccessNode>(nullptr, memberName, line, column);
}

// 解析方法调用表达式
std::shared_ptr<ASTNode> Parser::parseMethodCall(std::shared_ptr<ASTNode> object, const std::string& methodName) {
    // 保存方法名的位置（注意：这里使用当前令牌的位置，因为左括号紧跟在方法名后面）
    int line = currentToken.line;
    int column = currentToken.column;
    
    // 我们已经知道当前令牌是左括号
    expectSeparator("(");
    
    std::vector<std::shared_ptr<ASTNode>> arguments;
    
    // 检查是否有参数
    if (!matchSeparator(")")) {
        // 解析第一个参数
        while (true) {
            arguments.push_back(parseExpression());
            
            // 检查是否有更多参数
            if (matchSeparator(",")) {
                getNextToken();
                continue;
            } else {
                break;
            }
        }
    }
    
    expectSeparator(")");
    
    return std::make_shared<MethodCallNode>(object, methodName, arguments, line, column);
}

// 解析结构体类型变量声明
std::shared_ptr<ASTNode> Parser::parseStructVariableDeclaration() {
    // 保存类型名（结构体名）的位置
    int line = currentToken.line;
    int column = currentToken.column;
    
    // 当前令牌应该是结构体类型名（如"点"）
    std::string type = currentToken.value;
    getNextToken(); // 消耗类型名
    
    // 解析变量名
    if (!match(Lexer::TokenType::IDENTIFIER)) {
        throw std::runtime_error("Expected variable name after struct type");
    }
    std::string name = currentToken.value;
    getNextToken(); // 消耗变量名
    
    std::shared_ptr<ASTNode> value = nullptr;
    // 检查是否有初始值
    if (matchOperator("=")) {
        getNextToken(); // 消耗"="
        value = parseExpression();
    }
    
    expectSeparator(";");
    
    // 创建变量声明节点
    // 注意：对于结构体类型，我们使用相同的VariableDeclarationNode
    // 解释器需要知道如何处理结构体类型的变量
    return std::make_shared<VariableDeclarationNode>(type, name, value, line, column);
}

// 解析成员赋值语句（如 obj.member = value）
std::shared_ptr<ASTNode> Parser::parseMemberAssignment(std::shared_ptr<ASTNode> leftExpr) {
    // 保存"="运算符的位置
    int line = currentToken.line;
    int column = currentToken.column;
    
    // 我们已经知道当前令牌是"="
    expectOperator("=");
    
    // 解析右侧表达式
    auto rightExpr = parseExpression();
    
    expectSeparator(";");
    
    // 创建成员赋值节点
    // 注意：我们需要一个特殊的节点类型来处理成员赋值
    // 这里我们暂时使用AssignmentNode，但需要修改它以支持成员访问作为左值
    // 首先检查leftExpr是否是MemberAccessNode
    if (auto memberAccess = std::dynamic_pointer_cast<MemberAccessNode>(leftExpr)) {
        // 这是一个成员访问赋值
        return std::make_shared<MemberAssignmentNode>(memberAccess->getObject(), memberAccess->getMemberName(), rightExpr, line, column);
    } else {
        // 对于其他情况，使用普通的AssignmentNode
        // 但我们需要获取标识符名
        if (auto identifier = std::dynamic_pointer_cast<IdentifierNode>(leftExpr)) {
            return std::make_shared<AssignmentNode>(identifier->getName(), rightExpr, line, column);
        } else {
            // 如果既不是MemberAccessNode也不是IdentifierNode，抛出一个错误
            throw std::runtime_error("Invalid left-hand side in assignment");
        }
    }
}
