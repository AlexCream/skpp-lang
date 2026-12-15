#include <iostream>
#include <cstdio>
#include "ast.h"
#include "semantic.h"
#include "codegen.h"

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

        cout << "\n>> Generando Código Intermedio:" << endl;
        CodeGenerator cg;
        cg.generate(rootNode);
        std::string inputPath = argv[1];
        size_t lastSlash = inputPath.find_last_of("/\\");
        std::string filename = (lastSlash == std::string::npos) ? inputPath : inputPath.substr(lastSlash + 1);
        size_t lastDot = filename.find_last_of('.');
        std::string baseName = (lastDot == std::string::npos) ? filename : filename.substr(0, lastDot);
        cg.printCode(baseName + "_TAC");
    } else {
        cerr << ">> Análisis completado con " << error_count << " error(es)." << endl;
    }

    fclose(yyin);
    return resultado;
}