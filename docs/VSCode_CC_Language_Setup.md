# VSCode CC Language 语法高亮设置

本文档说明如何设置VSCode以支持CC_Language语法高亮和代码补全。

## 已创建的文件

在`.vscode/`目录中，已创建以下文件：

1. **package.json** - 扩展清单文件
2. **cc-language.tmLanguage.json** - 语法定义文件
3. **language-configuration.json** - 语言配置（注释、括号等）
4. **cc-completion.js** - 代码补全提供器
5. **settings.json** - VSCode工作区设置

## 安装方法

### 方法1：使用安装脚本（推荐）

```bash
# 1. 确保VSCode已安装且'code'命令可用
# 2. 运行安装脚本
./install_vscode_extension.sh
```

### 方法2：手动安装

1. 将`.vscode/`目录复制到VSCode扩展目录：
   ```bash
   mkdir -p ~/.vscode/extensions/cc-language-support-1.0.0
   cp -r .vscode/* ~/.vscode/extensions/cc-language-support-1.0.0/
   ```

2. 重启VSCode

### 方法3：直接使用工作区设置

如果您只想在当前项目中启用CC语言支持：

1. 打开VSCode
2. 打开此项目文件夹
3. VSCode会自动加载`.vscode/settings.json`中的设置
4. 但语法高亮可能不会完全工作，因为扩展未全局安装

## 配置说明

### 文件关联
`.vscode/settings.json`中将`.cc`文件关联到`cc`语言：
```json
"files.associations": {
    "*.cc": "cc"
}
```

### 禁用C/C++扩展
为避免C/C++扩展对.cc文件报错：
```json
"C_Cpp.files.exclude": {
    "**/*.cc": true
}
```

## 功能特性

### 语法高亮
- 中文关键字（如果、否则、当、循环等）
- 数据类型（整数、小数、字符串、布尔等）
- 标准库函数（正弦、余弦、平方根等）
- 注释（单行//和多行/* */）
- 字符串和数字字面量

### 代码补全
- 关键字补全
- 类型补全
- 标准库函数补全
- 字面量补全

### 语言功能
- 自动括号配对
- 自动缩进
- 注释切换
- 单词定义（支持中文字符）

## 测试

已创建测试文件`test_syntax.cc`，包含CC语言的各种语法元素，可用于验证语法高亮是否正常工作。

## 故障排除

### 问题1：仍有C++错误提示
**解决方案**：
1. 禁用C/C++扩展：在扩展面板中禁用"C/C++"扩展
2. 或更新设置：确保`.vscode/settings.json`中的`C_Cpp.files.exclude`设置生效

### 问题2：语法高亮不工作
**解决方案**：
1. 重启VSCode
2. 检查扩展是否安装：在扩展面板中搜索"CC Language Support"
3. 确保文件扩展名为`.cc`

### 问题3：代码补全不工作
**解决方案**：
1. 确保cc-completion.js文件存在且无语法错误
2. 重启VSCode
3. 在.cc文件中按Ctrl+Space触发补全

## 自定义语法

如需修改语法高亮规则，编辑以下文件：

1. **cc-language.tmLanguage.json** - 语法规则定义
2. **cc-completion.js** - 代码补全项
3. **language-configuration.json** - 语言基础配置

## 支持的语法元素

完整列表请参考`CC_Language语法规范.md`文件。

## 更新日志

- **2025-12-24**: 初始版本创建
  - 完整的语法高亮定义
  - 代码补全支持
  - 标准库函数高亮
  - 安装脚本和文档

---

*如有问题，请参考CC_Language项目文档或联系开发者。*
