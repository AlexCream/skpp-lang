#include <iostream>
#include <cstdio>
#include "ast.h" // Necesario para ver ASTNode y printAST
#include "semantic.h"
extern int error_count;  // definida en parser.y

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

    //cout << "Iniciando análisis..." << endl;
    int resultado = yyparse();

    if (error_count == 0) {
        SymbolTable table;
        table.currentReturnType = TYPE_VOID;
        pushScoope(&table, (char*)"global");
        analyzeNode(rootNode, &table);
        popScoope(&table);
    }

    if (error_count == 0) {   
        cout << ">> Análisis Exitoso. Mostrando AST:" << endl;
        printAST(rootNode, 0);
    } else {
        cerr << ">> Análisis completado con " << error_count << " error(es)." << endl;
    }

    fclose(yyin);
    return resultado;
}