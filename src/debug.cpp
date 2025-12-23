#include "debug.h"

namespace CC_Debug {
    // 初始化运行时调试标志为false（默认关闭）
    bool runtimeDebugEnabled = false;
    
    // 设置运行时调试标志
    void setDebugEnabled(bool enabled) {
        runtimeDebugEnabled = enabled;
    }
}
