#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
CC语言语法高亮工具
这是一个简单的命令行语法高亮器，用于CC语言源代码
"""

import sys
import re
from typing import List, Tuple

# 颜色代码
class Colors:
    RESET = '\033[0m'
    RED = '\033[91m'
    GREEN = '\033[92m'
    YELLOW = '\033[93m'
    BLUE = '\033[94m'
    MAGENTA = '\033[95m'
    CYAN = '\033[96m'
    WHITE = '\033[97m'
    GRAY = '\033[90m'

# CC语言关键字和对应的颜色
KEYWORDS = {
    # 控制关键字
    '如果': Colors.GREEN,
    '否则': Colors.GREEN,
    '当': Colors.GREEN,
    '循环': Colors.GREEN,
    '中断': Colors.GREEN,
    '继续': Colors.GREEN,
    '返回': Colors.GREEN,
    '主程序': Colors.GREEN,
    
    # 声明关键字
    '函数': Colors.MAGENTA,
    '变量': Colors.MAGENTA,
    
    # 操作符关键字
    '与': Colors.YELLOW,
    '且': Colors.YELLOW,
    '或': Colors.YELLOW,
    '非': Colors.YELLOW,
    
    # 其他关键字
    '打印': Colors.CYAN,
    '输出': Colors.CYAN,
    '长度': Colors.CYAN,
}

# 类型关键字
TYPES = {
    '整数': Colors.BLUE,
    '小数': Colors.BLUE,
    '字符串': Colors.BLUE,
    '布尔': Colors.BLUE,
    '数组': Colors.BLUE,
    '列表': Colors.BLUE,
}

# 字面量
LITERALS = {
    '真': Colors.RED,
    '假': Colors.RED,
    '空': Colors.RED,
}

# 运算符
OPERATORS = r'[+\-*/%=!<>]=?|&&|\|\||!'

# 字符串正则表达式
STRING_PATTERN = r'"[^"\\]*(?:\\.[^"\\]*)*"'

# 数字正则表达式
NUMBER_PATTERN = r'\b\d+(\.\d+)?\b'

# 注释正则表达式
COMMENT_PATTERN = r'//.*|/\*[\s\S]*?\*/'

def highlight_line(line: str) -> str:
    """高亮单行代码"""
    result = line
    
    # 高亮注释
    def highlight_comment(match):
        return Colors.GRAY + match.group(0) + Colors.RESET
    result = re.sub(COMMENT_PATTERN, highlight_comment, result)
    
    # 高亮字符串
    def highlight_string(match):
        return Colors.YELLOW + match.group(0) + Colors.RESET
    result = re.sub(STRING_PATTERN, highlight_string, result)
    
    # 高亮数字
    def highlight_number(match):
        return Colors.MAGENTA + match.group(0) + Colors.RESET
    result = re.sub(NUMBER_PATTERN, highlight_number, result)
    
    # 高亮关键字
    for keyword, color in KEYWORDS.items():
        pattern = r'\b' + re.escape(keyword) + r'\b'
        result = re.sub(pattern, color + keyword + Colors.RESET, result)
    
    # 高亮类型
    for type_name, color in TYPES.items():
        pattern = r'\b' + re.escape(type_name) + r'\b'
        result = re.sub(pattern, color + type_name + Colors.RESET, result)
    
    # 高亮字面量
    for literal, color in LITERALS.items():
        pattern = r'\b' + re.escape(literal) + r'\b'
        result = re.sub(pattern, color + literal + Colors.RESET, result)
    
    # 高亮运算符
    def highlight_operator(match):
        return Colors.CYAN + match.group(0) + Colors.RESET
    result = re.sub(OPERATORS, highlight_operator, result)
    
    return result

def highlight_file(filename: str, show_line_numbers: bool = True):
    """高亮整个文件"""
    try:
        with open(filename, 'r', encoding='utf-8') as f:
            lines = f.readlines()
        
        print(f"\n{Colors.WHITE}=== CC语言语法高亮: {filename} ==={Colors.RESET}\n")
        
        for i, line in enumerate(lines, 1):
            highlighted_line = highlight_line(line.rstrip('\n'))
            if show_line_numbers:
                line_num = f"{Colors.GRAY}{i:3d}{Colors.RESET} "
                print(line_num + highlighted_line)
            else:
                print(highlighted_line)
        
        print(f"\n{Colors.WHITE}=== 文件结束 ==={Colors.RESET}")
        
    except FileNotFoundError:
        print(f"{Colors.RED}错误: 文件 '{filename}' 未找到{Colors.RESET}")
    except Exception as e:
        print(f"{Colors.RED}错误: {e}{Colors.RESET}")

def main():
    """主函数"""
    if len(sys.argv) < 2:
        print(f"{Colors.CYAN}CC语言语法高亮工具{Colors.RESET}")
        print(f"用法: {sys.argv[0]} <文件名> [--no-line-numbers]")
        print(f"示例: {sys.argv[0]} example.cc")
        print(f"       {sys.argv[0]} example.cc --no-line-numbers")
        return
    
    filename = sys.argv[1]
    show_line_numbers = True
    
    if len(sys.argv) > 2 and sys.argv[2] == '--no-line-numbers':
        show_line_numbers = False
    
    highlight_file(filename, show_line_numbers)

if __name__ == '__main__':
    main()
