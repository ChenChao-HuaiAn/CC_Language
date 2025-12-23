# CC语言开发工具

本目录包含CC语言的辅助开发工具，包括语法高亮和代码补全功能。

## 工具列表

### 1. 语法高亮工具 (`syntax_highlighter.py`)

一个命令行语法高亮器，用于在终端中高亮显示CC语言源代码。

#### 功能特点：
- 支持所有CC语言关键字、类型和字面量的高亮
- 支持字符串、数字和注释的高亮
- 支持行号显示
- 彩色输出，易于阅读

#### 使用方法：
```bash
# 基本用法
python syntax_highlighter.py example.cc

# 不显示行号
python syntax_highlighter.py example.cc --no-line-numbers

# 查看帮助
python syntax_highlighter.py
```

#### 输出示例：
```
=== CC语言语法高亮: example.cc ===

  1 整数 主程序() {
  2     // 变量声明
  3     整数 数量 = 10;
  4     小数 价格 = 25.5;
  5     字符串 姓名 = "张三";
  ...
```

### 2. 代码补全工具 (`code_completer.py`)

一个交互式代码补全工具，提供CC语言的代码补全建议。

#### 功能特点：
- 交互式命令行界面
- 支持Tab键自动补全
- 上下文感知的补全建议
- 文件分析功能

#### 使用方法：
```bash
# 启动交互式模式
python code_completer.py
# 或
python code_completer.py interactive

# 分析文件并提供补全建议
python code_completer.py file example.cc
# 或
python code_completer.py example.cc
```

#### 交互式模式示例：
```
CC语言代码补全工具
输入CC语言代码，按Tab键补全，输入'exit'退出
==================================================
cc> 如<Tab>  # 按Tab键会自动补全为"如果"
cc> 如果 (条件) {
    可能的补全: 否则, 当, 循环, ...
```

### 3. VSCode扩展

一个完整的VSCode扩展，提供语法高亮和代码补全功能。

#### 文件结构：
```
.vscode/
├── cc-language.tmLanguage.json    # 语法定义
├── language-configuration.json    # 语言配置
├── cc-completion.js              # 代码补全提供器
└── package.json                  # 扩展清单
```

#### 安装方法：

**方法1：开发模式安装**
1. 将整个`.vscode`目录复制到你的工作区
2. 在VSCode中打开CC语言文件（扩展名为`.cc`）
3. VSCode会自动识别语法高亮

**方法2：打包安装**
1. 进入`.vscode`目录
2. 运行 `npm install`（如果需要）
3. 运行 `vsce package` 打包扩展
4. 在VSCode中安装生成的`.vsix`文件

#### 功能特点：
- 完整的语法高亮
- 代码片段补全
- 括号自动配对
- 智能缩进
- 注释高亮

## 快速开始

### 对于终端用户：
```bash
# 克隆项目
git clone <repository-url>
cd CC_Language

# 使用语法高亮工具
python tools/syntax_highlighter.py example.cc

# 使用代码补全工具
python tools/code_completer.py
```

### 对于VSCode用户：
1. 将`.vscode`目录复制到你的项目根目录
2. 在VSCode中打开CC语言文件（`.cc`扩展名）
3. 享受语法高亮和代码补全功能

## 支持的CC语言特性

### 关键字高亮：
- 控制流：`如果`、`否则`、`当`、`循环`、`中断`、`继续`、`返回`
- 声明：`函数`、`变量`
- 操作符：`与`、`且`、`或`、`非`
- 其他：`打印`、`输出`、`长度`、`主程序`

### 类型高亮：
- `整数`、`小数`、`字符串`、`布尔`、`数组`、`列表`

### 字面量高亮：
- `真`、`假`、`空`

### 其他高亮：
- 字符串：`"Hello World"`
- 数字：`123`、`3.14`
- 注释：`// 单行注释`、`/* 多行注释 */`
- 运算符：`+`、`-`、`*`、`/`、`=`、`==`、`!=`等

## 自定义配置

### 修改语法高亮颜色：
编辑 `syntax_highlighter.py` 中的 `Colors` 类和颜色映射。

### 添加新的关键字：
1. 在 `syntax_highlighter.py` 中添加关键字到相应的字典
2. 在 `code_completer.py` 中添加关键字到相应的列表
3. 在 `.vscode/cc-language.tmLanguage.json` 中添加相应的模式

### 扩展代码补全：
编辑 `.vscode/cc-completion.js` 添加更多的补全项。

## 故障排除

### 问题：VSCode没有识别语法高亮
**解决方案：**
1. 确保文件扩展名为`.cc`
2. 重启VSCode
3. 检查`.vscode`目录是否在项目根目录

### 问题：终端中颜色不显示
**解决方案：**
1. 确保终端支持ANSI颜色代码
2. 在Windows上，使用支持颜色的终端（如Windows Terminal）
3. 检查Python版本（需要Python 3.x）

### 问题：代码补全不工作
**解决方案：**
1. 确保安装了`readline`模块（Linux/macOS自带，Windows可能需要额外安装）
2. 检查Python版本
3. 尝试在交互式模式下手动输入

## 贡献指南

欢迎贡献代码和改进建议！

1. Fork项目
2. 创建功能分支
3. 提交更改
4. 创建Pull Request

## 许可证

本项目采用与CC语言相同的许可证。

## 联系方式

如有问题或建议，请通过项目仓库提交Issue。

---
*最后更新：2025年12月24日*
