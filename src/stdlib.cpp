// 版权声明
// 版权所有 (c) 2025 陈超
// 保留所有权利
//
// 本软件及其相关文档文件（以下简称"软件"）的版权归陈超所有。
// 陈超保留所有权利，除非明确授权，否则不得复制、修改、分发或使用本软件。

#include "stdlib.h"
#include "interpreter.h"
#include "cc_exception.h"
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <chrono>
#include <thread>
#include <iomanip>
#include <iostream>

using namespace CC_Exception;

// 初始化标准库
void StandardLibrary::initialize(Interpreter* interpreter) {
    // 注册数学函数
    registerBuiltinFunction(interpreter, "正弦", math_sin, "小数", {{"角度", "小数"}});
    registerBuiltinFunction(interpreter, "余弦", math_cos, "小数", {{"角度", "小数"}});
    registerBuiltinFunction(interpreter, "正切", math_tan, "小数", {{"角度", "小数"}});
    registerBuiltinFunction(interpreter, "反正弦", math_asin, "小数", {{"值", "小数"}});
    registerBuiltinFunction(interpreter, "反余弦", math_acos, "小数", {{"值", "小数"}});
    registerBuiltinFunction(interpreter, "反正切", math_atan, "小数", {{"值", "小数"}});
    registerBuiltinFunction(interpreter, "平方根", math_sqrt, "小数", {{"值", "小数"}});
    registerBuiltinFunction(interpreter, "幂", math_pow, "小数", {{"底数", "小数"}, {"指数", "小数"}});
    registerBuiltinFunction(interpreter, "绝对值", math_abs, "小数", {{"值", "小数"}});
    registerBuiltinFunction(interpreter, "向下取整", math_floor, "小数", {{"值", "小数"}});
    registerBuiltinFunction(interpreter, "向上取整", math_ceil, "小数", {{"值", "小数"}});
    registerBuiltinFunction(interpreter, "四舍五入", math_round, "小数", {{"值", "小数"}});
    registerBuiltinFunction(interpreter, "自然对数", math_log, "小数", {{"值", "小数"}});
    registerBuiltinFunction(interpreter, "常用对数", math_log10, "小数", {{"值", "小数"}});
    registerBuiltinFunction(interpreter, "指数", math_exp, "小数", {{"值", "小数"}});
    registerBuiltinFunction(interpreter, "圆周率", math_pi, "小数", {});
    registerBuiltinFunction(interpreter, "自然常数", math_e, "小数", {});
    registerBuiltinFunction(interpreter, "随机数", math_random, "小数", {});
    
    // 注册字符串函数
    registerBuiltinFunction(interpreter, "字符串长度", str_length, "整数", {{"字符串", "字符串"}});
    registerBuiltinFunction(interpreter, "转大写", str_upper, "字符串", {{"字符串", "字符串"}});
    registerBuiltinFunction(interpreter, "转小写", str_lower, "字符串", {{"字符串", "字符串"}});
    registerBuiltinFunction(interpreter, "子字符串", str_substring, "字符串", {{"字符串", "字符串"}, {"开始", "整数"}, {"长度", "整数"}});
    registerBuiltinFunction(interpreter, "查找", str_find, "整数", {{"字符串", "字符串"}, {"子串", "字符串"}});
    registerBuiltinFunction(interpreter, "替换", str_replace, "字符串", {{"字符串", "字符串"}, {"旧子串", "字符串"}, {"新子串", "字符串"}});
    registerBuiltinFunction(interpreter, "分割", str_split, "数组", {{"字符串", "字符串"}, {"分隔符", "字符串"}});
    registerBuiltinFunction(interpreter, "连接", str_join, "字符串", {{"数组", "数组"}, {"分隔符", "字符串"}});
    registerBuiltinFunction(interpreter, "修剪", str_trim, "字符串", {{"字符串", "字符串"}});
    registerBuiltinFunction(interpreter, "以...开始", str_startsWith, "布尔", {{"字符串", "字符串"}, {"前缀", "字符串"}});
    registerBuiltinFunction(interpreter, "以...结束", str_endsWith, "布尔", {{"字符串", "字符串"}, {"后缀", "字符串"}});
    registerBuiltinFunction(interpreter, "包含", str_contains, "布尔", {{"字符串", "字符串"}, {"子串", "字符串"}});
    registerBuiltinFunction(interpreter, "反转", str_reverse, "字符串", {{"字符串", "字符串"}});
    registerBuiltinFunction(interpreter, "格式化", str_format, "字符串", {{"格式", "字符串"}, {"参数", "数组"}});
    
    // 注册输入输出函数
    registerBuiltinFunction(interpreter, "读取文件", io_readFile, "字符串", {{"文件名", "字符串"}});
    registerBuiltinFunction(interpreter, "写入文件", io_writeFile, "空", {{"文件名", "字符串"}, {"内容", "字符串"}});
    registerBuiltinFunction(interpreter, "追加文件", io_appendFile, "空", {{"文件名", "字符串"}, {"内容", "字符串"}});
    registerBuiltinFunction(interpreter, "读取行", io_readLine, "字符串", {});
    registerBuiltinFunction(interpreter, "打印", io_print, "空", {{"内容", "字符串"}});
    registerBuiltinFunction(interpreter, "打印行", io_println, "空", {{"内容", "字符串"}});
    
    // 注册时间日期函数
    registerBuiltinFunction(interpreter, "现在", time_now, "字符串", {});
    registerBuiltinFunction(interpreter, "年", time_year, "整数", {});
    registerBuiltinFunction(interpreter, "月", time_month, "整数", {});
    registerBuiltinFunction(interpreter, "日", time_day, "整数", {});
    registerBuiltinFunction(interpreter, "时", time_hour, "整数", {});
    registerBuiltinFunction(interpreter, "分", time_minute, "整数", {});
    registerBuiltinFunction(interpreter, "秒", time_second, "整数", {});
    registerBuiltinFunction(interpreter, "毫秒", time_millisecond, "整数", {});
    registerBuiltinFunction(interpreter, "格式化时间", time_format, "字符串", {{"格式", "字符串"}});
    registerBuiltinFunction(interpreter, "休眠", time_sleep, "空", {{"毫秒", "整数"}});
    
    // 注册数组函数
    registerBuiltinFunction(interpreter, "数组长度", array_length, "整数", {{"数组", "数组"}});
    registerBuiltinFunction(interpreter, "数组添加", array_push, "空", {{"数组", "数组"}, {"值", "推断"}});
    registerBuiltinFunction(interpreter, "数组移除末尾", array_pop, "推断", {{"数组", "数组"}});
    registerBuiltinFunction(interpreter, "数组移除开头", array_shift, "推断", {{"数组", "数组"}});
    registerBuiltinFunction(interpreter, "数组添加开头", array_unshift, "空", {{"数组", "数组"}, {"值", "推断"}});
    registerBuiltinFunction(interpreter, "数组切片", array_slice, "数组", {{"数组", "数组"}, {"开始", "整数"}, {"结束", "整数"}});
    registerBuiltinFunction(interpreter, "数组连接", array_concat, "数组", {{"数组1", "数组"}, {"数组2", "数组"}});
    registerBuiltinFunction(interpreter, "数组反转", array_reverse, "数组", {{"数组", "数组"}});
    registerBuiltinFunction(interpreter, "数组排序", array_sort, "数组", {{"数组", "数组"}});
    registerBuiltinFunction(interpreter, "数组映射", array_map, "数组", {{"数组", "数组"}, {"函数名", "字符串"}});
    registerBuiltinFunction(interpreter, "数组过滤", array_filter, "数组", {{"数组", "数组"}, {"函数名", "字符串"}});
    registerBuiltinFunction(interpreter, "数组归约", array_reduce, "推断", {{"数组", "数组"}, {"函数名", "字符串"}, {"初始值", "推断"}});
    
    // 注册类型转换函数
    registerBuiltinFunction(interpreter, "转数值", type_toNumber, "小数", {{"值", "推断"}});
    registerBuiltinFunction(interpreter, "转字符串", type_toString, "字符串", {{"值", "推断"}});
    registerBuiltinFunction(interpreter, "转布尔", type_toBool, "布尔", {{"值", "推断"}});
    registerBuiltinFunction(interpreter, "是数值", type_isNumber, "布尔", {{"值", "推断"}});
    registerBuiltinFunction(interpreter, "是字符串", type_isString, "布尔", {{"值", "推断"}});
    registerBuiltinFunction(interpreter, "是布尔", type_isBool, "布尔", {{"值", "推断"}});
    registerBuiltinFunction(interpreter, "是数组", type_isArray, "布尔", {{"值", "推断"}});
}

// 注册内置函数
void StandardLibrary::registerBuiltinFunction(Interpreter* interpreter, 
                                             const std::string& name, 
                                             BuiltinFunction func,
                                             const std::string& returnType,
                                             const std::vector<std::pair<std::string, std::string>>& params) {
    interpreter->registerBuiltinFunction(name, func, returnType, params);
}

// ==================== 数学函数实现 ====================

VariableValue StandardLibrary::math_sin(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("正弦函数需要1个参数");
    double angle = args[0].tryGetNumber();
    return VariableValue(std::sin(angle));
}

VariableValue StandardLibrary::math_cos(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("余弦函数需要1个参数");
    double angle = args[0].tryGetNumber();
    return VariableValue(std::cos(angle));
}

VariableValue StandardLibrary::math_tan(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("正切函数需要1个参数");
    double angle = args[0].tryGetNumber();
    return VariableValue(std::tan(angle));
}

VariableValue StandardLibrary::math_asin(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("反正弦函数需要1个参数");
    double value = args[0].tryGetNumber();
    if (value < -1.0 || value > 1.0) throw RuntimeError("反正弦函数的参数必须在-1到1之间");
    return VariableValue(std::asin(value));
}

VariableValue StandardLibrary::math_acos(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("反余弦函数需要1个参数");
    double value = args[0].tryGetNumber();
    if (value < -1.0 || value > 1.0) throw RuntimeError("反余弦函数的参数必须在-1到1之间");
    return VariableValue(std::acos(value));
}

VariableValue StandardLibrary::math_atan(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("反正切函数需要1个参数");
    double value = args[0].tryGetNumber();
    return VariableValue(std::atan(value));
}

VariableValue StandardLibrary::math_sqrt(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("平方根函数需要1个参数");
    double value = args[0].tryGetNumber();
    if (value < 0) throw RuntimeError("平方根函数的参数不能为负数");
    return VariableValue(std::sqrt(value));
}

VariableValue StandardLibrary::math_pow(const std::vector<VariableValue>& args) {
    if (args.size() != 2) throw RuntimeError("幂函数需要2个参数");
    double base = args[0].tryGetNumber();
    double exponent = args[1].tryGetNumber();
    return VariableValue(std::pow(base, exponent));
}

VariableValue StandardLibrary::math_abs(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("绝对值函数需要1个参数");
    double value = args[0].tryGetNumber();
    return VariableValue(std::abs(value));
}

VariableValue StandardLibrary::math_floor(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("向下取整函数需要1个参数");
    double value = args[0].tryGetNumber();
    return VariableValue(std::floor(value));
}

VariableValue StandardLibrary::math_ceil(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("向上取整函数需要1个参数");
    double value = args[0].tryGetNumber();
    return VariableValue(std::ceil(value));
}

VariableValue StandardLibrary::math_round(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("四舍五入函数需要1个参数");
    double value = args[0].tryGetNumber();
    return VariableValue(std::round(value));
}

VariableValue StandardLibrary::math_log(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("自然对数函数需要1个参数");
    double value = args[0].tryGetNumber();
    if (value <= 0) throw RuntimeError("自然对数函数的参数必须大于0");
    return VariableValue(std::log(value));
}

VariableValue StandardLibrary::math_log10(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("常用对数函数需要1个参数");
    double value = args[0].tryGetNumber();
    if (value <= 0) throw RuntimeError("常用对数函数的参数必须大于0");
    return VariableValue(std::log10(value));
}

VariableValue StandardLibrary::math_exp(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("指数函数需要1个参数");
    double value = args[0].tryGetNumber();
    return VariableValue(std::exp(value));
}

VariableValue StandardLibrary::math_pi(const std::vector<VariableValue>& args) {
    if (!args.empty()) throw RuntimeError("圆周率函数不需要参数");
    return VariableValue(3.14159265358979323846);
}

VariableValue StandardLibrary::math_e(const std::vector<VariableValue>& args) {
    if (!args.empty()) throw RuntimeError("自然常数函数不需要参数");
    return VariableValue(2.71828182845904523536);
}

VariableValue StandardLibrary::math_random(const std::vector<VariableValue>& args) {
    if (!args.empty()) throw RuntimeError("随机数函数不需要参数");
    static bool seeded = false;
    if (!seeded) {
        std::srand(static_cast<unsigned int>(std::time(nullptr)));
        seeded = true;
    }
    return VariableValue(static_cast<double>(std::rand()) / RAND_MAX);
}

// ==================== 字符串函数实现 ====================

VariableValue StandardLibrary::str_length(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("字符串长度函数需要1个参数");
    std::string str = args[0].tryGetString();
    return VariableValue(static_cast<double>(str.length()));
}

VariableValue StandardLibrary::str_upper(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("转大写函数需要1个参数");
    std::string str = args[0].tryGetString();
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), ::toupper);
    return VariableValue(result);
}

VariableValue StandardLibrary::str_lower(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("转小写函数需要1个参数");
    std::string str = args[0].tryGetString();
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), ::tolower);
    return VariableValue(result);
}

VariableValue StandardLibrary::str_substring(const std::vector<VariableValue>& args) {
    if (args.size() != 3) throw RuntimeError("子字符串函数需要3个参数");
    std::string str = args[0].tryGetString();
    double start = args[1].tryGetNumber();
    double length = args[2].tryGetNumber();
    
    if (start < 0 || start >= str.length()) throw RuntimeError("开始位置超出范围");
    if (length < 0) throw RuntimeError("长度不能为负数");
    
    size_t startIdx = static_cast<size_t>(start);
    size_t len = static_cast<size_t>(length);
    if (startIdx + len > str.length()) len = str.length() - startIdx;
    
    return VariableValue(str.substr(startIdx, len));
}

VariableValue StandardLibrary::str_find(const std::vector<VariableValue>& args) {
    if (args.size() != 2) throw RuntimeError("查找函数需要2个参数");
    std::string str = args[0].tryGetString();
    std::string substr = args[1].tryGetString();
    
    size_t pos = str.find(substr);
    if (pos == std::string::npos) {
        return VariableValue(-1.0);
    }
    return VariableValue(static_cast<double>(pos));
}

VariableValue StandardLibrary::str_replace(const std::vector<VariableValue>& args) {
    if (args.size() != 3) throw RuntimeError("替换函数需要3个参数");
    std::string str = args[0].tryGetString();
    std::string oldStr = args[1].tryGetString();
    std::string newStr = args[2].tryGetString();
    
    if (oldStr.empty()) return VariableValue(str);
    
    std::string result = str;
    size_t pos = 0;
    while ((pos = result.find(oldStr, pos)) != std::string::npos) {
        result.replace(pos, oldStr.length(), newStr);
        pos += newStr.length();
    }
    return VariableValue(result);
}

VariableValue StandardLibrary::str_split(const std::vector<VariableValue>& args) {
    if (args.size() != 2) throw RuntimeError("分割函数需要2个参数");
    std::string str = args[0].tryGetString();
    std::string delimiter = args[1].tryGetString();
    
    std::vector<VariableValue> result;
    if (delimiter.empty()) {
        // 按字符分割
        for (char c : str) {
            result.push_back(VariableValue(std::string(1, c)));
        }
    } else {
        // 按分隔符分割
        size_t start = 0;
        size_t end = str.find(delimiter);
        while (end != std::string::npos) {
            result.push_back(VariableValue(str.substr(start, end - start)));
            start = end + delimiter.length();
            end = str.find(delimiter, start);
        }
        result.push_back(VariableValue(str.substr(start)));
    }
    return VariableValue(result);
}

VariableValue StandardLibrary::str_join(const std::vector<VariableValue>& args) {
    if (args.size() != 2) throw RuntimeError("连接函数需要2个参数");
    std::vector<VariableValue> arr = args[0].tryGetArray();
    std::string delimiter = args[1].tryGetString();
    
    std::string result;
    for (size_t i = 0; i < arr.size(); i++) {
        result += arr[i].tryGetString();
        if (i < arr.size() - 1) {
            result += delimiter;
        }
    }
    return VariableValue(result);
}

VariableValue StandardLibrary::str_trim(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("修剪函数需要1个参数");
    std::string str = args[0].tryGetString();
    
    // 去除前导空白
    size_t start = str.find_first_not_of(" \t\n\r\f\v");
    if (start == std::string::npos) {
        return VariableValue(""); // 全是空白字符
    }
    
    // 去除尾部空白
    size_t end = str.find_last_not_of(" \t\n\r\f\v");
    return VariableValue(str.substr(start, end - start + 1));
}

VariableValue StandardLibrary::str_startsWith(const std::vector<VariableValue>& args) {
    if (args.size() != 2) throw RuntimeError("以...开始函数需要2个参数");
    std::string str = args[0].tryGetString();
    std::string prefix = args[1].tryGetString();
    
    if (str.length() < prefix.length()) return VariableValue(false);
    return VariableValue(str.compare(0, prefix.length(), prefix) == 0);
}

VariableValue StandardLibrary::str_endsWith(const std::vector<VariableValue>& args) {
    if (args.size() != 2) throw RuntimeError("以...结束函数需要2个参数");
    std::string str = args[0].tryGetString();
    std::string suffix = args[1].tryGetString();
    
    if (str.length() < suffix.length()) return VariableValue(false);
    return VariableValue(str.compare(str.length() - suffix.length(), suffix.length(), suffix) == 0);
}

VariableValue StandardLibrary::str_contains(const std::vector<VariableValue>& args) {
    if (args.size() != 2) throw RuntimeError("包含函数需要2个参数");
    std::string str = args[0].tryGetString();
    std::string substr = args[1].tryGetString();
    
    return VariableValue(str.find(substr) != std::string::npos);
}

VariableValue StandardLibrary::str_reverse(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("反转函数需要1个参数");
    std::string str = args[0].tryGetString();
    std::string result = str;
    std::reverse(result.begin(), result.end());
    return VariableValue(result);
}

VariableValue StandardLibrary::str_format(const std::vector<VariableValue>& args) {
    if (args.size() != 2) throw RuntimeError("格式化函数需要2个参数");
    std::string formatStr = args[0].tryGetString();
    std::vector<VariableValue> formatArgs = args[1].tryGetArray();
    
    std::string result;
    size_t argIndex = 0;
    
    for (size_t i = 0; i < formatStr.length(); i++) {
        if (formatStr[i] == '{' && i + 1 < formatStr.length() && formatStr[i + 1] == '}') {
            // 找到占位符 {}
            if (argIndex < formatArgs.size()) {
                result += formatArgs[argIndex].tryGetString();
                argIndex++;
            } else {
                result += "{}"; // 没有足够的参数，保留占位符
            }
            i++; // 跳过 '}'
        } else {
            result += formatStr[i];
        }
    }
    return VariableValue(result);
}

// ==================== 输入输出函数实现 ====================

VariableValue StandardLibrary::io_readFile(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("读取文件函数需要1个参数");
    std::string filename = args[0].tryGetString();
    
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw RuntimeError("无法打开文件: " + filename);
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    return VariableValue(buffer.str());
}

VariableValue StandardLibrary::io_writeFile(const std::vector<VariableValue>& args) {
    if (args.size() != 2) throw RuntimeError("写入文件函数需要2个参数");
    std::string filename = args[0].tryGetString();
    std::string content = args[1].tryGetString();
    
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw RuntimeError("无法创建文件: " + filename);
    }
    
    file << content;
    file.close();
    return VariableValue(); // 返回空值
}

VariableValue StandardLibrary::io_appendFile(const std::vector<VariableValue>& args) {
    if (args.size() != 2) throw RuntimeError("追加文件函数需要2个参数");
    std::string filename = args[0].tryGetString();
    std::string content = args[1].tryGetString();
    
    std::ofstream file(filename, std::ios::app);
    if (!file.is_open()) {
        throw RuntimeError("无法打开文件: " + filename);
    }
    
    file << content;
    file.close();
    return VariableValue(); // 返回空值
}

VariableValue StandardLibrary::io_readLine(const std::vector<VariableValue>& args) {
    if (!args.empty()) throw RuntimeError("读取行函数不需要参数");
    
    std::string line;
    if (std::getline(std::cin, line)) {
        return VariableValue(line);
    }
    return VariableValue(""); // 读取失败返回空字符串
}

VariableValue StandardLibrary::io_print(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("打印函数需要1个参数");
    std::string content = args[0].tryGetString();
    
    std::cout << content;
    std::cout.flush();
    return VariableValue(); // 返回空值
}

VariableValue StandardLibrary::io_println(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("打印行函数需要1个参数");
    std::string content = args[0].tryGetString();
    
    std::cout << content << std::endl;
    return VariableValue(); // 返回空值
}

// ==================== 时间日期函数实现 ====================

VariableValue StandardLibrary::time_now(const std::vector<VariableValue>& args) {
    if (!args.empty()) throw RuntimeError("现在函数不需要参数");
    
    auto now = std::chrono::system_clock::now();
    std::time_t now_time = std::chrono::system_clock::to_time_t(now);
    std::tm* local_time = std::localtime(&now_time);
    
    std::stringstream ss;
    ss << std::put_time(local_time, "%Y-%m-%d %H:%M:%S");
    return VariableValue(ss.str());
}

VariableValue StandardLibrary::time_year(const std::vector<VariableValue>& args) {
    if (!args.empty()) throw RuntimeError("年函数不需要参数");
    
    auto now = std::chrono::system_clock::now();
    std::time_t now_time = std::chrono::system_clock::to_time_t(now);
    std::tm* local_time = std::localtime(&now_time);
    
    return VariableValue(static_cast<double>(local_time->tm_year + 1900));
}

VariableValue StandardLibrary::time_month(const std::vector<VariableValue>& args) {
    if (!args.empty()) throw RuntimeError("月函数不需要参数");
    
    auto now = std::chrono::system_clock::now();
    std::time_t now_time = std::chrono::system_clock::to_time_t(now);
    std::tm* local_time = std::localtime(&now_time);
    
    return VariableValue(static_cast<double>(local_time->tm_mon + 1));
}

VariableValue StandardLibrary::time_day(const std::vector<VariableValue>& args) {
    if (!args.empty()) throw RuntimeError("日函数不需要参数");
    
    auto now = std::chrono::system_clock::now();
    std::time_t now_time = std::chrono::system_clock::to_time_t(now);
    std::tm* local_time = std::localtime(&now_time);
    
    return VariableValue(static_cast<double>(local_time->tm_mday));
}

VariableValue StandardLibrary::time_hour(const std::vector<VariableValue>& args) {
    if (!args.empty()) throw RuntimeError("时函数不需要参数");
    
    auto now = std::chrono::system_clock::now();
    std::time_t now_time = std::chrono::system_clock::to_time_t(now);
    std::tm* local_time = std::localtime(&now_time);
    
    return VariableValue(static_cast<double>(local_time->tm_hour));
}

VariableValue StandardLibrary::time_minute(const std::vector<VariableValue>& args) {
    if (!args.empty()) throw RuntimeError("分函数不需要参数");
    
    auto now = std::chrono::system_clock::now();
    std::time_t now_time = std::chrono::system_clock::to_time_t(now);
    std::tm* local_time = std::localtime(&now_time);
    
    return VariableValue(static_cast<double>(local_time->tm_min));
}

VariableValue StandardLibrary::time_second(const std::vector<VariableValue>& args) {
    if (!args.empty()) throw RuntimeError("秒函数不需要参数");
    
    auto now = std::chrono::system_clock::now();
    std::time_t now_time = std::chrono::system_clock::to_time_t(now);
    std::tm* local_time = std::localtime(&now_time);
    
    return VariableValue(static_cast<double>(local_time->tm_sec));
}

VariableValue StandardLibrary::time_millisecond(const std::vector<VariableValue>& args) {
    if (!args.empty()) throw RuntimeError("毫秒函数不需要参数");
    
    auto now = std::chrono::system_clock::now();
    auto duration = now.time_since_epoch();
    auto millis = std::chrono::duration_cast<std::chrono::milliseconds>(duration).count() % 1000;
    
    return VariableValue(static_cast<double>(millis));
}

VariableValue StandardLibrary::time_format(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("格式化时间函数需要1个参数");
    std::string formatStr = args[0].tryGetString();
    
    auto now = std::chrono::system_clock::now();
    std::time_t now_time = std::chrono::system_clock::to_time_t(now);
    std::tm* local_time = std::localtime(&now_time);
    
    std::stringstream ss;
    ss << std::put_time(local_time, formatStr.c_str());
    return VariableValue(ss.str());
}

VariableValue StandardLibrary::time_sleep(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("休眠函数需要1个参数");
    double milliseconds = args[0].tryGetNumber();
    
    if (milliseconds < 0) throw RuntimeError("休眠时间不能为负数");
    
    std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<long long>(milliseconds)));
    return VariableValue(); // 返回空值
}

// ==================== 数组函数实现 ====================

VariableValue StandardLibrary::array_length(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("数组长度函数需要1个参数");
    std::vector<VariableValue> arr = args[0].tryGetArray();
    return VariableValue(static_cast<double>(arr.size()));
}

VariableValue StandardLibrary::array_push(const std::vector<VariableValue>& args) {
    if (args.size() != 2) throw RuntimeError("数组添加函数需要2个参数");
    
    // 注意：这里需要修改数组本身，但VariableValue是不可变的
    // 在实际实现中，需要更复杂的内存管理
    // 这里简化实现，返回新数组
    std::vector<VariableValue> arr = args[0].tryGetArray();
    arr.push_back(args[1]);
    return VariableValue(); // 返回空值，实际实现中需要修改原数组
}

VariableValue StandardLibrary::array_pop(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("数组移除末尾函数需要1个参数");
    std::vector<VariableValue> arr = args[0].tryGetArray();
    
    if (arr.empty()) {
        return VariableValue(); // 返回未定义值
    }
    
    VariableValue last = arr.back();
    // 实际实现中需要修改原数组
    return last;
}

VariableValue StandardLibrary::array_shift(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("数组移除开头函数需要1个参数");
    std::vector<VariableValue> arr = args[0].tryGetArray();
    
    if (arr.empty()) {
        return VariableValue(); // 返回未定义值
    }
    
    VariableValue first = arr.front();
    // 实际实现中需要修改原数组
    return first;
}

VariableValue StandardLibrary::array_unshift(const std::vector<VariableValue>& args) {
    if (args.size() != 2) throw RuntimeError("数组添加开头函数需要2个参数");
    
    std::vector<VariableValue> arr = args[0].tryGetArray();
    // 实际实现中需要在开头插入元素
    return VariableValue(); // 返回空值
}

VariableValue StandardLibrary::array_slice(const std::vector<VariableValue>& args) {
    if (args.size() != 3) throw RuntimeError("数组切片函数需要3个参数");
    std::vector<VariableValue> arr = args[0].tryGetArray();
    double start = args[1].tryGetNumber();
    double end = args[2].tryGetNumber();
    
    if (start < 0 || start >= arr.size()) throw RuntimeError("开始位置超出范围");
    if (end < start || end > arr.size()) throw RuntimeError("结束位置超出范围");
    
    size_t startIdx = static_cast<size_t>(start);
    size_t endIdx = static_cast<size_t>(end);
    
    std::vector<VariableValue> result;
    for (size_t i = startIdx; i < endIdx; i++) {
        result.push_back(arr[i]);
    }
    return VariableValue(result);
}

VariableValue StandardLibrary::array_concat(const std::vector<VariableValue>& args) {
    if (args.size() != 2) throw RuntimeError("数组连接函数需要2个参数");
    std::vector<VariableValue> arr1 = args[0].tryGetArray();
    std::vector<VariableValue> arr2 = args[1].tryGetArray();
    
    std::vector<VariableValue> result = arr1;
    result.insert(result.end(), arr2.begin(), arr2.end());
    return VariableValue(result);
}

VariableValue StandardLibrary::array_reverse(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("数组反转函数需要1个参数");
    std::vector<VariableValue> arr = args[0].tryGetArray();
    
    std::vector<VariableValue> result = arr;
    std::reverse(result.begin(), result.end());
    return VariableValue(result);
}

VariableValue StandardLibrary::array_sort(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("数组排序函数需要1个参数");
    std::vector<VariableValue> arr = args[0].tryGetArray();
    
    std::vector<VariableValue> result = arr;
    std::sort(result.begin(), result.end(), [](const VariableValue& a, const VariableValue& b) {
        return a.toString() < b.toString();
    });
    return VariableValue(result);
}

VariableValue StandardLibrary::array_map(const std::vector<VariableValue>& args) {
    if (args.size() != 2) throw RuntimeError("数组映射函数需要2个参数");
    std::vector<VariableValue> arr = args[0].tryGetArray();
    std::string funcName = args[1].tryGetString();
    
    // 注意：这里简化实现，实际需要调用用户定义的函数
    // 这里只返回原数组
    return VariableValue(arr);
}

VariableValue StandardLibrary::array_filter(const std::vector<VariableValue>& args) {
    if (args.size() != 2) throw RuntimeError("数组过滤函数需要2个参数");
    std::vector<VariableValue> arr = args[0].tryGetArray();
    std::string funcName = args[1].tryGetString();
    
    // 注意：这里简化实现，实际需要调用用户定义的函数
    // 这里只返回原数组
    return VariableValue(arr);
}

VariableValue StandardLibrary::array_reduce(const std::vector<VariableValue>& args) {
    if (args.size() != 3) throw RuntimeError("数组归约函数需要3个参数");
    std::vector<VariableValue> arr = args[0].tryGetArray();
    std::string funcName = args[1].tryGetString();
    VariableValue initialValue = args[2];
    
    // 注意：这里简化实现，实际需要调用用户定义的函数
    // 这里只返回初始值
    return initialValue;
}

// ==================== 类型转换函数实现 ====================

VariableValue StandardLibrary::type_toNumber(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("转数值函数需要1个参数");
    return args[0].convertToNumber();
}

VariableValue StandardLibrary::type_toString(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("转字符串函数需要1个参数");
    return args[0].convertToString();
}

VariableValue StandardLibrary::type_toBool(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("转布尔函数需要1个参数");
    return args[0].convertToBool();
}

VariableValue StandardLibrary::type_isNumber(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("是数值函数需要1个参数");
    return VariableValue(args[0].isNumber());
}

VariableValue StandardLibrary::type_isString(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("是字符串函数需要1个参数");
    return VariableValue(args[0].isString());
}

VariableValue StandardLibrary::type_isBool(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("是布尔函数需要1个参数");
    return VariableValue(args[0].isBool());
}

VariableValue StandardLibrary::type_isArray(const std::vector<VariableValue>& args) {
    if (args.size() != 1) throw RuntimeError("是数组函数需要1个参数");
    return VariableValue(args[0].isArray());
}
