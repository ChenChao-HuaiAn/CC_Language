# CC_Language - 中文编程语言

[![GitHub license](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)
[![GitHub stars](https://img.shields.io/github/stars/ChenChao-HuaiAn/CC_Language.svg)](https://github.com/ChenChao-HuaiAn/CC_Language/stargazers)
[![GitHub issues](https://img.shields.io/github/issues/ChenChao-HuaiAn/CC_Language.svg)](https://github.com/ChenChao-HuaiAn/CC_Language/issues)

CC_Language 是一个创新的中文编程语言，旨在为中文用户提供更友好、更直观的编程体验。它结合了Python的简洁语法和C语言的强大功能，支持完整的中文关键字和标识符。

## ✨ 特性亮点

### 🎯 中文友好
- **全中文关键字**：`如果`、`否则`、`当`、`循环`、`函数`等
- **中文标识符**：变量名、函数名均可使用中文
- **中文注释**：完全支持中文注释和文档

### 🚀 多执行引擎
- **解释器模式**：AST解释执行，便于调试
- **字节码模式**：中间字节码编译，性能优化
- **JIT模式**：热点代码即时编译，最高性能

### 📚 丰富标准库
- **数学函数**：三角函数、指数对数、随机数等
- **字符串处理**：长度、大小写转换、查找替换等
- **文件操作**：读写文件、追加内容
- **时间日期**：时间获取、格式化、休眠
- **数组操作**：切片、排序、映射、过滤

### 🔧 完整开发工具
- **REPL环境**：交互式编程，支持多行输入
- **调试器**：断点设置、单步执行、变量查看
- **语法高亮**：VSCode扩展支持
- **单元测试**：完整的测试框架

## 📦 快速开始

## 开发环境
- 编译器：g++ (支持C++17)
- 构建系统：自定义构建脚本
- IDE：VSCode（已配置语言支持）
- Python 3.6+（用于工具脚本）

## 项目结构

```
CC_Language/
├── README.md                 # 项目说明文档
├── .gitignore               # Git忽略文件
├── src/                     # 源代码目录
│   ├── *.cpp               # C++源文件
│   └── *.h                 # C++头文件
├── bin/                     # 可执行文件目录
│   ├── cc_language.exe     # 主解释器
│   ├── cc_debugger.exe     # 调试器控制台
│   └── cc_repl.exe         # 交互式REPL环境
├── obj/                     # 编译对象文件目录
│   └── *.o                 # 编译中间文件
├── docs/                    # 文档目录
│   ├── CC_Language语法规范.md
│   ├── VSCode_CC_Language_Setup.md
│   ├── 完善和升级.md
│   ├── 标准库功能文档.md
│   └── 版本更新文档.md
├── scripts/                 # 构建脚本目录
│   ├── build.ps1           # PowerShell构建脚本
│   ├── build.sh            # Bash构建脚本
│   └── compile.bat         # Windows批处理构建脚本
├── tests/                   # 测试文件目录
│   ├── test_framework.h
│   └── test_runner.cpp
├── tools/                   # 工具脚本目录
│   ├── code_completer.py
│   ├── README.md
│   └── syntax_highlighter.py
└── .vscode/                 # VSCode配置目录
    ├── cc-completion.js
    ├── cc-language-support-1.0.0.tgz
    ├── cc-language.tmLanguage.json
    ├── language-configuration.json
    ├── package.json
    └── settings.json
```

## 构建说明

### Windows (PowerShell)
```powershell
cd scripts
.\build.ps1
```

### Windows (CMD)
```cmd
cd scripts
compile.bat
```

### Linux/macOS (Bash)
```bash
cd scripts
chmod +x build.sh
./build.sh
```

## 使用说明

### 运行解释器
```bash
cd bin
./cc_language.exe [脚本文件.cc]
```

### 运行REPL环境
```bash
cd bin
./cc_repl.exe
```

### 运行调试器
```bash
cd bin
./cc_debugger.exe [脚本文件.cc]
```

## 📖 语言特性

### 基本语法

```cc
// Hello World
打印("你好，世界！");

// 变量声明
整数 年龄 = 25;
小数 价格 = 99.99;
字符串 姓名 = "张三";
布尔 已婚 = 假;
数组 数字列表 = [1, 2, 3, 4, 5];

// 类型推断
变量 数量 = 10;           // 自动推断为整数
变量 消息 = "你好世界";    // 自动推断为字符串
```

### 控制结构

```cc
// 条件语句
如果 (年龄 >= 18) {
    打印("成年人");
} 否则 {
    打印("未成年人");
}

// 循环语句
变量 i = 0;
当 (i < 10) {
    打印(i);
    i = i + 1;
}

// for循环
循环 (变量 j = 0; j < 10; j = j + 1) {
    打印(j);
}
```

### 函数定义

```cc
// 函数声明
函数 整数 加法(整数 a, 整数 b) {
    返回 a + b;
}

// 递归函数
函数 整数 阶乘(整数 n) {
    如果 (n <= 1) {
        返回 1;
    }
    返回 n * 阶乘(n - 1);
}

// 主程序入口
主程序() {
    变量 结果 = 加法(10, 20);
    打印("结果：" + 结果);
}
```

### 结构体支持（新增）

```cc
// 结构体定义
结构体 学生 {
    字符串 姓名;
    整数 年龄;
    数组 成绩;
    
    // 方法定义
    函数 字符串 获取信息() {
        返回 姓名 + "，年龄：" + 年龄;
    }
}

// 使用结构体
主程序() {
    学生 小明;
    小明.姓名 = "小明";
    小明.年龄 = 18;
    小明.成绩 = [85, 92, 78];
    
    打印(小明.获取信息());
}
```

## 📚 标准库示例

### 数学运算

```cc
打印("正弦(45°) = " + 正弦(45.0));
打印("平方根(25) = " + 平方根(25.0));
打印("圆周率 = " + 圆周率());
```

### 字符串处理

```cc
变量 文本 = "  Hello, CC Language!  ";
打印("原始: '" + 文本 + "'");
打印("修剪: '" + 修剪(文本) + "'");
打印("转大写: '" + 转大写(文本) + "'");
```

### 文件操作

```cc
// 写入文件
写入文件("测试.txt", "这是测试内容");

// 读取文件
变量 内容 = 读取文件("测试.txt");
打印("文件内容: " + 内容);

// 追加内容
追加文件("测试.txt", "\n追加的内容");
```

### 数组操作

```cc
变量 数组 = [5, 3, 1, 4, 2];
打印("原始数组: " + 转字符串(数组));
打印("排序后: " + 转字符串(数组排序(数组)));
打印("反转后: " + 转字符串(数组反转(数组)));
```

## 🛠️ 开发工具

### REPL交互环境

```bash
$ ./cc_repl
CC_Language REPL v1.0
输入 .help 获取帮助
> 变量 x = 10
> 变量 y = 20
> 打印(x + y)
30
> .exit
```

### 调试器使用

```bash
# 启动调试器
./cc_debugger 程序文件.cc

# 调试命令
break 10      # 在第10行设置断点
step          # 单步执行
print x       # 查看变量x的值
continue      # 继续执行
```

### VSCode扩展

安装VSCode扩展以获得完整的开发体验：
- 语法高亮
- 代码补全
- 错误检查
- 调试支持

## 📁 项目结构

```
CC_Language/
├── src/                    # 源代码
│   ├── main.cpp           # 主程序入口
│   ├── cc_language.cpp    # 语言核心
│   ├── lexer.cpp          # 词法分析器
│   ├── parser.cpp         # 语法分析器
│   ├── ast.cpp            # 抽象语法树
│   ├── interpreter.cpp    # 解释器
│   ├── stdlib.cpp         # 标准库
│   ├── bytecode.cpp       # 字节码编译器
│   ├── bytecode_vm.cpp    # 字节码虚拟机
│   ├── jit_compiler.cpp   # JIT编译器
│   ├── debug.cpp          # 调试支持
│   └── repl.cpp           # REPL环境
├── tests/                  # 测试代码
├── tools/                  # 工具脚本
├── CMakeLists.txt         # 构建配置
├── README.md              # 本文档
├── CC_Language语法规范.md  # 完整语法规范
├── 标准库功能文档.md       # 标准库文档
├── 标准库示例.cc          # 标准库使用示例
├── 版本更新文档.md        # 版本历史
├── 完善和升级.md          # 开发路线图
├── hello_world.cc         # 简单入门示例
├── 结构体示例.cc          # 结构体功能示例
├── README.md              # 项目说明文档
├── CONTRIBUTING.md        # 贡献指南
└── LICENSE                # MIT许可证
```

## 🚀 性能特性

### 三层执行引擎

1. **解释器层**：AST直接解释执行，便于调试
2. **字节码层**：编译为中间字节码，性能提升3-5倍
3. **JIT层**：热点代码即时编译为机器码，性能提升10-20倍

### 优化技术

- **常量折叠**：编译时计算常量表达式
- **死代码消除**：移除不会执行的代码
- **内联优化**：小函数内联展开
- **循环优化**：循环不变代码外提

## 🤝 贡献指南

我们欢迎所有形式的贡献！请参阅以下指南：

### 报告问题
- 使用GitHub Issues报告bug或提出功能请求
- 提供详细的复现步骤和环境信息

### 提交代码
1. Fork本仓库
2. 创建特性分支 (`git checkout -b feature/AmazingFeature`)
3. 提交更改 (`git commit -m 'Add some AmazingFeature'`)
4. 推送到分支 (`git push origin feature/AmazingFeature`)
5. 开启Pull Request

### 开发规范
- 遵循现有的代码风格
- 添加适当的注释（使用中文）
- 为新功能编写测试用例
- 更新相关文档

## 📄 许可证

本项目采用MIT许可证 - 查看 [LICENSE](LICENSE) 文件了解详情。

## 📞 联系方式

- **作者**: ChenChao
- **GitHub**: [@ChenChao-HuaiAn](https://github.com/ChenChao-HuaiAn)
- **GitCode**: [@ChenChao_GitCode](https://gitcode.com/ChenChao_GitCode)
- **GitHub仓库**: https://github.com/ChenChao-HuaiAn/CC_Language
- **GitCode仓库**: https://gitcode.com/ChenChao_GitCode/CC_Language

## 🌟 致谢

感谢所有为CC_Language项目做出贡献的开发者！

---

## 🔄 多仓库同步

本项目同时在以下平台维护：

| 平台 | 地址 | 特点 |
|------|------|------|
| **GitHub** | https://github.com/ChenChao-HuaiAn/CC_Language | 国际社区，CI/CD集成 |
| **GitCode** | https://gitcode.com/ChenChao_GitCode/CC_Language | 国内镜像，访问速度快 |

### 同步状态
- ✅ 代码完全同步
- ✅ 文档完全同步  
- ✅ Issues和PR跨平台处理
- ✅ 定期双向同步

### 贡献指南
- 可以在任一平台提交Issue和Pull Request
- 代码变更会自动同步到另一个仓库
- 优先使用GitHub进行国际协作，GitCode进行国内协作

---

## 📊 项目状态

| 特性 | 状态 | 备注 |
|------|------|------|
| 基础语法 | ✅ 完成 | 支持所有中文关键字 |
| 类型系统 | ✅ 完成 | 整数、小数、字符串、布尔、数组 |
| 控制结构 | ✅ 完成 | 如果、否则、当、循环 |
| 函数系统 | ✅ 完成 | 支持递归和嵌套 |
| 标准库 | ✅ 完成 | 数学、字符串、文件、时间等 |
| 结构体 | ✅ 完成 | 支持成员和方法 |
| 多执行引擎 | ✅ 完成 | 解释器、字节码、JIT |
| 开发工具 | ✅ 完成 | REPL、调试器、语法高亮 |
| AOT编译 | 🔄 计划中 | 提前编译为本地代码 |
| 并发支持 | 🔄 计划中 | 多线程和异步编程 |
| 模块系统 | 🔄 计划中 | 导入/导出机制 |

## 🎯 未来规划

查看 [完善和升级.md](完善和升级.md) 了解详细的开发路线图，包括：

1. **低级编程能力**：指针、内存操作、内联汇编
2. **系统编程特性**：硬件访问、中断处理、特权操作
3. **操作系统开发**：微内核架构、进程管理、设备驱动
4. **性能优化**：AOT编译器、LLVM后端集成
5. **生态系统**：包管理器、IDE集成、社区建设

---

*最后更新: 2025年12月24日*
*版本: 1.0.1*
*更新说明: 添加GitHub仓库支持，更新多仓库同步信息*
