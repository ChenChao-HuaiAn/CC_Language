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
    src/stdlib.cpp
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

# 添加REPL交互式环境
add_executable(cc_repl
    src/repl.cpp
    src/lexer.cpp
    src/parser.cpp
    src/ast.cpp
    src/interpreter.cpp
    src/stdlib.cpp
    src/debug.cpp
    src/bytecode.cpp
    src/bytecode_vm.cpp
    src/jit_compiler.cpp
    src/cc_language.cpp
)

# 包含头文件目录
target_include_directories(cc_repl PRIVATE src)

# 添加编译定义
if(CC_DEBUG)
    target_compile_definitions(cc_repl PRIVATE CC_DEBUG)
endif()

# 添加调试器控制台
add_executable(cc_debugger
    src/debugger_console.cpp
    src/debugger.h
    src/lexer.cpp
    src/parser.cpp
    src/ast.cpp
    src/interpreter.cpp
    src/stdlib.cpp
    src/debug.cpp
    src/bytecode.cpp
    src/bytecode_vm.cpp
    src/jit_compiler.cpp
    src/cc_language.cpp
)

# 包含头文件目录
target_include_directories(cc_debugger PRIVATE src)

# 添加编译定义
if(CC_DEBUG)
    target_compile_definitions(cc_debugger PRIVATE CC_DEBUG)
endif()

# 添加单元测试框架
add_executable(cc_tests
    tests/test_runner.cpp
    tests/test_framework.h
    src/lexer.cpp
    src/parser.cpp
    src/ast.cpp
    src/interpreter.cpp
    src/stdlib.cpp
    src/debug.cpp
    src/bytecode.cpp
    src/bytecode_vm.cpp
    src/jit_compiler.cpp
    src/cc_language.cpp
)

# 包含头文件目录
target_include_directories(cc_tests PRIVATE src tests)

# 添加编译定义
if(CC_DEBUG)
    target_compile_definitions(cc_tests PRIVATE CC_DEBUG)
endif()
