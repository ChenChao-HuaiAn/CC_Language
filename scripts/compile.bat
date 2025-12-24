@echo off
echo 编译 CC_Language 项目...

echo 步骤1: 编译所有源文件...
g++ -c ..\src\*.cpp -std=c++17

echo 步骤2: 移动对象文件到obj目录...
if not exist ..\obj mkdir ..\obj
move *.o ..\obj\ >nul 2>&1

echo 步骤3: 编译主程序 (cc_language.exe)...
g++ ..\obj\main.o ..\obj\ast.o ..\obj\bytecode.o ..\obj\bytecode_vm.o ..\obj\cc_language.o ..\obj\debug.o ..\obj\interpreter.o ..\obj\jit_compiler.o ..\obj\lexer.o ..\obj\parser.o ..\obj\stdlib.o -o ..\bin\cc_language.exe -std=c++17

echo 步骤4: 编译调试器 (cc_debugger.exe)...
g++ ..\obj\debugger_console.o ..\obj\ast.o ..\obj\bytecode.o ..\obj\bytecode_vm.o ..\obj\cc_language.o ..\obj\debug.o ..\obj\interpreter.o ..\obj\jit_compiler.o ..\obj\lexer.o ..\obj\parser.o ..\obj\stdlib.o -o ..\bin\cc_debugger.exe -std=c++17

echo 步骤5: 编译REPL (cc_repl.exe)...
g++ ..\obj\repl.o ..\obj\ast.o ..\obj\bytecode.o ..\obj\bytecode_vm.o ..\obj\cc_language.o ..\obj\debug.o ..\obj\interpreter.o ..\obj\jit_compiler.o ..\obj\lexer.o ..\obj\parser.o ..\obj\stdlib.o -o ..\bin\cc_repl.exe -std=c++17

echo 编译完成！
echo.
echo 生成的可执行文件:
echo   - ..\bin\cc_language.exe (主解释器)
echo   - ..\bin\cc_debugger.exe (调试器控制台)
echo   - ..\bin\cc_repl.exe (交互式REPL环境)
