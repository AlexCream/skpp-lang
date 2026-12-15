# skpp-lang

A compiler for **SKPP**, a small statically typed language, written in C++17 with Flex and Bison. It takes `.skpp` source code through lexical and syntax analysis, builds an AST, runs semantic checks, generates three-address code (TAC) and translates it to **MIPS assembly** that runs on the MARS simulator. The repository also includes a desktop IDE built with Qt.

## Pipeline
```
source.skpp
  -> lexer (Flex)            originFiles/lexer.l
  -> parser (Bison)          originFiles/parser.y
  -> AST                     src/ast.cpp
  -> semantic analysis       src/semantic.cpp   (types, scopes, functions)
  -> three-address code      src/codegen.cpp    -> intermedio/*.skptac
  -> MIPS assembly           asm/tac_to_mips.cpp -> asm/*.asm
```

## The language
- Types: `int`, `real`, `bool`, `char`, `string`
- Global and local variables, functions with return values and `void` functions
- `if / else`, `switch / case / default`, `while`, `for`, `do-while`, `break`
- Console input and output

Example from [tryCode/calculadora.skpp](tryCode/calculadora.skpp), a calculator that implements square root with Newton's method:
```
func real RAIZ(){
    var real GUESS = X / 2.0;
    var real NEWGUESS = 0.0;
    var real DIFF = 1.0;
    while(DIFF > 0.000001){
        NEWGUESS = (GUESS + X / GUESS) / 2.0;
        DIFF = NEWGUESS - GUESS;
        if(DIFF < 0.0){
            DIFF = -DIFF;
        }
        GUESS = NEWGUESS;
    }
    return GUESS;
}
```
The generated TAC is in [intermedio/](intermedio) and the resulting MIPS program in [asm/calculadora_generado.asm](asm/calculadora_generado.asm), next to a hand-written version for comparison.

## Building
Requires g++ (C++17), Flex and Bison. A Docker-based setup and the Windows cross-compilation steps are in [docs/BUILD.es.md](docs/BUILD.es.md).
```bash
bison -d originFiles/parser.y -o src/parser.tab.c
flex -o src/lex.yy.cpp originFiles/lexer.l
g++ -std=c++17 src/*.cpp src/parser.tab.c -lfl -o build/skpp
./build/skpp tryCode/calculadora.skpp
```
To run the generated assembly, open it in the [MARS MIPS simulator](https://dpetersanderson.github.io/) and assemble it.

## IDE
[ide/](ide) is a Qt 6 desktop editor for SKPP with syntax highlighting, file management and an integrated lexical analyzer. Open `ide/ideCompilador.pro` in Qt Creator to build it.

## Authors
- [AlexCream](https://github.com/AlexCream): compiler (lexer, parser, semantic analysis, code generation) and IDE
- [GordoomHub](https://github.com/GordoomHub): co-author of the compiler and the IDE

Built for the Compilers course at ITS Ciudad Constitución. The full commit history of the compiler is preserved.
