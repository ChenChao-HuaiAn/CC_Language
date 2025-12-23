#ifndef LEXER_H
#define LEXER_H

#include <string>
#include <vector>
#include <map>

// CC_Language - 中文风格编程语言解释器

// 词法分析器
class Lexer {
public:
    // 令牌类型枚举
    enum TokenType {
        IDENTIFIER, // 标识符
        NUMBER,     // 数字
        STRING,     // 字符串
        KEYWORD,    // 关键字
        OPERATOR,   // 运算符
        SEPARATOR,  // 分隔符
        END         // 结束
    };

    // 令牌结构
    struct Token {
        TokenType type;   // 令牌类型
        std::string value; // 令牌值
        int line;          // 所在行号
        int column;        // 所在列号（从1开始）
        
        Token() : type(END), value(""), line(0), column(0) {}
        Token(TokenType t, const std::string& v, int l, int c) : type(t), value(v), line(l), column(c) {}
    };

private:
    std::string source;    // 源代码
    size_t position;       // 当前位置
    int line;              // 当前行号
    char currentChar;      // 当前字符
    
    // 关键字映射表（中文到内部表示）
    std::map<std::string, std::string> keywordMap;

    // 向前移动一个字符
    void advance();
    
    // 获取完整的UTF-8字符
    std::string getUtf8Char();
    
    // 查看下一个字符（不移动位置）
    char peek();

    // 跳过空白字符
    void skipWhitespace();

    // 检查是否是标识符起始字符
    bool isIdentifierStart(char c);

    // 检查是否是标识符字符
    bool isIdentifierChar(char c);

public:
    // 构造函数
    Lexer(const std::string& input);

    // 获取下一个令牌
    Token getNextToken();
    
    // 查看下一个令牌（不改变状态）
    Token peekToken();
};

#endif // LEXER_H
