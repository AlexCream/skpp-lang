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

- CREAR EL FLEXLEXER (NO LO NECESITAS)
flex -o src/lex.yy.cpp src/lexer.l  

- CREAR EL BISON 
bison -d src/parser.y 

- CREAR EL COMPILADOR.EXE
g++ -std=c++17 main.cpp src/lex.yy.cpp src/parser.tab.c -lfl -o compilador.exe

- EJECUTAR EL EXE
./mi_compilador.exe prueba.skpp