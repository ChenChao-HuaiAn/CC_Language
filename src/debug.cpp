// 版权声明
// 版权所有 (c) 2025 陈超
// 保留所有权利
//
// 本软件及其相关文档文件（以下简称"软件"）的版权归陈超所有。
// 陈超保留所有权利，除非明确授权，否则不得复制、修改、分发或使用本软件。

#include "debug.h"

namespace CC_Debug {
    // 初始化运行时调试标志为false（默认关闭）
    bool runtimeDebugEnabled = false;
    
    // 设置运行时调试标志
    void setDebugEnabled(bool enabled) {
        runtimeDebugEnabled = enabled;
    }
}
