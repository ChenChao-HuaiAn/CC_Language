// 版权声明
// 版权所有 (c) 2025 陈超
// 保留所有权利
//
// 本软件及其相关文档文件（以下简称"软件"）的版权归陈超所有。
// 陈超保留所有权利，除非明确授权，否则不得复制、修改、分发或使用本软件。

#ifndef STDLIB_H
#define STDLIB_H

#include <vector>
#include <string>
#include <functional>
#include <memory>

// 前向声明
class VariableValue;
class Interpreter;

// 内置函数类型定义
using BuiltinFunction = std::function<VariableValue(const std::vector<VariableValue>&)>;

// 标准库管理器
class StandardLibrary {
public:
    // 初始化标准库
    static void initialize(Interpreter* interpreter);
    
    // 注册内置函数
    static void registerBuiltinFunction(Interpreter* interpreter, 
                                       const std::string& name, 
                                       BuiltinFunction func,
                                       const std::string& returnType = "",
                                       const std::vector<std::pair<std::string, std::string>>& params = {});
    
    // 数学函数
    static VariableValue math_sin(const std::vector<VariableValue>& args);
    static VariableValue math_cos(const std::vector<VariableValue>& args);
    static VariableValue math_tan(const std::vector<VariableValue>& args);
    static VariableValue math_asin(const std::vector<VariableValue>& args);
    static VariableValue math_acos(const std::vector<VariableValue>& args);
    static VariableValue math_atan(const std::vector<VariableValue>& args);
    static VariableValue math_sqrt(const std::vector<VariableValue>& args);
    static VariableValue math_pow(const std::vector<VariableValue>& args);
    static VariableValue math_abs(const std::vector<VariableValue>& args);
    static VariableValue math_floor(const std::vector<VariableValue>& args);
    static VariableValue math_ceil(const std::vector<VariableValue>& args);
    static VariableValue math_round(const std::vector<VariableValue>& args);
    static VariableValue math_log(const std::vector<VariableValue>& args);
    static VariableValue math_log10(const std::vector<VariableValue>& args);
    static VariableValue math_exp(const std::vector<VariableValue>& args);
    static VariableValue math_pi(const std::vector<VariableValue>& args);
    static VariableValue math_e(const std::vector<VariableValue>& args);
    static VariableValue math_random(const std::vector<VariableValue>& args);
    
    // 字符串函数
    static VariableValue str_length(const std::vector<VariableValue>& args);
    static VariableValue str_upper(const std::vector<VariableValue>& args);
    static VariableValue str_lower(const std::vector<VariableValue>& args);
    static VariableValue str_substring(const std::vector<VariableValue>& args);
    static VariableValue str_find(const std::vector<VariableValue>& args);
    static VariableValue str_replace(const std::vector<VariableValue>& args);
    static VariableValue str_split(const std::vector<VariableValue>& args);
    static VariableValue str_join(const std::vector<VariableValue>& args);
    static VariableValue str_trim(const std::vector<VariableValue>& args);
    static VariableValue str_startsWith(const std::vector<VariableValue>& args);
    static VariableValue str_endsWith(const std::vector<VariableValue>& args);
    static VariableValue str_contains(const std::vector<VariableValue>& args);
    static VariableValue str_reverse(const std::vector<VariableValue>& args);
    static VariableValue str_format(const std::vector<VariableValue>& args);
    
    // 输入输出函数
    static VariableValue io_readFile(const std::vector<VariableValue>& args);
    static VariableValue io_writeFile(const std::vector<VariableValue>& args);
    static VariableValue io_appendFile(const std::vector<VariableValue>& args);
    static VariableValue io_readLine(const std::vector<VariableValue>& args);
    static VariableValue io_print(const std::vector<VariableValue>& args);
    static VariableValue io_println(const std::vector<VariableValue>& args);
    
    // 时间日期函数
    static VariableValue time_now(const std::vector<VariableValue>& args);
    static VariableValue time_year(const std::vector<VariableValue>& args);
    static VariableValue time_month(const std::vector<VariableValue>& args);
    static VariableValue time_day(const std::vector<VariableValue>& args);
    static VariableValue time_hour(const std::vector<VariableValue>& args);
    static VariableValue time_minute(const std::vector<VariableValue>& args);
    static VariableValue time_second(const std::vector<VariableValue>& args);
    static VariableValue time_millisecond(const std::vector<VariableValue>& args);
    static VariableValue time_format(const std::vector<VariableValue>& args);
    static VariableValue time_sleep(const std::vector<VariableValue>& args);
    
    // 数组函数
    static VariableValue array_length(const std::vector<VariableValue>& args);
    static VariableValue array_push(const std::vector<VariableValue>& args);
    static VariableValue array_pop(const std::vector<VariableValue>& args);
    static VariableValue array_shift(const std::vector<VariableValue>& args);
    static VariableValue array_unshift(const std::vector<VariableValue>& args);
    static VariableValue array_slice(const std::vector<VariableValue>& args);
    static VariableValue array_concat(const std::vector<VariableValue>& args);
    static VariableValue array_reverse(const std::vector<VariableValue>& args);
    static VariableValue array_sort(const std::vector<VariableValue>& args);
    static VariableValue array_map(const std::vector<VariableValue>& args);
    static VariableValue array_filter(const std::vector<VariableValue>& args);
    static VariableValue array_reduce(const std::vector<VariableValue>& args);
    
    // 类型转换函数
    static VariableValue type_toNumber(const std::vector<VariableValue>& args);
    static VariableValue type_toString(const std::vector<VariableValue>& args);
    static VariableValue type_toBool(const std::vector<VariableValue>& args);
    static VariableValue type_isNumber(const std::vector<VariableValue>& args);
    static VariableValue type_isString(const std::vector<VariableValue>& args);
    static VariableValue type_isBool(const std::vector<VariableValue>& args);
    static VariableValue type_isArray(const std::vector<VariableValue>& args);
};

#endif // STDLIB_H
