%{
#include <stdlib.h>
#include <stdio.h>
#include <iostream>
#include <string>
#include "ast.h"


using namespace std;

int yylex();
void yyerror(const char *s);

int identacion = 0;
extern int line_number;
extern int column_number;

/* Declaraciones de funciones AST */
extern ASTNode* createNode(NodeType type);
extern ASTNode* createIntNode(int value);
extern ASTNode* createRealNode(double value);
extern ASTNode* createBoolNode(bool value);
extern ASTNode* createCharNode(char value);
extern ASTNode* createStringNode(char* value);
extern ASTNode* createIdNode(char* value);
extern ASTNode* createBinaryNode(int op, ASTNode* left, ASTNode* right);
extern ASTNode* createUnaryNode(int op, ASTNode* operand);
extern ASTNode* createAssignNode(char* name, ASTNode* expr);
extern ASTNode* createVarDeclNode(DataType type, char* name, ASTNode* init);
extern ASTNode* createReturnNode(ASTNode* expr);
extern ASTNode* createReadNode(char* varName);
extern ASTNode* createIfNode(ASTNode* cond, ASTNode* thenB, ASTNode* elseB);
extern ASTNode* createWhileNode(ASTNode* cond, ASTNode* body);
extern ASTNode* createDoWhileNode(ASTNode* cond, ASTNode* body);
extern ASTNode* createForNode(ASTNode* init, ASTNode* cond, ASTNode* step, ASTNode* body);
extern ASTNode* createFuncDeclNode(DataType returnType, char* name, ASTNode* params, ASTNode* body);
extern ASTNode* createFuncCallNode(char* name, ASTNode* args);
extern ASTNode* createStructNode(char* name, ASTNode* fields);
extern void addSibling(ASTNode* node, ASTNode* sibling);
%}

%union{
    int valor_entero;
    bool valor_booleano;
    double valor_real;
    char valor_caracter;
    char *valor_cadena;
    struct ASTNode *nodo;
    DataType tipo_dato;
}

/* TOKENS SIN VALOR */
%token TOKEN_IO_OUT TOKEN_IO_IN
%token TOKEN_BREAK
%token TOKEN_END TOKEN_START
%token TOKEN_COMMA TOKEN_DOT
%token TOKEN_VAR
%token TOKEN_TYPE_BOOL TOKEN_TYPE_INT TOKEN_TYPE_REAL TOKEN_TYPE_CHAR TOKEN_TYPE_STRING
%token TOKEN_STRUCT
%token TOKEN_FUNC TOKEN_FUNC_VOID TOKEN_FUNC_RETURN
%token TOKEN_CMP_IF TOKEN_CMP_ELSE
%token TOKEN_CMP_SWITCH TOKEN_CMP_CASE TOKEN_CMP_DEFAULT
%token TOKEN_REC_WHILE TOKEN_REC_FOR TOKEN_REC_DO

/* TOKENS DE AGRUPACION */
%token TOKEN_PAREN_CLOSE TOKEN_PAREN_OPEN
%token TOKEN_CORCH_CLOSE TOKEN_CORCH_OPEN
%token TOKEN_LLAVE_CLOSE TOKEN_LLAVE_OPEN

/* TOKENS CON VALOR */
%token <valor_booleano> TOKEN_TRUE TOKEN_FALSE
%token <valor_real> TOKEN_REAL
%token <valor_entero> TOKEN_INT
%token <valor_caracter> TOKEN_CHAR
%token <valor_cadena> TOKEN_STRING
%token <valor_cadena> TOKEN_ID

/* ASIGNACION */
%right TOKEN_OP_ASIGN

/* OPERADORES LOGICOS */
%left TOKEN_OP_OR
%left TOKEN_OP_AND 

/* OPERADORES RELACIONALES */
%nonassoc TOKEN_OP_EQUALS TOKEN_OP_NOT_EQUALS
%nonassoc TOKEN_OP_LESS_EQUALS TOKEN_OP_GREATER_EQUALS TOKEN_OP_LESS TOKEN_OP_GREATER

/* OPERADORES ARITMETICOS */
%left TOKEN_OP_PLUS TOKEN_OP_MINUS
%left TOKEN_OP_TIMES TOKEN_OP_DIVIDE TOKEN_OP_RESIDUO

%right TOKEN_OP_NOT
%right UMINUS

%type <nodo> programa lista_declaraciones declaracion funcion_decl var_decl
%type <nodo> bloque lista_instrucciones instruccion sentencia_control
%type <nodo> expresion lista_params lista_argumentos
%type <tipo_dato> tipo

%%

programa: 
    TOKEN_START lista_declaraciones { 
        /* $$ = createNodeProgram($2); */ 
        printf("Programa analizado correctamente.\n");
    }
    | lista_declaraciones { 
        /* Opción si no obligas a usar START */ 
    }
;

lista_declaraciones:
    lista_declaraciones declaracion { 
        addSibling($1, $2); 
        $$ = $1;
    }
    | declaracion { 
        $$ = $1; 
    }
;

declaracion:
    funcion_decl {
        $$ = $1;
    }
    | var_decl TOKEN_END {
        $$ = $1; 
    }
    | TOKEN_STRUCT TOKEN_ID TOKEN_LLAVE_OPEN lista_declaraciones TOKEN_LLAVE_CLOSE TOKEN_END {
        $$ = createStructNode($2, $4);
    }
;

funcion_decl:
    TOKEN_FUNC tipo TOKEN_ID TOKEN_PAREN_OPEN lista_params TOKEN_PAREN_CLOSE bloque {
        $$ = createFuncDeclNode($2, $3, $5, $7);
    }
    |TOKEN_FUNC_VOID TOKEN_ID TOKEN_PAREN_OPEN lista_params TOKEN_PAREN_CLOSE bloque {
        $$ = createFuncDeclNode(TYPE_VOID, $2, $4, $6);
    }
;

tipo:
    TOKEN_TYPE_INT    { $$ = TYPE_INT; }
    | TOKEN_TYPE_REAL   { $$ = TYPE_REAL; }
    | TOKEN_TYPE_BOOL   { $$ = TYPE_BOOL; }
    | TOKEN_TYPE_CHAR   { $$ = TYPE_CHAR; }
    | TOKEN_TYPE_STRING { $$ = TYPE_STRING; }
    | TOKEN_ID          { $$ = TYPE_CUSTOM; }
;

lista_params:
    lista_params TOKEN_COMMA tipo TOKEN_ID {
        ASTNode* nuevoParam = createVarDeclNode($3, $4, NULL);
        addSibling($1, nuevoParam);
        $$ = $1;
    }
    | tipo TOKEN_ID {
        $$ = createVarDeclNode($1, $2, NULL);
    }
    | /* vacio */ { $$ = NULL; }
;

var_decl:
    TOKEN_VAR tipo TOKEN_ID TOKEN_OP_ASIGN expresion {
        $$ = createVarDeclNode($2, $3, $5);
    }
    | TOKEN_VAR tipo TOKEN_ID {
        $$ = createVarDeclNode($2, $3, NULL);
    }
;

bloque:
    TOKEN_LLAVE_OPEN lista_instrucciones TOKEN_LLAVE_CLOSE {
        $$ = $2;
    }
;

lista_instrucciones:
    lista_instrucciones instruccion {
        addSibling($1, $2);
        $$ = $1;
    }
    | /* vacio */ { $$ = NULL; }
;

instruccion:
    expresion TOKEN_END { 
        /* Asignación o llamada a función: x = 5; */
        $$ = $1; 
    }
    | var_decl TOKEN_END { 
        /* Declaración local: var int x; */
        $$ = $1; 
    }
    | sentencia_control { 
        /* If, While, For: ya vienen creados como nodo */
        $$ = $1; 
    }
    | TOKEN_IO_OUT TOKEN_PAREN_OPEN expresion TOKEN_PAREN_CLOSE TOKEN_END {
        /* Salida: print(expresion); */
        /* Usamos un nodo unario porque tiene 1 hijo (la expresión) */
        $$ = createUnaryNode(NODE_IO_OUT, $3); 
    }
    | TOKEN_IO_IN TOKEN_PAREN_OPEN TOKEN_ID TOKEN_PAREN_CLOSE TOKEN_END {
        /* Entrada: read(variable); */
        /* Usamos una función específica para guardar el nombre de la variable */
        $$ = createReadNode($3); 
    }
    | TOKEN_FUNC_RETURN expresion TOKEN_END {
        /* Retorno con valor: return x + 1; */
        $$ = createReturnNode($2); 
    }
    | TOKEN_BREAK TOKEN_END {
        /* Break; no tiene hijos */
        $$ = createNode(NODE_BREAK);
    }
;

sentencia_control:
    TOKEN_CMP_IF TOKEN_PAREN_OPEN expresion TOKEN_PAREN_CLOSE bloque {
        $$ = createIfNode($3, $5, NULL);
    }
    | TOKEN_CMP_IF TOKEN_PAREN_OPEN expresion TOKEN_PAREN_CLOSE bloque TOKEN_CMP_ELSE bloque {
        $$ = createIfNode($3, $5, $7);
    }

      /* WHILE */
    | TOKEN_REC_WHILE TOKEN_PAREN_OPEN expresion TOKEN_PAREN_CLOSE bloque {
        $$ = createWhileNode($3, $5);
    }

    | TOKEN_REC_DO bloque TOKEN_REC_WHILE TOKEN_PAREN_OPEN expresion TOKEN_PAREN_CLOSE TOKEN_END{
        $$ = createDoWhileNode($5, $2); 
    }

    | TOKEN_REC_FOR TOKEN_PAREN_OPEN expresion TOKEN_END expresion TOKEN_END expresion TOKEN_PAREN_CLOSE bloque {
        $$ = createForNode($3, $5, $7, $9);
    }
;

expresion: 
    TOKEN_TRUE { 
        $$ = createBoolNode(true); 
    }
    | TOKEN_FALSE { 
        $$ = createBoolNode(false); 
    }
    | TOKEN_INT { 
        $$ = createIntNode($1);
    }
    | TOKEN_REAL {
        $$ = createRealNode($1); 
    }
    | TOKEN_CHAR { 
        $$ = createCharNode($1); 
    }
    | TOKEN_STRING { 
        $$ = createStringNode($1); 
    }
    | TOKEN_ID { 
        $$ = createIdNode($1); 
    }
    | expresion TOKEN_OP_PLUS expresion {
        $$ = createBinaryNode(TOKEN_OP_PLUS, $1, $3);
    }
    | expresion TOKEN_OP_MINUS expresion {
        $$ = createBinaryNode(TOKEN_OP_MINUS, $1, $3);
    }
    | expresion TOKEN_OP_TIMES expresion {
        $$ = createBinaryNode(TOKEN_OP_TIMES, $1, $3);
    }
    | expresion TOKEN_OP_DIVIDE expresion {
        $$ = createBinaryNode(TOKEN_OP_DIVIDE, $1, $3);
    }
    | expresion TOKEN_OP_RESIDUO expresion {
        $$ = createBinaryNode(TOKEN_OP_RESIDUO, $1, $3);
    }
    | expresion TOKEN_OP_EQUALS expresion {
        $$ = createBinaryNode(TOKEN_OP_EQUALS, $1, $3);
    }
    | expresion TOKEN_OP_NOT_EQUALS expresion {
        $$ = createBinaryNode(TOKEN_OP_NOT_EQUALS, $1, $3);
    }
    | expresion TOKEN_OP_LESS_EQUALS expresion {
        $$ = createBinaryNode(TOKEN_OP_LESS_EQUALS, $1, $3);
    }
    | expresion TOKEN_OP_GREATER_EQUALS expresion {
        $$ = createBinaryNode(TOKEN_OP_GREATER_EQUALS, $1, $3);
    }
    | expresion TOKEN_OP_LESS expresion {
        $$ = createBinaryNode(TOKEN_OP_LESS, $1, $3);
    }
    | expresion TOKEN_OP_GREATER expresion {
        $$ = createBinaryNode(TOKEN_OP_GREATER, $1, $3);
    }
    | expresion TOKEN_OP_AND expresion {
        $$ = createBinaryNode(TOKEN_OP_AND, $1, $3);
    }
    | expresion TOKEN_OP_OR expresion {
        $$ = createBinaryNode(TOKEN_OP_OR, $1, $3);
    }
    
    | TOKEN_ID TOKEN_OP_ASIGN expresion {
        $$ = createAssignNode($1, $3);
    }    
    | TOKEN_OP_NOT expresion {
        $$ = createUnaryNode(TOKEN_OP_NOT, $2);
    }
    | TOKEN_OP_MINUS expresion %prec UMINUS {
        $$ = createUnaryNode(TOKEN_OP_MINUS, $2);
    }
    
    | TOKEN_PAREN_OPEN expresion TOKEN_PAREN_CLOSE {
        $$ = $2; /* Aquí sí vale $$ = $2 porque ambos son nodos */
    }

    | TOKEN_ID TOKEN_PAREN_OPEN lista_argumentos TOKEN_PAREN_CLOSE {
        $$ = createFuncCallNode($1, $3); 
    }
;

lista_argumentos:
      lista_argumentos TOKEN_COMMA expresion
    | expresion
    | /* vacio */ { $$ = NULL; }
;

%%

void yyerror(const char *s){
    cerr << "Error de sintaxis en linea " << line_number << ", columna " << column_number << ": " << s << endl;
    exit(1);
}