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
