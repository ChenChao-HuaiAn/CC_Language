#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
CC语言代码补全工具
这是一个简单的命令行代码补全工具，用于CC语言
"""

import sys
import os
import platform
from typing import List, Dict

# Windows兼容性处理
if platform.system() == 'Windows':
    try:
        import pyreadline3 as readline
    except ImportError:
        print("警告: 在Windows上需要pyreadline3模块以获得更好的交互体验")
        print("请运行: pip install pyreadline3")
        readline = None
else:
    import readline

# CC语言关键字和类型
KEYWORDS = [
    # 控制关键字
    '如果', '否则', '当', '循环', '中断', '继续', '返回', '主程序',
    
    # 声明关键字
    '函数', '变量',
    
    # 操作符关键字
    '与', '且', '或', '非',
    
    # 其他关键字
    '打印', '输出', '长度',
]

TYPES = [
    '整数', '小数', '字符串', '布尔', '数组', '列表'
]

LITERALS = [
    '真', '假', '空'
]

BUILTIN_FUNCTIONS = [
    '打印', '输出', '长度'
]

# 上下文感知的补全建议
CONTEXT_SUGGESTIONS = {
    'type_declaration': TYPES,
    'after_if': ['否则'],
    'after_while': ['中断', '继续'],
    'in_expression': KEYWORDS + LITERALS,
}

def get_completions(text: str, line: str, context: Dict) -> List[str]:
    """获取补全建议"""
    suggestions = []
    
    # 如果文本以类型开头，建议类型
    if any(line.strip().startswith(t + ' ') for t in TYPES):
        suggestions.extend(TYPES)
    
    # 如果文本以"如果"开头，建议"否则"
    if '如果' in line and '否则' not in line:
        suggestions.append('否则')
    
    # 如果文本以"当"或"循环"开头，建议控制关键字
    if any(keyword in line for keyword in ['当', '循环']):
        suggestions.extend(['中断', '继续'])
    
    # 通用关键字建议
    suggestions.extend(KEYWORDS)
    
    # 类型建议
    suggestions.extend(TYPES)
    
    # 字面量建议
    suggestions.extend(LITERALS)
    
    # 内置函数建议
    suggestions.extend(BUILTIN_FUNCTIONS)
    
    # 去重并过滤匹配项
    unique_suggestions = []
    seen = set()
    for suggestion in suggestions:
        if suggestion not in seen and suggestion.startswith(text):
            unique_suggestions.append(suggestion)
            seen.add(suggestion)
    
    return unique_suggestions

def interactive_completer():
    """交互式代码补全"""
    print("CC语言代码补全工具")
    print("输入CC语言代码，按Tab键补全，输入'exit'退出")
    print("=" * 50)
    
    # 检查readline是否可用
    if readline is None:
        print("注意: 在Windows上，Tab补全功能需要pyreadline3模块")
        print("请运行: pip install pyreadline3")
        print("当前使用简化模式...")
    
    # 设置readline补全（如果可用）
    if readline is not None:
        def completer(text, state):
            line = readline.get_line_buffer()
            suggestions = get_completions(text, line, {})
            if state < len(suggestions):
                return suggestions[state]
            else:
                return None
        
        readline.set_completer(completer)
        readline.parse_and_bind('tab: complete')
    
    while True:
        try:
            user_input = input("cc> ")
            if user_input.lower() in ['exit', 'quit', '退出']:
                print("再见！")
                break
            
            # 显示可能的补全
            if user_input:
                suggestions = get_completions(user_input, user_input, {})
                if suggestions:
                    print(f"可能的补全: {', '.join(suggestions[:5])}")
                    if len(suggestions) > 5:
                        print(f"... 还有 {len(suggestions) - 5} 个建议")
                else:
                    print("没有找到匹配的补全")
        
        except KeyboardInterrupt:
            print("\n再见！")
            break
        except EOFError:
            print("\n再见！")
            break
        except Exception as e:
            print(f"错误: {e}")
            continue

def file_completion(filename: str):
    """为文件提供补全建议"""
    try:
        with open(filename, 'r', encoding='utf-8') as f:
            content = f.read()
        
        print(f"文件: {filename}")
        print("=" * 50)
        
        # 提取所有标识符
        import re
        identifiers = re.findall(r'[a-zA-Z_\u4e00-\u9fa5][a-zA-Z0-9_\u4e00-\u9fa5]*', content)
        unique_identifiers = list(set(identifiers))
        
        print(f"文件中找到 {len(unique_identifiers)} 个唯一标识符:")
        for i, identifier in enumerate(sorted(unique_identifiers), 1):
            print(f"  {i:3d}. {identifier}")
        
        print("\n关键字建议:")
        for i, keyword in enumerate(KEYWORDS, 1):
            print(f"  {i:3d}. {keyword}")
        
        print("\n类型建议:")
        for i, type_name in enumerate(TYPES, 1):
            print(f"  {i:3d}. {type_name}")
        
    except FileNotFoundError:
        print(f"错误: 文件 '{filename}' 未找到")
    except Exception as e:
        print(f"错误: {e}")

def main():
    """主函数"""
    if len(sys.argv) < 2:
        interactive_completer()
    else:
        command = sys.argv[1]
        if command == 'interactive':
            interactive_completer()
        elif command == 'file' and len(sys.argv) > 2:
            file_completion(sys.argv[2])
        elif os.path.isfile(command):
            file_completion(command)
        else:
            print("CC语言代码补全工具")
            print("用法:")
            print(f"  {sys.argv[0]}                    # 启动交互式模式")
            print(f"  {sys.argv[0]} interactive       # 启动交互式模式")
            print(f"  {sys.argv[0]} file <文件名>     # 分析文件并提供补全建议")
            print(f"  {sys.argv[0]} <文件名>          # 分析文件并提供补全建议")

if __name__ == '__main__':
    main()
