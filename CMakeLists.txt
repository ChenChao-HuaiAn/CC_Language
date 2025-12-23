cmake_minimum_required(VERSION 3.10)
project(CC_Language)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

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
