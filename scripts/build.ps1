Write-Host "Compiling CC_Language project..." -ForegroundColor Green

Write-Host "Step 1: Compiling shared library files (files without main function)..." -ForegroundColor Yellow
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

Write-Host "Step 2: Compiling main program (cc_language.exe)..." -ForegroundColor Yellow
g++ -c ../src/main.cpp -o ../obj/main.o -std=c++17
g++ ../obj/main.o ../obj/ast.o ../obj/bytecode.o ../obj/bytecode_vm.o ../obj/cc_language.o ../obj/debug.o ../obj/interpreter.o ../obj/jit_compiler.o ../obj/lexer.o ../obj/parser.o ../obj/stdlib.o -o ../bin/cc_language.exe -std=c++17

Write-Host "Step 3: Compiling debugger (cc_debugger.exe)..." -ForegroundColor Yellow
g++ -c ../src/debugger_console.cpp -o ../obj/debugger_console.o -std=c++17
g++ ../obj/debugger_console.o ../obj/ast.o ../obj/bytecode.o ../obj/bytecode_vm.o ../obj/cc_language.o ../obj/debug.o ../obj/interpreter.o ../obj/jit_compiler.o ../obj/lexer.o ../obj/parser.o ../obj/stdlib.o -o ../bin/cc_debugger.exe -std=c++17

Write-Host "Step 4: Compiling REPL (cc_repl.exe)..." -ForegroundColor Yellow
g++ -c ../src/repl.cpp -o ../obj/repl.o -std=c++17
g++ ../obj/repl.o ../obj/ast.o ../obj/bytecode.o ../obj/bytecode_vm.o ../obj/cc_language.o ../obj/debug.o ../obj/interpreter.o ../obj/jit_compiler.o ../obj/lexer.o ../obj/parser.o ../obj/stdlib.o -o ../bin/cc_repl.exe -std=c++17

Write-Host "Compilation completed!" -ForegroundColor Green
Write-Host ""
Write-Host "Generated executables:" -ForegroundColor Cyan
Write-Host "  - ../bin/cc_language.exe (main interpreter)"
Write-Host "  - ../bin/cc_debugger.exe (debugger console)"
Write-Host "  - ../bin/cc_repl.exe (interactive REPL environment)"
