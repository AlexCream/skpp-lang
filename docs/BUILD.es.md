# DOCKER (EJECUTANDO DESDE POWER SHELL)
- CREAR LA IMAGEN DEL CONTENEDOR
docker build -t cpp-compilador .

- CREAR EL CONTENEDOR
docker create -it --name contenedor-skibidistudio -v ${PWD}:/app cpp-compilador

- INICIAR EL CONTENEDOR
docker start -i contenedor-skibidistudio

- APAGAR EL CONTENEDOR
docker stop contenedor-skibidistudio

- ELIMINAR EL CONTENEDOR
docker rm contenedor-skibidistudio

- ELIMINAR LA IMAGEN DEL CONTENEDOR
docker rmi cpp-compilador

- FORZAR ELIMINACION DE LA IMAGEN DEL CONTENEDOR
docker rmi -f cpp-compilador


## PARA EL PROGRAMA

- CREAR EL FLEXLEXER (NO LO NECESITAS)
flex -o src/lex.yy.cpp originFiles/lexer.l

- CREAR EL BISON 
bison -d originFiles/parser.y -o src/parser.tab.c

- CREAR EL COMPILADOR
g++ -std=c++17 src/main.cpp src/ast.cpp src/lex.yy.cpp src/parser.tab.c src/semantic.cpp src/helpers.cpp src/codegen.cpp -lfl -o build/compilador-0-4-5

- EJECUTAR EL EXE
./build/compilador-0-4-5 tryCode/prueba3.skpp

- COMPILACION PARA WINDOWS
apt-get update

apt-get install -y g++-mingw-w64-x86-64

x86_64-w64-mingw32-g++ -std=c++17 src/ast.cpp src/codegen.cpp src/helpers.cpp src/lex.yy.cpp src/main.cpp src/parser.tab.c src/semantic.cpp -o build/windows_compilador-0-4-6.exe -static

- EJECUCION EN WINDOWS
.\build\windows_compilador-0-4-6.exe .\tryCode\calculadora.skpp