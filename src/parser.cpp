#include "parser.h"
#include <stdexcept>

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
    // 打印语句
    if (matchKeyword("打印") || matchKeyword("输出")) {
        return parsePrintStatement();
    }
    // 变量声明
    else if (matchKeyword("整数") || matchKeyword("小数") || matchKeyword("字符串") || matchKeyword("布尔")) {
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
    // 赋值语句
    else if (match(Lexer::TokenType::IDENTIFIER)) {
        return parseAssignmentStatement();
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
    }
    
    expectSeparator(";");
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
        if (matchKeyword("整数") || matchKeyword("小数") || matchKeyword("字符串") || matchKeyword("布尔")) {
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
    // 调试：打印当前令牌
    // std::cout << "DEBUG parseLogicalExpression: currentToken = " << currentToken.value << ", type = " << (int)currentToken.type << std::endl;
    
    // 解析比较表达式作为左操作数（可能带有"非"前缀）
    auto leftNode = parseComparisonExpressionWithNot();
    
    // 处理逻辑运算符（与、或）
    while (matchKeyword("与") || matchKeyword("或")) {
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

// 解析基本表达式（数字、字符串、标识符、括号表达式、布尔字面量）
std::shared_ptr<ASTNode> Parser::parsePrimaryExpression() {
    // 处理"非"运算符（一元运算符）
    if (matchKeyword("非")) {
        // 直接调用parseLogicalExpression来处理"非"运算符
        // 因为parseLogicalExpression已经能处理"非"运算符
        return parseLogicalExpression();
    }
    else if (match(Lexer::TokenType::NUMBER)) {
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
    else if (match(Lexer::TokenType::IDENTIFIER)) {
        int line = currentToken.line;
        int column = currentToken.column;
        auto node = std::make_shared<IdentifierNode>(currentToken.value, line, column);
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
    else if (matchSeparator("(")) {
        getNextToken();
        auto node = parseExpression();
        expectSeparator(")");
        return node;
    }
    else {
        throw std::runtime_error("Expected expression, got: " + currentToken.value);
    }
}
