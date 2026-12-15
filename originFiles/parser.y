%{
#include <stdlib.h>
#include <stdio.h>
#include <iostream>
#include <string>
#include "ast.h"

using namespace std;

int yylex();
void yyerror(const char *s);

ASTNode* rootNode = NULL;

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
extern ASTNode* createWriteNode(ASTNode* expr);
extern ASTNode* createPrintlnNode(ASTNode* expr);
extern ASTNode* createExitNode();
extern ASTNode* createMainNode(ASTNode* body);
extern ASTNode* createIfNode(ASTNode* cond, ASTNode* thenB, ASTNode* elseB);
extern ASTNode* createWhileNode(ASTNode* cond, ASTNode* body);
extern ASTNode* createDoWhileNode(ASTNode* cond, ASTNode* body);
extern ASTNode* createForNode(ASTNode* init, ASTNode* cond, ASTNode* step, ASTNode* body);
extern ASTNode* createSwitchNode(ASTNode* expr, ASTNode* cases);
extern ASTNode* createCaseNode(ASTNode* value, ASTNode* body);
extern ASTNode* createArrayDeclNode(DataType elemType, char* name, ASTNode* size, ASTNode* init);
extern ASTNode* createArrayAccessNode(char* name, ASTNode* index);
extern ASTNode* createArrayAssignNode(char* name, ASTNode* index, ASTNode* expr);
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
    struct ASTNode *nodo;        // ← AGREGADO
    DataType tipo_dato;          // ← AGREGADO
}

/* TOKENS SIN VALOR */
%token TOKEN_IO_OUT TOKEN_IO_OUT_JMPLN TOKEN_IO_IN TOKEN_EXIT TOKEN_MAIN
%token TOKEN_BREAK
%token TOKEN_END TOKEN_START
%token TOKEN_COMMA TOKEN_DOT
%token TOKEN_VAR
%token TOKEN_TYPE_BOOL TOKEN_TYPE_INT TOKEN_TYPE_REAL TOKEN_TYPE_CHAR TOKEN_TYPE_STRING
%token TOKEN_FUNC TOKEN_FUNC_VOID TOKEN_FUNC_RETURN
%token TOKEN_CMP_IF TOKEN_CMP_ELSE
%token TOKEN_CMP_SWITCH TOKEN_CMP_CASE TOKEN_CMP_DEFAULT
%token TOKEN_REC_WHILE TOKEN_REC_FOR TOKEN_REC_DO

/*OPERADORES ARITMETICOS*/
%token TOKEN_OP_TIMES TOKEN_OP_DIVIDE TOKEN_OP_RESIDUO
%token TOKEN_OP_PLUS TOKEN_OP_MINUS
%token TOKEN_OP_INCREMENT TOKEN_OP_DECREMENT

/*LOGICOS*/
%token TOKEN_OP_AND TOKEN_OP_OR TOKEN_OP_NOT
%token TOKEN_OP_NOT_EQUALS TOKEN_OP_EQUALS

/*RELACIONALES*/
%token TOKEN_OP_GREATER_EQUALS TOKEN_OP_LESS_EQUALS
%token TOKEN_OP_LESS TOKEN_OP_GREATER

/*IDENTIFICADORES Y CONSTANTES*/
%token <valor_cadena> TOKEN_ID
%token TOKEN_OP_ASIGN
%token <valor_booleano> TOKEN_TRUE TOKEN_FALSE
%token <valor_real> TOKEN_REAL
%token <valor_entero> TOKEN_INT
%token <valor_cadena> TOKEN_STRING
%token <valor_caracter> TOKEN_CHAR

/*ESTRUCTURAS Y DEFINICIONES*/
%token TOKEN_CORCH_OPEN TOKEN_CORCH_CLOSE
%token TOKEN_PAREN_OPEN TOKEN_PAREN_CLOSE
%token TOKEN_LLAVE_OPEN TOKEN_LLAVE_CLOSE

/*PRECEDENCIA DE OPERADORES*/
%left TOKEN_OP_PLUS TOKEN_OP_MINUS
%left TOKEN_OP_TIMES TOKEN_OP_DIVIDE TOKEN_OP_RESIDUO
%right UMINUS

/*DECLARACIÓN DE TIPOS*/
%type <nodo> programa lista_estructuras estructura
%type <nodo> declaration_function
%type <nodo> metodo funcion
%type <nodo> declaration_variable
%type <nodo> asignacion
%type <nodo> lista_instrucciones instruccion semiInstruction
%type <nodo> complex_var_group complex_var_list variable_simple
%type <nodo> bloque simple_key parentesis_simple
%type <nodo> expresion number integer real
%type <nodo> booleano relacional logico comparacion
%type <nodo> caracteres character string concatenacion
%type <nodo> idCallVarFun func_call
%type <nodo> parentesis_group parentesis_list parSimple
%type <tipo_dato> tipo
%type <nodo> incremento
%type <nodo> systemInOut
%type <nodo> systemIn systemOut
%type <nodo> estructurasControl
%type <nodo> compareStruct repetitiveStruc
%type <nodo> ifStruct elseStructs
%type <nodo> switchStruct trueSwitch protoSwitch
%type <nodo> cases switchCase switchCaseA switchCaseB
%type <nodo> switchDefault protoDefault trueDefault
%type <nodo> forStruct
%type <nodo> whileStruct doWhileStruct
%type <nodo> retorno
%type <nodo> array_init array_init_list
%type <nodo> main_block

%define parse.error verbose
%%

programa: 
    lista_estructuras {
        rootNode = $1;
        $$ = $1;
        //cout << "programa" << endl;
    }
;

lista_estructuras:
    lista_estructuras estructura {
        addSibling($1, $2);
        $$ = $1;
        //cout << "Estructura nueva añadida a la inicial" << endl;
    }
    | estructura {
        $$ = $1;
        //cout << "Estructura inicial" << endl;
    }
;

estructura:
    declaration_function {
        $$ = $1;
        //cout << "Declaracion de funcion" << endl;
    }
    | lista_instrucciones {
        $$ = $1;
        //cout << "Lista de instrucciones" << endl;
    }
    | main_block {
        $$ = $1;
        //cout << "Bloque main" << endl;
    }
;

main_block:
    TOKEN_MAIN bloque {
        $$ = createMainNode($2);
    }
    | TOKEN_MAIN simple_key {
        $$ = createMainNode(NULL);
    }
;

lista_instrucciones:
    lista_instrucciones instruccion {
        addSibling($1, $2);
        $$ = $1;
        //cout << "Nueva instruccion añadida" << endl;
    }
    | instruccion {
        $$ = $1;
        //cout << "Instruccion" << endl;
    }
;

declaration_function:
    metodo {
        $$ = $1;
        //cout << "Metodo declaracion: " << endl;
    }
    | funcion {
        $$ = $1;
        //cout << "Funcion declaracion: " << endl;
    }
;

metodo:
    TOKEN_FUNC TOKEN_ID complex_var_group simple_key {
        $$ = createFuncDeclNode(TYPE_VOID, $2, $3, $4);
        //cout << "Proto metodo: " << $2 << endl;
    }
    | TOKEN_FUNC TOKEN_ID complex_var_group bloque {
        $$ = createFuncDeclNode(TYPE_VOID, $2, $3, $4);
        //cout << "Metodo completo: " << $2 << endl;
    }
;

funcion:
    TOKEN_FUNC tipo TOKEN_ID complex_var_group simple_key {
        $$ = createFuncDeclNode($2, $3, $4, $5);
        //cout << "Proto funcion: " << $3 << endl;
    }
    | TOKEN_FUNC tipo TOKEN_ID complex_var_group bloque {
        $$ = createFuncDeclNode($2, $3, $4, $5);
        //cout << "Funcion completa: " << $3 << endl;
    }
;

instruccion:
    semiInstruction {
        $$ = $1;
        //cout << "Semiinstruccion" << endl;
    }
    | declaration_variable TOKEN_END {
        $$ = $1;
        //cout << "no inicializada" << endl;
    }
    | systemInOut TOKEN_END {
        $$ = $1;
        //cout << "Acceso a consola" << endl;
    }
    | retorno TOKEN_END {
        $$ = $1;
        //cout << "Retorno" << endl;
    }
    | estructurasControl {
        $$ = $1;
        //cout << "Estructura de control" << endl;
    }
    | TOKEN_EXIT TOKEN_END {
        $$ = createExitNode();
    }
    | error TOKEN_END {
        /* Se recupera consumiendo hasta el siguiente ';' */
        $$ = NULL;
        yyerrok;
    }
;

estructurasControl:
    compareStruct {
        $$ = $1;
        //cout << "Estructura de comparacion" << endl;
    }
    | repetitiveStruc {
        $$ = $1;
        //cout << "Estructura de comparacion" << endl;
    }
;

repetitiveStruc:
    whileStruct{
        $$ = $1;
    }
    | forStruct{
        $$ = $1;
    }
    | doWhileStruct{
        $$ = $1;
    }
;

whileStruct:
    TOKEN_REC_WHILE TOKEN_PAREN_OPEN booleano TOKEN_PAREN_CLOSE bloque{
        $$ = createWhileNode($3, $5);
    }
    | TOKEN_REC_WHILE TOKEN_PAREN_OPEN idCallVarFun TOKEN_PAREN_CLOSE bloque{
        $$ = createWhileNode($3, $5);
    }
;

forStruct:
   TOKEN_REC_FOR TOKEN_PAREN_OPEN declaration_variable TOKEN_COMMA booleano TOKEN_COMMA incremento TOKEN_PAREN_CLOSE bloque {
        $$ = createForNode($3, $5, $7, $9);
   }
   | TOKEN_REC_FOR TOKEN_PAREN_OPEN declaration_variable TOKEN_COMMA booleano TOKEN_COMMA asignacion TOKEN_PAREN_CLOSE bloque {
        $$ = createForNode($3, $5, $7, $9);
   }
   | TOKEN_REC_FOR TOKEN_PAREN_OPEN asignacion TOKEN_COMMA booleano TOKEN_COMMA incremento TOKEN_PAREN_CLOSE bloque {
        $$ = createForNode($3, $5, $7, $9);
   }
   | TOKEN_REC_FOR TOKEN_PAREN_OPEN asignacion TOKEN_COMMA booleano TOKEN_COMMA asignacion TOKEN_PAREN_CLOSE bloque {
        $$ = createForNode($3, $5, $7, $9);
   }
;

doWhileStruct:
    TOKEN_REC_DO bloque TOKEN_REC_WHILE TOKEN_PAREN_OPEN booleano TOKEN_PAREN_CLOSE TOKEN_END{
        $$ = createDoWhileNode($5, $2);
    }
    | TOKEN_REC_DO bloque TOKEN_REC_WHILE TOKEN_PAREN_OPEN idCallVarFun TOKEN_PAREN_CLOSE TOKEN_END{
        $$ = createDoWhileNode($5,$2);
    }
;

compareStruct:
    ifStruct {
        $$ = $1;
        //cout << "If" << endl;
    }
    | switchStruct{
        $$ = $1;
    }
;

switchStruct:
    trueSwitch{
        $$ = $1;
    }
    | protoSwitch{
        $$ = $1;
    }
;

trueSwitch:
    TOKEN_CMP_SWITCH TOKEN_PAREN_OPEN TOKEN_ID TOKEN_PAREN_CLOSE TOKEN_LLAVE_OPEN cases TOKEN_LLAVE_CLOSE{
        $$ = createSwitchNode(createIdNode($3),$6);        
    }
;

protoSwitch:
    TOKEN_CMP_SWITCH TOKEN_PAREN_OPEN TOKEN_ID TOKEN_PAREN_CLOSE TOKEN_LLAVE_OPEN TOKEN_LLAVE_CLOSE{
        $$ = createSwitchNode(createIdNode($3),NULL);
    }
;

cases:
    switchCase switchDefault{
        addSibling($1,$2); $$ = $1;
    }
    | switchCase{
        $$ = $1;
    }
    | switchDefault{
        $$ = $1;
    }
;

switchCase:
    switchCaseB{
        $$ = $1;
    }
    | switchCase switchCaseB{
        addSibling($1,$2); $$ = $1;
    }
    | switchCaseA{
        $$ = $1;
    }
    | switchCase switchCaseA{
        addSibling($1,$2); $$ = $1;
    }
;

switchCaseB:
    TOKEN_CMP_CASE expresion TOKEN_START lista_instrucciones{
        $$ = createCaseNode($2, $4);
    }
;

switchCaseA:
    TOKEN_CMP_CASE expresion TOKEN_START lista_instrucciones TOKEN_BREAK{
        $$ = createCaseNode($2, $4);
    }
;

switchDefault:
    protoDefault{
        $$ = $1;
    }
    | trueDefault{
        $$ = $1;
    }
;

protoDefault:
    TOKEN_CMP_DEFAULT TOKEN_START TOKEN_BREAK{
        $$ = createCaseNode(NULL, NULL);
    }
;

trueDefault:
    TOKEN_CMP_DEFAULT TOKEN_START lista_instrucciones TOKEN_BREAK{
        $$ = createCaseNode(NULL, $3);
    }
;

ifStruct:
    TOKEN_CMP_IF TOKEN_PAREN_OPEN booleano TOKEN_PAREN_CLOSE bloque elseStructs {
        $$ = createIfNode($3, $5, $6);
        //cout << "IF con bloque" << endl;
    }
    | TOKEN_CMP_IF TOKEN_PAREN_OPEN booleano TOKEN_PAREN_CLOSE simple_key elseStructs {
        $$ = createIfNode($3, $5, $6);
        //cout << "IF con bloque vacío" << endl;
    }
;

elseStructs:
    /* vacio */ {
        $$ = NULL;
        //cout << "IF sin ELSE" << endl;
    }
    | TOKEN_CMP_ELSE TOKEN_CMP_IF TOKEN_PAREN_OPEN booleano TOKEN_PAREN_CLOSE bloque elseStructs {
        $$ = createIfNode($4, $6, $7);
        //cout << "ELSE IF con bloque" << endl;
    }
    | TOKEN_CMP_ELSE TOKEN_CMP_IF TOKEN_PAREN_OPEN booleano TOKEN_PAREN_CLOSE simple_key elseStructs {
        $$ = createIfNode($4, $6, $7);
        //cout << "ELSE IF con bloque vacío" << endl;
    }
    | TOKEN_CMP_ELSE bloque {
        $$ = $2;
        //cout << "ELSE con contenido" << endl;
    }
    | TOKEN_CMP_ELSE simple_key {
        $$ = $2;
        //cout << "ELSE vacío" << endl;
    }
;

retorno:
    TOKEN_FUNC_RETURN expresion {
        $$ = createReturnNode($2);
        //cout << "Retorno de una expresion" << endl;
    }
    | TOKEN_FUNC_RETURN {
        $$ = createReturnNode(nullptr);
        //cout << "Retorno vacio" << endl;
    }
;

systemInOut:
    systemIn {
        $$ = $1;
        //cout << "Entrada desde consola" << endl;
    }
    | systemOut {
        $$ = $1;
        //cout << "Salida a consola" << endl;
    }
;

systemIn:
    TOKEN_IO_IN TOKEN_PAREN_OPEN TOKEN_ID TOKEN_PAREN_CLOSE {
        $$ = createReadNode($3);
    }
;

systemOut:
    TOKEN_IO_OUT TOKEN_PAREN_OPEN expresion TOKEN_PAREN_CLOSE {
        $$ = createWriteNode($3);
    }
    | TOKEN_IO_OUT_JMPLN TOKEN_PAREN_OPEN expresion TOKEN_PAREN_CLOSE {
        $$ = createPrintlnNode($3);
    }
;

declaration_variable:
    TOKEN_VAR tipo TOKEN_ID TOKEN_OP_ASIGN expresion {
        $$ = createVarDeclNode($2, $3, $5);
        //cout << "inicializada" << endl;
    }
    | TOKEN_VAR tipo TOKEN_ID {
        $$ = createVarDeclNode($2, $3, nullptr);
        //cout << "no inicializada" << endl;
    }
    | TOKEN_VAR tipo TOKEN_ID TOKEN_CORCH_OPEN expresion TOKEN_CORCH_CLOSE {
        $$ = createArrayDeclNode($2, $3, $5, NULL);
    }
    | TOKEN_VAR tipo TOKEN_ID TOKEN_CORCH_OPEN expresion TOKEN_CORCH_CLOSE TOKEN_OP_ASIGN array_init {
        $$ = createArrayDeclNode($2, $3, $5, $8);
    }
;

array_init:
    TOKEN_LLAVE_OPEN array_init_list TOKEN_LLAVE_CLOSE {
        $$ = $2;
    }
;

array_init_list:
    array_init_list TOKEN_COMMA expresion {
        addSibling($1, $3);
        $$ = $1;
    }
    | expresion {
        $$ = $1;
    }
;

semiInstruction:
    asignacion TOKEN_END {
        $$ = $1;
        //cout << "instruccion de asignacion" << endl;
    }
    | expresion TOKEN_END {
        $$ = $1;
        //cout << "expresion" << endl;
    }
;

complex_var_group:
    TOKEN_PAREN_OPEN complex_var_list TOKEN_PAREN_CLOSE {
        $$ = $2;
        //cout << "Grupo de variables" << endl;
    }
    | parentesis_simple {
        $$ = NULL;
        //cout << "Parentesis vacio" << endl;
    }
;

complex_var_list:
    complex_var_list TOKEN_COMMA variable_simple {
        addSibling($1, $3);
        $$ = $1;
        //cout << "Nueva variable añadida" << endl;     
    }
    | variable_simple {
        $$ = $1;
        //cout << "Nueva variable simple" << endl;     
    }
;

variable_simple:
    tipo TOKEN_ID {
        $$ = createVarDeclNode($1, $2, NULL);
        //cout << "Parametro: " << $2 << endl;        
    }
;

tipo:
    TOKEN_TYPE_INT {
        $$ = TYPE_INT;
        //cout << "Tipo entero" << endl;
    }
    | TOKEN_TYPE_REAL {
        $$ = TYPE_REAL;
        //cout << "Tipo real" << endl;
    }
    | TOKEN_TYPE_BOOL {
        $$ = TYPE_BOOL;
        //cout << "Tipo booleano" << endl;
    }
    | TOKEN_TYPE_STRING {
        $$ = TYPE_STRING;
        //cout << "Tipo string" << endl;
    }
    | TOKEN_TYPE_CHAR {
        $$ = TYPE_CHAR;
        //cout << "Tipo caracter" << endl;
    }
;

parentesis_simple:
    TOKEN_PAREN_OPEN TOKEN_PAREN_CLOSE {
        $$ = NULL;
        //cout << "parentesis_simple" << endl;
    }
;

bloque:
    TOKEN_LLAVE_OPEN lista_instrucciones TOKEN_LLAVE_CLOSE {
        $$ = $2;
        //cout << "bloque" << endl;
    }
;

simple_key:
    TOKEN_LLAVE_OPEN TOKEN_LLAVE_CLOSE {
        $$ = NULL;
        //cout << "bloque vacio" << endl;
    }
;

asignacion:
    TOKEN_ID TOKEN_OP_ASIGN expresion {
        $$ = createAssignNode($1, $3);
        //cout << "Asignacion: " << $1 << " = expresion" << endl;
    }
    | TOKEN_ID TOKEN_CORCH_OPEN expresion TOKEN_CORCH_CLOSE TOKEN_OP_ASIGN expresion {
        $$ = createArrayAssignNode($1, $3, $6);
    }
;

expresion:
    number {
        $$ = $1;
        //cout << "expresion numerica" << endl;
    }
    | incremento {
        $$ = $1;
        //cout << "expresion incremento" << endl;
    }
    | booleano {
        $$ = $1;
        //cout << "expresion booleana" << endl;
    }
    | caracteres {
        $$ = $1;
        //cout << "expresion de caracteres" << endl;
    }
    | concatenacion{
        $$ = $1;
        //cout << "expresion de concatenacion" << endl;
    }
    | idCallVarFun {
        $$ = $1;
        //cout << "expresion identificador" << endl;
    }
;

incremento:
    TOKEN_OP_INCREMENT TOKEN_ID {
        $$ = createUnaryNode(TOKEN_OP_INCREMENT, createIdNode($2));
        //cout << "pre-incremento: ++" << $2 << endl;
    }
    | TOKEN_OP_DECREMENT TOKEN_ID {
        $$ = createUnaryNode(TOKEN_OP_DECREMENT, createIdNode($2));
        //cout << "pre-decremento: --" << $2 << endl;
    }
    | TOKEN_ID TOKEN_OP_INCREMENT {
        $$ = createUnaryNode(TOKEN_OP_INCREMENT, createIdNode($1));
        //cout << "post-incremento: " << $1 << "++" << endl;
    }
    | TOKEN_ID TOKEN_OP_DECREMENT {
        $$ = createUnaryNode(TOKEN_OP_DECREMENT, createIdNode($1));
        //cout << "post-decremento: " << $1 << "--" << endl;
    }
;

booleano: 
    TOKEN_FALSE {
        $$ = createBoolNode(false);
        //cout << "booleano: " << $1 << endl; 
    }
    | TOKEN_TRUE {
        $$ = createBoolNode(true);
        //cout << "booleano: " << $1 << endl; 
    }
    | TOKEN_PAREN_OPEN booleano TOKEN_PAREN_CLOSE {
        $$ = $2;
        //cout << "booleano entre parentesis" << endl;  
    }
    | relacional {
        $$ = $1;
        //cout << "expresion relacional" << endl;
    }
    | comparacion {
        $$ = $1;
        //cout << "expresion de comparacion" << endl;
    }
    | logico {
        $$ = $1;
        //cout << "expresion logica" << endl;
    }
;

logico:
    TOKEN_OP_NOT booleano {
        $$ = createUnaryNode(TOKEN_OP_NOT, $2);
        //cout << "negacion logica (!booleano)" << endl;
    }
    | TOKEN_OP_NOT idCallVarFun {
        $$ = createUnaryNode(TOKEN_OP_NOT, $2);
        //cout << "negacion logica (!id)" << endl;
    }
    | booleano TOKEN_OP_OR booleano {
        $$ = createBinaryNode(TOKEN_OP_OR, $1, $3);
        //cout << "OR logico (bool || bool)" << endl;
    }
    | booleano TOKEN_OP_AND booleano {
        $$ = createBinaryNode(TOKEN_OP_AND, $1, $3);
        //cout << "AND logico (bool && bool)" << endl;
    }
    | idCallVarFun TOKEN_OP_OR booleano {
        $$ = createBinaryNode(TOKEN_OP_OR, $1, $3);
        //cout << "OR logico (id || bool)" << endl;
    }
    | idCallVarFun TOKEN_OP_AND booleano {
        $$ = createBinaryNode(TOKEN_OP_AND, $1, $3);
        //cout << "AND logico (id && bool)" << endl;
    }
    | booleano TOKEN_OP_OR idCallVarFun {
        $$ = createBinaryNode(TOKEN_OP_OR, $1, $3);
        //cout << "OR logico (bool || id)" << endl;
    }
    | booleano TOKEN_OP_AND idCallVarFun {
        $$ = createBinaryNode(TOKEN_OP_AND, $1, $3);
        //cout << "AND logico (bool && id)" << endl;
    }
    | idCallVarFun TOKEN_OP_OR idCallVarFun {
        $$ = createBinaryNode(TOKEN_OP_OR, $1, $3);
        //cout << "OR logico (id || id)" << endl;
    }
    | idCallVarFun TOKEN_OP_AND idCallVarFun {
        $$ = createBinaryNode(TOKEN_OP_AND, $1, $3);
        //cout << "AND logico (id && id)" << endl;
    }
;

comparacion:
    caracteres TOKEN_OP_EQUALS caracteres {
        $$ = createBinaryNode(TOKEN_OP_EQUALS, $1, $3);
        //cout << "comparacion: char == char" << endl;
    }
    | caracteres TOKEN_OP_NOT_EQUALS caracteres {
        $$ = createBinaryNode(TOKEN_OP_NOT_EQUALS, $1, $3);
        //cout << "comparacion: char != char" << endl;
    }
    | caracteres TOKEN_OP_EQUALS idCallVarFun {
        $$ = createBinaryNode(TOKEN_OP_EQUALS, $1, $3);
        //cout << "comparacion: char == id" << endl;
    }
    | caracteres TOKEN_OP_NOT_EQUALS idCallVarFun {
        $$ = createBinaryNode(TOKEN_OP_NOT_EQUALS, $1, $3);
        //cout << "comparacion: char != id" << endl;
    }
    | idCallVarFun TOKEN_OP_EQUALS caracteres {
        $$ = createBinaryNode(TOKEN_OP_EQUALS, $1, $3);
        //cout << "comparacion: id == char" << endl;
    }
    | idCallVarFun TOKEN_OP_NOT_EQUALS caracteres {
        $$ = createBinaryNode(TOKEN_OP_NOT_EQUALS, $1, $3);
        //cout << "comparacion: id != char" << endl;
    }
    | number TOKEN_OP_EQUALS number {
        $$ = createBinaryNode(TOKEN_OP_EQUALS, $1, $3);
        //cout << "comparacion: num == num" << endl;
    }
    | number TOKEN_OP_NOT_EQUALS number {
        $$ = createBinaryNode(TOKEN_OP_NOT_EQUALS, $1, $3);
        //cout << "comparacion: num != num" << endl;
    }
    | idCallVarFun TOKEN_OP_EQUALS number {
        $$ = createBinaryNode(TOKEN_OP_EQUALS, $1, $3);
        //cout << "comparacion: id == num" << endl;
    }
    | idCallVarFun TOKEN_OP_NOT_EQUALS number {
        $$ = createBinaryNode(TOKEN_OP_NOT_EQUALS, $1, $3);
        //cout << "comparacion: id != num" << endl;
    }
    | number TOKEN_OP_EQUALS idCallVarFun {
        $$ = createBinaryNode(TOKEN_OP_EQUALS, $1, $3);
        //cout << "comparacion: num == id" << endl;
    }
    | number TOKEN_OP_NOT_EQUALS idCallVarFun {
        $$ = createBinaryNode(TOKEN_OP_NOT_EQUALS, $1, $3);
        //cout << "comparacion: num != id" << endl;
    }
    | idCallVarFun TOKEN_OP_EQUALS idCallVarFun {
        $$ = createBinaryNode(TOKEN_OP_EQUALS, $1, $3);
        //cout << "comparacion: id == id" << endl;
    }
    | idCallVarFun TOKEN_OP_NOT_EQUALS idCallVarFun {
        $$ = createBinaryNode(TOKEN_OP_NOT_EQUALS, $1, $3);
        //cout << "comparacion: id != id" << endl;
    }
;

relacional:
    number TOKEN_OP_GREATER number {
        $$ = createBinaryNode(TOKEN_OP_GREATER, $1, $3);
        //cout << "mayor que" << endl;
    }
    | number TOKEN_OP_LESS number {
        $$ = createBinaryNode(TOKEN_OP_LESS, $1, $3);
        //cout << "menor que" << endl;
    }
    | number TOKEN_OP_LESS_EQUALS number {
        $$ = createBinaryNode(TOKEN_OP_LESS_EQUALS, $1, $3);
        //cout << "menor o igual" << endl;
    }
    | number TOKEN_OP_GREATER_EQUALS number {
        $$ = createBinaryNode(TOKEN_OP_GREATER_EQUALS, $1, $3);
        //cout << "mayor o igual" << endl;
    }
    | number TOKEN_OP_GREATER idCallVarFun {
        $$ = createBinaryNode(TOKEN_OP_GREATER, $1, $3);
        //cout << "mayor que (num > id)" << endl;
    }
    | number TOKEN_OP_LESS idCallVarFun {
        $$ = createBinaryNode(TOKEN_OP_LESS, $1, $3);
        //cout << "menor que (num < id)" << endl;
    }
    | number TOKEN_OP_LESS_EQUALS idCallVarFun {
        $$ = createBinaryNode(TOKEN_OP_LESS_EQUALS, $1, $3);
        //cout << "menor o igual (num <= id)" << endl;
    }
    | number TOKEN_OP_GREATER_EQUALS idCallVarFun {
        $$ = createBinaryNode(TOKEN_OP_GREATER_EQUALS, $1, $3);
        //cout << "mayor o igual (num >= id)" << endl;
    }
    | idCallVarFun TOKEN_OP_GREATER number {
        $$ = createBinaryNode(TOKEN_OP_GREATER, $1, $3);
        //cout << "mayor que (id > num)" << endl;
    }
    | idCallVarFun TOKEN_OP_LESS number {
        $$ = createBinaryNode(TOKEN_OP_LESS, $1, $3);
        //cout << "menor que (id < num)" << endl;
    }
    | idCallVarFun TOKEN_OP_LESS_EQUALS number {
        $$ = createBinaryNode(TOKEN_OP_LESS_EQUALS, $1, $3);
        //cout << "menor o igual (id <= num)" << endl;
    }
    | idCallVarFun TOKEN_OP_GREATER_EQUALS number {
        $$ = createBinaryNode(TOKEN_OP_GREATER_EQUALS, $1, $3);
        //cout << "mayor o igual (id >= num)" << endl;
    }
    | idCallVarFun TOKEN_OP_GREATER idCallVarFun {
        $$ = createBinaryNode(TOKEN_OP_GREATER, $1, $3);
        //cout << "mayor que (id > id)" << endl;
    }
    | idCallVarFun TOKEN_OP_LESS idCallVarFun {
        $$ = createBinaryNode(TOKEN_OP_LESS, $1, $3);
        //cout << "menor que (id < id)" << endl;
    }
    | idCallVarFun TOKEN_OP_LESS_EQUALS idCallVarFun {
        $$ = createBinaryNode(TOKEN_OP_LESS_EQUALS, $1, $3);
        //cout << "menor o igual (id <= id)" << endl;
    }
    | idCallVarFun TOKEN_OP_GREATER_EQUALS idCallVarFun {
        $$ = createBinaryNode(TOKEN_OP_GREATER_EQUALS, $1, $3);
        //cout << "mayor o igual (id >= id)" << endl;
    }
;

caracteres:
    string {
        $$ = $1;
        //cout << "constante string" << endl;
    }
    | character {
        $$ = $1;
        //cout << "constante caracter" << endl;
    }
;

concatenacion:
    concatenacion TOKEN_OP_PLUS number{
        $$ = createBinaryNode(TOKEN_OP_PLUS, $1, $3);
        //cout << "concatenacion: concat + elem" << endl;
    }
    | concatenacion TOKEN_OP_PLUS booleano{
        $$ = createBinaryNode(TOKEN_OP_PLUS, $1, $3);
        //cout << "concatenacion: concat + elem" << endl;
    }
    | concatenacion TOKEN_OP_PLUS caracteres{
        $$ = createBinaryNode(TOKEN_OP_PLUS, $1, $3);
        //cout << "concatenacion: concat + elem" << endl;
    }
    | concatenacion TOKEN_OP_PLUS idCallVarFun{
        $$ = createBinaryNode(TOKEN_OP_PLUS, $1, $3);
        //cout << "concatenacion: concat + elem" << endl;
    }
    | caracteres TOKEN_OP_PLUS number{
        $$ = createBinaryNode(TOKEN_OP_PLUS, $1, $3);
        //cout << "concatenacion: concat + elem" << endl;
    }
    | caracteres TOKEN_OP_PLUS booleano{
        $$ = createBinaryNode(TOKEN_OP_PLUS, $1, $3);
        //cout << "concatenacion: concat + elem" << endl;
    }
    | caracteres TOKEN_OP_PLUS idCallVarFun{
        $$ = createBinaryNode(TOKEN_OP_PLUS, $1, $3);
        //cout << "concatenacion: concat + elem" << endl;
    }
    | caracteres TOKEN_OP_PLUS caracteres{
        $$ = createBinaryNode(TOKEN_OP_PLUS, $1, $3);
        //cout << "concatenacion: concat + elem" << endl;
    }
    | number TOKEN_OP_PLUS concatenacion{
        $$ = createBinaryNode(TOKEN_OP_PLUS, $1, $3);
        //cout << "concatenacion: concat + elem" << endl;
    }
    | booleano TOKEN_OP_PLUS concatenacion{
        $$ = createBinaryNode(TOKEN_OP_PLUS, $1, $3);
        //cout << "concatenacion: concat + elem" << endl;
    }
    | idCallVarFun TOKEN_OP_PLUS concatenacion{
        $$ = createBinaryNode(TOKEN_OP_PLUS, $1, $3);
        //cout << "concatenacion: concat + elem" << endl;
    }
    | caracteres TOKEN_OP_PLUS concatenacion{
        $$ = createBinaryNode(TOKEN_OP_PLUS, $1, $3);
        //cout << "concatenacion: concat + elem" << endl;
    }
    | number TOKEN_OP_PLUS caracteres{
        $$ = createBinaryNode(TOKEN_OP_PLUS, $1, $3);
        //cout << "concatenacion: concat + elem" << endl;
    }
    | booleano TOKEN_OP_PLUS caracteres{
        $$ = createBinaryNode(TOKEN_OP_PLUS, $1, $3);
        //cout << "concatenacion: concat + elem" << endl;
    }
    | idCallVarFun TOKEN_OP_PLUS caracteres{
        $$ = createBinaryNode(TOKEN_OP_PLUS, $1, $3);
        //cout << "concatenacion: concat + elem" << endl;
    }
;

character:
    TOKEN_CHAR {
        $$ = createCharNode($1);
        //cout << "caracter: " << $1 << endl;
    }
;

string:
    TOKEN_STRING {
        $$ = createStringNode($1);
        //cout << "string: " << $1 << endl; 
    }
;

number:
    real {
        $$ = $1;
        //cout << "constante real" << endl;
    }
    | integer {
        $$ = $1;
        //cout << "constante entera" << endl;
    }
    | TOKEN_OP_MINUS number %prec UMINUS {
        $$ = createUnaryNode(TOKEN_OP_MINUS, $2);
        //cout << "cambio de signo a un numero" << endl;
    }
    | TOKEN_OP_MINUS idCallVarFun %prec UMINUS {
        $$ = createUnaryNode(TOKEN_OP_MINUS, $2);
        //cout << "cambio de signo a un identificador" << endl;  
    }
    | TOKEN_PAREN_OPEN number TOKEN_PAREN_CLOSE {
        $$ = $2;
        //cout << "numero entre parentesis" << endl;  
    }
    | number TOKEN_OP_PLUS number {
        $$ = createBinaryNode(TOKEN_OP_PLUS, $1, $3);
        //cout << "suma entre numeros" << endl;  
    }
    | number TOKEN_OP_MINUS number {
        $$ = createBinaryNode(TOKEN_OP_MINUS, $1, $3);
        //cout << "resta entre numeros" << endl;  
    }
    | number TOKEN_OP_TIMES number {
        $$ = createBinaryNode(TOKEN_OP_TIMES, $1, $3);
        //cout << "multiplicacion entre numeros" << endl;  
    }
    | number TOKEN_OP_DIVIDE number {
        $$ = createBinaryNode(TOKEN_OP_DIVIDE, $1, $3);
        //cout << "division entre numeros" << endl;  
    }
    | number TOKEN_OP_RESIDUO number {
        $$ = createBinaryNode(TOKEN_OP_RESIDUO, $1, $3);
        //cout << "modulo entre numeros" << endl;  
    }
    | number TOKEN_OP_PLUS idCallVarFun {
        $$ = createBinaryNode(TOKEN_OP_PLUS, $1, $3);
        //cout << "suma numero + identificador" << endl;  
    }
    | number TOKEN_OP_MINUS idCallVarFun {
        $$ = createBinaryNode(TOKEN_OP_MINUS, $1, $3);
        //cout << "resta numero - identificador" << endl;  
    }
    | number TOKEN_OP_TIMES idCallVarFun {
        $$ = createBinaryNode(TOKEN_OP_TIMES, $1, $3);
        //cout << "multiplicacion numero * identificador" << endl;  
    }
    | number TOKEN_OP_DIVIDE idCallVarFun {
        $$ = createBinaryNode(TOKEN_OP_DIVIDE, $1, $3);
        //cout << "division numero / identificador" << endl;  
    }
    | number TOKEN_OP_RESIDUO idCallVarFun {
        $$ = createBinaryNode(TOKEN_OP_RESIDUO, $1, $3);
        //cout << "modulo numero % identificador" << endl;  
    }
    | idCallVarFun TOKEN_OP_PLUS number {
        $$ = createBinaryNode(TOKEN_OP_PLUS, $1, $3);
        //cout << "suma identificador + numero" << endl;  
    }
    | idCallVarFun TOKEN_OP_MINUS number {
        $$ = createBinaryNode(TOKEN_OP_MINUS, $1, $3);
        //cout << "resta identificador - numero" << endl;  
    }
    | idCallVarFun TOKEN_OP_TIMES number {
        $$ = createBinaryNode(TOKEN_OP_TIMES, $1, $3);
        //cout << "multiplicacion identificador * numero" << endl;  
    }
    | idCallVarFun TOKEN_OP_DIVIDE number {
        $$ = createBinaryNode(TOKEN_OP_DIVIDE, $1, $3);
        //cout << "division identificador / numero" << endl;  
    }
    | idCallVarFun TOKEN_OP_RESIDUO number {
        $$ = createBinaryNode(TOKEN_OP_RESIDUO, $1, $3);
        //cout << "modulo identificador % numero" << endl;  
    }
    | idCallVarFun TOKEN_OP_PLUS idCallVarFun {
        $$ = createBinaryNode(TOKEN_OP_PLUS, $1, $3);
        //cout << "suma entre identificadores" << endl;  
    }
    | idCallVarFun TOKEN_OP_MINUS idCallVarFun {
        $$ = createBinaryNode(TOKEN_OP_MINUS, $1, $3);
        //cout << "resta entre identificadores" << endl;  
    }
    | idCallVarFun TOKEN_OP_TIMES idCallVarFun {
        $$ = createBinaryNode(TOKEN_OP_TIMES, $1, $3);
        //cout << "multiplicacion entre identificadores" << endl;  
    }
    | idCallVarFun TOKEN_OP_DIVIDE idCallVarFun {
        $$ = createBinaryNode(TOKEN_OP_DIVIDE, $1, $3);
        //cout << "division entre identificadores" << endl;  
    }
    | idCallVarFun TOKEN_OP_RESIDUO idCallVarFun {
        $$ = createBinaryNode(TOKEN_OP_RESIDUO, $1, $3);
        //cout << "modulo entre identificadores" << endl;  
    }
;

integer:
    TOKEN_INT {
        $$ = createIntNode($1);
        //cout << "entero: " << $1 << endl;         
    }
;

real:
    TOKEN_REAL {
        $$ = createRealNode($1);
        //cout << "real: " << $1 << endl;         
    }
;

idCallVarFun:
    TOKEN_ID {
        $$ = createIdNode($1);
        //cout << "identificador: " << $1 << endl;
    }
    | func_call {
        $$ = $1;
        //cout << "llamada a funcion" << endl;
    }
    | TOKEN_ID TOKEN_CORCH_OPEN expresion TOKEN_CORCH_CLOSE {
        $$ = createArrayAccessNode($1, $3);
    }
;

func_call:
    TOKEN_ID parentesis_simple {
        $$ = createFuncCallNode($1, NULL);
        //cout << "funcion sin parametros: " << $1 << endl; 
    }
    | TOKEN_ID parentesis_group {
        $$ = createFuncCallNode($1, $2);
        //cout << "funcion con parametros: " << $1 << endl; 
    }
;

parentesis_group:
    TOKEN_PAREN_OPEN parentesis_list TOKEN_PAREN_CLOSE {
        $$ = $2;
        //cout << "grupo de parametros" << endl; 
    }
;

parentesis_list:
    parentesis_list TOKEN_COMMA parSimple {
        addSibling($1, $3);
        $$ = $1;
        //cout << "nuevo parametro añadido" << endl; 
    }
    | parSimple {
        $$ = $1;
        //cout << "primer parametro" << endl; 
    }
;

parSimple:
    expresion {
        $$ = $1;
        //cout << "parametro: identificador" << endl; 
    }
;

%%
int error_count = 0;
void yyerror(const char *s){
    error_count++;

    cerr << "Error linea " << line_number 
        << ", columna " << column_number 
        << ": " << s << endl;

    if (error_count >= 10) {
        cerr << "Demasiados errores, abortando analisis." << endl;
        exit(1);
    }
}