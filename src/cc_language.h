// 版权声明
// 版权所有 (c) 2025 陈超
// 保留所有权利
//
// 本软件及其相关文档文件（以下简称"软件"）的版权归陈超所有。
// 陈超保留所有权利，除非明确授权，否则不得复制、修改、分发或使用本软件。

#ifndef CC_LANGUAGE_H
#define CC_LANGUAGE_H

#include <string>

// CC_Language 主类
class CC_Language {
public:
    // 运行CC语言程序
    static void run(const std::string& sourceCode, bool useBytecode = false);
};

#endif // CC_LANGUAGE_H
