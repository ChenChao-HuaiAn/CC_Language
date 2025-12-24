#!/bin/bash
echo "编译 CC_Language 项目..."

echo "步骤1: 编译共享库文件（没有main函数的文件）..."
g++ -c ../src/ast.cpp -o ../obj/ast.o -std=c++17
g++ -c ../src/bytecode.cpp -o ../obj/bytecode.o -std=c++17
g++ -c ../src/bytecode_vm.cpp -o ../obj/bytecode_vm.o -std=c++17
g++ -c ../src/cc_language.cpp -o ../obj/cc_language.o -std=c++17
g++ -c ../src/debug.cpp -o ../obj/debug.o -std=c++17
g++ -c ../src/interpreter.cpp -o ../obj/interpreter.o -std=c++17
g++ -c ../src/jit_compiler.cpp -o ../obj/jit_compiler.o -std=c++17
g++ -c ../src/lexer.cpp -o ../obj/lexer.o -std=c++17
g++ -c ../src/parser.cpp -o ../obj/parser.o -std=c++17
g++ -c ../src/stdlib.cpp -o ../obj/stdlib.o -std=c++17

echo "步骤2: 编译主程序 (cc_language.exe)..."
g++ -c ../src/main.cpp -o ../obj/main.o -std=c++17
g++ ../obj/main.o ../obj/ast.o ../obj/bytecode.o ../obj/bytecode_vm.o ../obj/cc_language.o ../obj/debug.o ../obj/interpreter.o ../obj/jit_compiler.o ../obj/lexer.o ../obj/parser.o ../obj/stdlib.o -o ../bin/cc_language.exe -std=c++17

echo "步骤3: 编译调试器 (cc_debugger.exe)..."
g++ -c ../src/debugger_console.cpp -o ../obj/debugger_console.o -std=c++17
g++ ../obj/debugger_console.o ../obj/ast.o ../obj/bytecode.o ../obj/bytecode_vm.o ../obj/cc_language.o ../obj/debug.o ../obj/interpreter.o ../obj/jit_compiler.o ../obj/lexer.o ../obj/parser.o ../obj/stdlib.o -o ../bin/cc_debugger.exe -std=c++17

echo "步骤4: 编译REPL (cc_repl.exe)..."
g++ -c ../src/repl.cpp -o ../obj/repl.o -std=c++17
g++ ../obj/repl.o ../obj/ast.o ../obj/bytecode.o ../obj/bytecode_vm.o ../obj/cc_language.o ../obj/debug.o ../obj/interpreter.o ../obj/jit_compiler.o ../obj/lexer.o ../obj/parser.o ../obj/stdlib.o -o ../bin/cc_repl.exe -std=c++17

echo "编译完成！"
echo ""
echo "生成的可执行文件:"
echo "  - ../bin/cc_language.exe (主解释器)"
echo "  - ../bin/cc_debugger.exe (调试器控制台)"
echo "  - ../bin/cc_repl.exe (交互式REPL环境)"
