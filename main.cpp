#include <iostream>
#include <cstdio>

using namespace std;

// Declaraciones de funciones generadas por Flex y Bison
extern FILE* yyin;
extern int yylex();
extern int yyparse();
extern int line_number;
extern int column_number;

int main(int argc, char* argv[]) {
    // 1. Validar que se pasó un archivo como argumento.
    if (argc != 2) {
        cerr << "Uso: " << argv[0] << " <archivo_de_entrada>" << endl;
        return 1;
    }

    // 2. Intentar abrir el archivo.
    yyin = fopen(argv[1], "r");
    if (!yyin) {
        cerr << "Error: No se pudo abrir el archivo '" << argv[1] << "'" << endl;
        return 1;
    }

    // 3. Invocar al analizador sintáctico (que internamente invoca al léxico).
    cout << "Iniciando análisis léxico y sintáctico..." << endl;
    int resultado = yyparse();

    // 4. Comprobar resultado del análisis.
    if (resultado == 0) {
        cout << "Análisis completado exitosamente." << endl;
    } else {
        cerr << "Análisis fallido. Se encontraron errores." << endl;
    }

    fclose(yyin);
    return resultado;
}