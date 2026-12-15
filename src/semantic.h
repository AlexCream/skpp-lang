#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "ast.h"
#include <vector>
#include <map>
#include <string>
extern int error_count;

typedef enum{
    FUNCION     =     1,
    VARIABLE    =     2,
    ARRAY       =     3
} SymbolKind;

typedef struct Symbol {
    char*       name;
    char*       scopeName;
    DataType    dataType;
    SymbolKind  symbolKind;
    int         arraySize;
    DataType*   paramTypes;
    int         paramCount;
} Symbol;

typedef struct SymbolTable{
    std::vector< std::map<std::string, Symbol> > scopes;
    DataType currentReturnType; // tipo de retorno esperado de la función actual
} SymbolTable;

// Moverse entre scoope
void pushScoope(SymbolTable* tabla, char* name);
void popScoope(SymbolTable* tabla);

// Revisar la no reedeclaracion de simbolos
Symbol* lookupCurrentScope (SymbolTable* tabla, char* name);

// Declarar un nuevo simbolo
int insertSymbol (SymbolTable* tabla, Symbol symbol);

// Verificar datos de un simbolo
Symbol* lookupSymbol (SymbolTable* tabla, char* name);

DataType analyzeNode(ASTNode* node, SymbolTable* table);

#endif
