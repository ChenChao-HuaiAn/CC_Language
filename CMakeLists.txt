cmake_minimum_required(VERSION 3.10)
project(CC_Language)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 为MSVC编译器添加UTF-8编码选项
if(MSVC)
    add_compile_options(/utf-8)
endif()

# 调试选项
option(CC_DEBUG "Enable compile-time debugging" OFF)

# 添加可执行文件
add_executable(CC_Language
    src/main.cpp
    src/cc_language.cpp
    src/lexer.cpp
    src/parser.cpp
    src/ast.cpp
    src/interpreter.cpp
    src/debug.cpp
    src/bytecode.cpp
    src/bytecode_vm.cpp
    src/jit_compiler.cpp
)

# 包含头文件目录
target_include_directories(CC_Language PRIVATE src)

# 添加编译定义
if(CC_DEBUG)
    target_compile_definitions(CC_Language PRIVATE CC_DEBUG)
    message(STATUS "Compile-time debugging enabled")
else()
    message(STATUS "Compile-time debugging disabled (use -DCC_DEBUG=ON to enable)")
endif()

# 添加测试可执行文件
add_executable(test_jit
    tests/test_jit_basic.cpp
    src/bytecode.cpp
    src/bytecode_vm.cpp
    src/jit_compiler.cpp
    src/ast.cpp
    src/lexer.cpp
    src/parser.cpp
    src/interpreter.cpp
    src/debug.cpp
    src/cc_language.cpp
)

# 包含头文件目录
target_include_directories(test_jit PRIVATE src)

# 添加编译定义
if(CC_DEBUG)
    target_compile_definitions(test_jit PRIVATE CC_DEBUG)
endif()

# 添加JIT调试测试
add_executable(test_jit_debug
    test_jit_debug.cpp
    src/bytecode.cpp
    src/bytecode_vm.cpp
    src/jit_compiler.cpp
    src/ast.cpp
    src/lexer.cpp
    src/parser.cpp
    src/interpreter.cpp
    src/debug.cpp
    src/cc_language.cpp
)

# 包含头文件目录
target_include_directories(test_jit_debug PRIVATE src)

# 添加编译定义
if(CC_DEBUG)
    target_compile_definitions(test_jit_debug PRIVATE CC_DEBUG)
endif()

# 添加JIT基本测试
add_executable(test_jit_basic
    test_jit_basic.cpp
    src/bytecode.cpp
    src/bytecode_vm.cpp
    src/jit_compiler.cpp
    src/ast.cpp
    src/lexer.cpp
    src/parser.cpp
    src/interpreter.cpp
    src/debug.cpp
    src/cc_language.cpp
)

# 包含头文件目录
target_include_directories(test_jit_basic PRIVATE src)

# 添加编译定义
if(CC_DEBUG)
    target_compile_definitions(test_jit_basic PRIVATE CC_DEBUG)
endif()

# 添加JIT执行测试
add_executable(test_jit_execute
    test_jit_execute.cpp
    src/bytecode.cpp
    src/bytecode_vm.cpp
    src/jit_compiler.cpp
    src/ast.cpp
    src/lexer.cpp
    src/parser.cpp
    src/interpreter.cpp
    src/debug.cpp
    src/cc_language.cpp
)

# 包含头文件目录
target_include_directories(test_jit_execute PRIVATE src)

# 添加编译定义
if(CC_DEBUG)
    target_compile_definitions(test_jit_execute PRIVATE CC_DEBUG)
endif()

# 添加JIT比较运算测试
add_executable(test_jit_comparison
    test_jit_comparison.cpp
    src/bytecode.cpp
    src/bytecode_vm.cpp
    src/jit_compiler.cpp
    src/ast.cpp
    src/lexer.cpp
    src/parser.cpp
    src/interpreter.cpp
    src/debug.cpp
    src/cc_language.cpp
)

# 包含头文件目录
target_include_directories(test_jit_comparison PRIVATE src)

# 添加编译定义
if(CC_DEBUG)
    target_compile_definitions(test_jit_comparison PRIVATE CC_DEBUG)
endif()
