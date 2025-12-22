cmake_minimum_required(VERSION 3.10)
project(CC_Language)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 添加可执行文件
add_executable(CC_Language
    src/main.cpp
    src/cc_language.cpp
    src/lexer.cpp
    src/parser.cpp
    src/ast.cpp
    src/interpreter.cpp
)

# 包含头文件目录
target_include_directories(CC_Language PRIVATE src)
