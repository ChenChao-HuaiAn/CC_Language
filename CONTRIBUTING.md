# 贡献指南

感谢您对CC_Language项目的关注！我们欢迎所有形式的贡献，包括但不限于：

- 🐛 报告bug
- 💡 提出新功能建议
- 📝 改进文档
- 🔧 提交代码修复
- 🧪 编写测试用例
- 🌐 翻译文档

## 开发环境设置

### 1. 克隆仓库

```bash
# 使用GitHub仓库（推荐）
git clone https://github.com/ChenChao-HuaiAn/CC_Language.git
cd CC_Language

# 或使用GitCode仓库（国内访问更快）
# git clone https://gitcode.com/ChenChao_GitCode/CC_Language.git
# cd CC_Language
```

### 2. 配置开发环境

#### Windows
```bash
# 使用Visual Studio 2019或更高版本
# 安装CMake 3.10+
# 安装Git for Windows
```

#### Linux/macOS
```bash
# 安装编译工具链
sudo apt-get update  # Ubuntu/Debian
sudo apt-get install build-essential cmake git

# 或使用Homebrew (macOS)
brew install cmake git
```

### 3. 构建项目

```bash
mkdir build
cd build
cmake ..
make
```

### 4. 运行测试

```bash
# 运行单元测试
./cc_tests

# 运行示例程序
./CC_Language ../hello_world.cc
```

## 代码规范

### 命名约定

1. **文件命名**
   - C++源文件：`.cpp`
   - 头文件：`.h`
   - CC语言源文件：`.cc`
   - 文档文件：`.md`

2. **标识符命名**
   - 类名：`CamelCase`，如 `Lexer`, `Parser`
   - 函数名：`camelCase`，如 `parseExpression`
   - 变量名：`snake_case`，如 `token_stream`
   - 常量：`UPPER_SNAKE_CASE`，如 `MAX_TOKEN_LENGTH`

3. **中文命名**
   - 在CC语言标准库中，使用中文函数名
   - 保持一致性，如 `转大写`、`转小写`

### 代码风格

1. **缩进**
   - 使用4个空格，不要使用制表符

2. **大括号**
   - K&R风格：左大括号放在行尾
   ```cpp
   if (condition) {
       // code
   }
   ```

3. **注释**
   - 使用中文注释
   - 函数注释使用Doxygen风格
   ```cpp
   /**
    * @brief 解析表达式
    * @param tokens 令牌流
    * @return 解析后的AST节点
    */
   ```

4. **头文件保护**
   ```cpp
   #ifndef FILENAME_H
   #define FILENAME_H
   // 内容
   #endif // FILENAME_H
   ```

### 提交消息规范

使用约定式提交（Conventional Commits）：

```
<类型>[可选的作用域]: <描述>

[可选的正文]

[可选的脚注]
```

类型包括：
- `feat`: 新功能
- `fix`: 修复bug
- `docs`: 文档更新
- `style`: 代码格式调整
- `refactor`: 代码重构
- `test`: 测试相关
- `chore`: 构建过程或辅助工具的变动

示例：
```
feat(parser): 添加结构体解析支持

- 支持结构体定义语法
- 添加成员访问解析
- 更新相关测试用例

Closes #123
```

## 开发流程

### 1. 创建分支

```bash
# 从main分支创建特性分支
git checkout -b feature/your-feature-name

# 或修复bug分支
git checkout -b fix/issue-number-description
```

### 2. 开发与测试

1. 编写代码
2. 运行现有测试确保没有破坏
3. 为新功能添加测试用例
4. 更新相关文档

### 3. 提交代码

```bash
# 添加更改
git add .

# 提交（使用规范的提交消息）
git commit -m "feat: 添加新功能"

# 推送到远程仓库
git push origin feature/your-feature-name
```

### 4. 创建Pull Request

1. 在GitHub上创建Pull Request
2. 填写PR模板
3. 等待代码审查
4. 根据反馈进行修改

## 测试要求

### 单元测试

1. **测试文件位置**
   - 放在 `tests/` 目录下
   - 命名：`test_模块名.cpp`

2. **测试用例编写**
   ```cpp
   TEST_CASE("测试描述") {
       // 准备
       // 执行
       // 验证
   }
   ```

3. **覆盖率要求**
   - 新功能至少80%的代码覆盖率
   - 关键功能100%覆盖率

### 集成测试

1. **CC语言程序测试**
   - 创建 `.cc` 测试文件
   - 验证输出结果

2. **性能测试**
   - 基准测试对比
   - 内存使用测试

## 文档要求

### 1. 代码文档

- 所有公共API必须有文档注释
- 复杂算法需要详细说明
- 使用示例代码

### 2. 用户文档

- 更新README.md
- 添加使用示例
- 编写教程

### 3. 内部文档

- 架构设计文档
- 开发指南
- API参考

## 问题报告

### Bug报告模板

```
**描述**
清晰描述bug的现象

**复现步骤**
1. 
2. 
3. 

**期望行为**
描述期望的正确行为

**实际行为**
描述实际发生的错误行为

**环境信息**
- 操作系统：
- 编译器版本：
- CMake版本：
- 项目版本：

**附加信息**
日志、截图等
```

### 功能请求模板

```
**功能描述**
详细描述请求的功能

**使用场景**
说明在什么情况下需要这个功能

**建议的实现方案**
如果有，提供实现思路

**替代方案**
当前是否有替代方案

**附加信息**
相关参考资料等
```

## 审查流程

### 代码审查要点

1. **功能性**
   - 功能是否完整
   - 是否有边界情况处理
   - 性能是否可接受

2. **代码质量**
   - 是否符合代码规范
   - 是否有重复代码
   - 错误处理是否完善

3. **测试覆盖**
   - 是否有足够的测试
   - 测试是否通过
   - 边缘情况是否测试

4. **文档**
   - API文档是否更新
   - 用户文档是否更新
   - 注释是否清晰

### 审查流程

1. **初步审查**（24小时内）
   - 检查基本规范
   - 运行自动化测试

2. **详细审查**（48小时内）
   - 代码逻辑审查
   - 性能评估
   - 安全审查

3. **合并决策**
   - 至少需要1个核心成员批准
   - 重大更改需要2个核心成员批准

## 社区准则

### 行为准则

1. **尊重他人**
   - 保持友好和专业
   - 尊重不同观点

2. **建设性反馈**
   - 提供具体的改进建议
   - 关注代码而不是个人

3. **包容性**
   - 欢迎不同背景的贡献者
   - 使用包容性语言

### 沟通渠道

1. **GitHub Issues**
   - 技术讨论
   - Bug报告
   - 功能请求

2. **Pull Requests**
   - 代码审查
   - 功能实现讨论

3. **文档**
   - 使用指南
   - API参考

## 发布流程

### 版本号规范

使用语义化版本（SemVer）：
- `主版本.次版本.修订版本`
- 示例：`1.2.3`

### 发布检查清单

- [ ] 所有测试通过
- [ ] 文档更新完成
- [ ] 版本号更新
- [ ] 发布说明编写
- [ ] 二进制包构建
- [ ] 发布到GitHub Releases

## 获取帮助

### 常见问题

1. **编译错误**
   - 检查CMake版本
   - 检查编译器支持C++17
   - 查看构建日志

2. **运行错误**
   - 检查输入文件格式
   - 查看错误信息
   - 运行调试版本

3. **开发问题**
   - 查阅现有文档
   - 查看示例代码
   - 在Issues中搜索类似问题

### 联系维护者

- 通过GitHub Issues提问
- 提供详细的上下文信息
- 附上相关代码和错误信息

---

感谢您的贡献！您的每一份努力都让CC_Language变得更好。

*最后更新: 2025年12月24日*
