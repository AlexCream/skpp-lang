#include <iostream>
#include <cstdio>
#include "ast.h" // Necesario para ver ASTNode y printAST

using namespace std;

extern FILE* yyin;
extern int yyparse();

// Esta variable global la definimos en parser.y para guardar la raíz
extern ASTNode* rootNode; 

int main(int argc, char* argv[]) {
    if (argc != 2) {
        cerr << "Uso: " << argv[0] << " <archivo_de_entrada>" << endl;
        return 1;
    }

    yyin = fopen(argv[1], "r");
    if (!yyin) {
        cerr << "Error: No se pudo abrir el archivo" << endl;
        return 1;
    }

    cout << "Iniciando análisis..." << endl;
    int resultado = yyparse();

    if (resultado == 0) {
        cout << ">> Análisis Exitoso. Mostrando AST:" << endl;
        // Imprimimos el árbol iniciando con indentación 0
        printAST(rootNode, 0); 
    } else {
        cerr << ">> Errores encontrados." << endl;
    }

    fclose(yyin);
    return resultado;
}