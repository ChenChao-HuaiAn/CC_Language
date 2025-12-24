// 版权声明
// 版权所有 (c) 2025 陈超
// 保留所有权利
//
// 本软件及其相关文档文件（以下简称"软件"）的版权归陈超所有。
// 陈超保留所有权利，除非明确授权，否则不得复制、修改、分发或使用本软件。

#include "lexer.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <memory>

// 构造函数
Lexer::Lexer(const std::string& input) : source(input), position(0), line(1) {
    // 初始化关键字映射表
    keywordMap = {
        {"如果", "if"},
        {"否则", "else"},
        {"当", "while"},
        {"循环", "for"},
        {"返回", "return"},
        {"函数", "def"},
        {"打印", "print"},
        {"输出", "print"},  // 添加输出关键字
        {"真", "true"},
        {"假", "false"},
        {"空", "null"},
        {"与", "and"},
        {"且", "and"},  // 添加"且"作为"与"的别名
        {"或", "or"},
        {"非", "not"},
        {"整数", "int"},
        {"小数", "float"},
        {"字符串", "string"},
        {"布尔", "bool"},
        {"数组", "array"},
        {"列表", "list"},
        {"长度", "len"},
        {"中断", "break"},
        {"继续", "continue"},
        {"主程序", "main"},
        {"变量", "var"},  // 添加变量关键字用于类型推断
        {"结构体", "struct"}  // 添加结构体关键字
    };
    
    if (!source.empty()) {
        currentChar = source[0];
    } else {
        currentChar = '\0';
    }
}

// 向前移动一个字符
void Lexer::advance() {
    position++;
    if (position >= source.length()) {
        currentChar = '\0';
        return;
    }
    
    // 直接获取下一个字符
    currentChar = source[position];
}

// 获取完整的UTF-8字符
std::string Lexer::getUtf8Char() {
    if (position >= source.length()) {
        return "";
    }
    
    std::string utf8Char;
    unsigned char firstByte = static_cast<unsigned char>(source[position]);
    
    // 根据UTF-8编码规则确定字符长度
    if (firstByte < 0x80) {
        // 单字节ASCII字符
        utf8Char += source[position];
        position++;
    } else if ((firstByte & 0xE0) == 0xC0) {
        // 2字节UTF-8字符
        if (position + 1 < source.length()) {
            utf8Char = source.substr(position, 2);
            position += 2;
        }
    } else if ((firstByte & 0xF0) == 0xE0) {
        // 3字节UTF-8字符（中文常用）
        if (position + 2 < source.length()) {
            utf8Char = source.substr(position, 3);
            position += 3;
        }
    } else if ((firstByte & 0xF8) == 0xF0) {
        // 4字节UTF-8字符
        if (position + 3 < source.length()) {
            utf8Char = source.substr(position, 4);
            position += 4;
        }
    } else {
        // 无效的UTF-8，按单字节处理
        utf8Char += source[position];
        position++;
    }
    
    return utf8Char;
}

// 查看下一个字符（不移动位置）
char Lexer::peek() {
    if (position + 1 >= source.length()) {
        return '\0';
    }
    return source[position + 1];
}

// 跳过空白字符和注释
void Lexer::skipWhitespace() {
    while (true) {
        // 跳过空白字符
        while (currentChar == ' ' || currentChar == '\t' || currentChar == '\n' || currentChar == '\r') {
            if (currentChar == '\n') {
                line++;
            }
            advance();
        }
        
        // 检查单行注释
        if (currentChar == '/' && peek() == '/') {
            // 跳过直到行尾
            while (currentChar != '\n' && currentChar != '\0') {
                advance();
            }
            continue; // 继续跳过可能存在的更多空白或注释
        }
        
        // 检查多行注释
        if (currentChar == '/' && peek() == '*') {
            // 跳过 /*
            advance(); // 跳过 /
            advance(); // 跳过 *
            
            // 跳过直到 */
            while (currentChar != '\0') {
                if (currentChar == '*' && peek() == '/') {
                    advance(); // 跳过 *
                    advance(); // 跳过 /
                    break;
                }
                if (currentChar == '\n') {
                    line++;
                }
                advance();
            }
            continue; // 继续跳过可能存在的更多空白或注释
        }
        
        // 如果没有注释，退出循环
        break;
    }
}

// 检查是否是标识符起始字符
bool Lexer::isIdentifierStart(char c) {
    unsigned char uc = static_cast<unsigned char>(c);
    return (uc >= 'a' && uc <= 'z') || (uc >= 'A' && uc <= 'Z') || uc == '_' || (uc >= 0x80); // 所有非ASCII字符（包括中文）都视为标识符起始字符
}

// 检查是否是标识符字符
bool Lexer::isIdentifierChar(char c) {
    unsigned char uc = static_cast<unsigned char>(c);// 将字符转换为无符号字符，避免负索引问题
    return isIdentifierStart(c) || (uc >= '0' && uc <= '9') || (uc >= 0x80); // 所有非ASCII字符（包括中文）都视为标识符字符
}

// 获取下一个令牌
Lexer::Token Lexer::getNextToken() {
    skipWhitespace();

    // 计算当前列号（从1开始）
    int column = 1;
    if (position > 0) {
        // 查找当前行的起始位置
        size_t lineStart = source.rfind('\n', position - 1);
        if (lineStart == std::string::npos) {
            lineStart = 0;
        } else {
            lineStart++; // 跳过换行符
        }
        column = static_cast<int>(position - lineStart) + 1;
    }

    if (currentChar == '\0') {
        return Token(TokenType::END, "", line, column);
    }

    // 标识符或关键字
    if (isIdentifierStart(currentChar)) {
        std::string identifier;
        
        // 使用getUtf8Char()逐个获取完整的UTF-8字符
        while (isIdentifierChar(currentChar)) {
            // 获取完整的UTF-8字符
            std::string utf8Char = getUtf8Char();
            if (utf8Char.empty()) {
                break;
            }
            identifier += utf8Char;
            
            // 更新currentChar以便继续检查
            if (position < source.length()) {
                currentChar = source[position];
            } else {
                currentChar = '\0';
            }
            
            // 检查下一个字符是否是标识符字符
            if (!isIdentifierChar(currentChar)) {
                break;
            }
        }
        
        // 检查是否是关键字
        if (keywordMap.find(identifier) != keywordMap.end()) {
            return Token(TokenType::KEYWORD, identifier, line, column);
        }
        return Token(TokenType::IDENTIFIER, identifier, line, column);
    }

    // 数字
    if (isdigit(currentChar)) {
        std::string number;
        bool hasDecimal = false;
        
        while (isdigit(currentChar) || (currentChar == '.' && !hasDecimal)) {
            if (currentChar == '.') hasDecimal = true;
            number += currentChar;
            advance();
        }
        return Token(TokenType::NUMBER, number, line, column);
    }

    // 字符串
    if (currentChar == '"' || currentChar == '\'') {
        char quoteType = currentChar;
        advance();
        std::string str;
        
        while (currentChar != quoteType && currentChar != '\0') {
            if (currentChar == '\\') {
                advance();
                if (currentChar == 'n') str += '\n';
                else if (currentChar == 't') str += '\t';
                else str += currentChar;
            } else {
                str += currentChar;
            }
            advance();
        }
        
        if (currentChar == quoteType) {
            advance();
        }
        
        return Token(TokenType::STRING, str, line, column);
    }

    // 运算符和分隔符
    char currentOp = currentChar;
    advance();

    std::string opValue(1, currentOp);  // 初始化运算符值为当前字符
    
    // 检查多字符运算符
    if (currentOp == '=' && currentChar == '=') {
        opValue += currentChar;
        advance();
    } else if (currentOp == '!' && currentChar == '=') {
        opValue += currentChar;
        advance();
    } else if (currentOp == '<' && currentChar == '=') {
        opValue += currentChar;
        advance();
    } else if (currentOp == '>' && currentChar == '=') {
        opValue += currentChar;
        advance();
    } else if (currentOp == '+' && currentChar == '=') {    /* 加法赋值运算符*/
        opValue += currentChar;
        advance();
    } else if (currentOp == '-' && currentChar == '=') {
        opValue += currentChar;
        advance();
    } else if (currentOp == '*' && currentChar == '=') {
        opValue += currentChar;
        advance();
    } else if (currentOp == '/' && currentChar == '=') {
        opValue += currentChar;
        advance();
    }

    // 判断是运算符还是分隔符
    if (opValue == ";" || opValue == "{" || opValue == "}" || 
        opValue == "(" || opValue == ")" || opValue == "[" || 
        opValue == "]" || opValue == "," || opValue == ":" || 
        opValue == ".") {
        return Token(TokenType::SEPARATOR, opValue, line, column);
    } else {
        return Token(TokenType::OPERATOR, opValue, line, column);
    }
}

// 查看下一个令牌（不改变状态）
Lexer::Token Lexer::peekToken() {
    // 保存当前状态
    size_t savedPosition = position;
    int savedLine = line;
    char savedCurrentChar = currentChar;
    
    // 获取下一个令牌
    Token nextToken = getNextToken();
    
    // 恢复状态
    position = savedPosition;
    line = savedLine;
    currentChar = savedCurrentChar;
    
    return nextToken;
}
