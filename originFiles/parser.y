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
}

/* TOKENS SIN VALOR */
%token TOKEN_IO_OUT TOKEN_IO_IN
%token TOKEN_BREAK
%token TOKEN_END TOKEN_START
%token TOKEN_COMMA TOKEN_DOT
%token TOKEN_VAR
%token TOKEN_TYPE_BOOL TOKEN_TYPE_INT TOKEN_TYPE_REAL TOKEN_TYPE_CHAR TOKEN_TYPE_STRING
%token TOKEN_FUNC TOKEN_FUNC_VOID TOKEN_FUNC_RETURN
%token TOKEN_CMP_IF TOKEN_CMP_ELSE
%token TOKEN_CMP_SWITCH TOKEN_CMP_CASE TOKEN_CMP_DEFAULT
%token TOKEN_REC_WHILE TOKEN_REC_FOR TOKEN_REC_DO

/*OPERADORES*/

/*ARITMETICOS*/
%token TOKEN_OP_TIMES TOKEN_OP_DIVIDE TOKEN_OP_RESIDUO
%token TOKEN_OP_PLUS TOKEN_OP_MINUS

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
%%

programa: 
    lista_estructuras {
        cout << "programa" << endl;
    }
;

lista_estructuras:
    lista_estructuras estructura {
        cout << "Estructura nueva añadida a la inicial" << endl;
    }
    | estructura {
        cout << "Estructura inicial" << endl;
    }
;

estructura:
    declaration_function {
        cout << "Declaracion de funcion" << endl;
    }
    | lista_instrucciones {
        cout << "Lista de instrucciones" << endl;
    }
;

lista_instrucciones:
    lista_instrucciones instruccion {
        cout << "Nueva instruccion añadida" << endl;
    }
    | instruccion {
        cout << "Instruccion" << endl;
    }
;

declaration_function:
    TOKEN_FUNC TOKEN_ID complex_var_group simple_key {
        cout << "Proto metodo" << endl;
    }
    | TOKEN_FUNC TOKEN_ID complex_var_group bloque {
        cout << "Metodo" << endl;
    }
    | TOKEN_FUNC tipo TOKEN_ID complex_var_group simple_key {
        cout << "Proto funcion" << endl;
    }
    | TOKEN_FUNC tipo TOKEN_ID complex_var_group bloque {
        cout << "Funcion" << endl;
    }
;

instruccion:
    semiInstruction {
        cout << "Semiinstruccion" << endl;
    }
;

semiInstruction:
    expresion TOKEN_END {
        cout << "expresion" << endl;
    }
    func_call TOKEN_END {
        cout << "llamada a funcion" << endl;
    }
;

complex_var_group:
    TOKEN_PAREN_OPEN complex_var_list TOKEN_PAREN_CLOSE{
        cout << "Grupo de variables" << endl;
    }
    | parentesis_simple {
        cout << "Parentesis vacio" << endl;
    }

complex_var_list:
    complex_var_list TOKEN_COMMA variable_simple {
        cout << "Nueva variable añadida" << endl;     
    }
    | variable_simple {
        cout << "Nueva variable simple" << endl;     
    }
;

variable_simple:
    tipo TOKEN_ID {
        cout << $2 << endl;        
    }
;

tipo:
    TOKEN_TYPE_INT {
        cout << "Tipo entero" << endl;
    }
    | TOKEN_TYPE_REAL {
        cout << "Tipo real" << endl;
    }
    | TOKEN_TYPE_BOOL {
        cout << "Tipo booleano" << endl;
    }
    | TOKEN_TYPE_STRING {
        cout << "Tipo string" << endl;
    }
    | TOKEN_TYPE_CHAR {
        cout << "Tipo caracter" << endl;
    }
;

parentesis_simple:
    TOKEN_PAREN_OPEN TOKEN_PAREN_CLOSE {
        cout << "parentesis_simple" << endl;
    }
;

bloque:
    TOKEN_LLAVE_OPEN lista_instrucciones TOKEN_LLAVE_CLOSE {
        cout << "bloque" << endl;
    }
;

simple_key:
    TOKEN_LLAVE_OPEN TOKEN_LLAVE_CLOSE {
        cout << "bloque vacio" << endl;
    }
;

expresion:
    number {
        cout << "numeria" << endl;
    }
    booleano{
        cout << "booleana" << endl;
    }
    caracteres{
        cout << "caracteres" << endl;
    }
;

number:
    real {
        cout << "constante real" << endl;
    }
    | integer {
        cout << "constante entera" << endl;
    }
    | TOKEN_OP_MINUS number {
        cout << "cambio de signo a un numero" << endl;
    }
    | TOKEN_OP_MINUS idCallVarFun {
        cout << "cambio de signo a un identificador" << endl;  
    }
    | TOKEN_PAREN_OPEN number TOKEN_PAREN_CLOSE {
        cout << "entre parentesis" << endl;  
    }
    | number opAritmeticos number {
        cout << "entre numeros" << endl;  
    }
    | number opAritmeticos idCallVarFun {
        cout << "entre numero y funcion" << endl;  
    }
    | idCallVarFun opAritmeticos number {
        cout << "entre funcion y numero" << endl;  
    }
    | idCallVarFun opAritmeticos idCallVarFun {
        cout << "entre funciones" << endl;  
    }
;

opAritmeticos:
    TOKEN_OP_RESIDUO {
        cout << "residuo de division" << endl;  
    }
    | TOKEN_OP_DIVIDE {
        cout << "division" << endl;  
    }
    | TOKEN_OP_TIMES {
        cout << "multiplicacion" << endl;  
    }
    |  TOKEN_OP_PLUS {
        cout << "suma" << endl;  
    }
    | TOKEN_OP_MINUS {
        cout << "resta" << endl;  
    }
;

idCallVarFun:
    TOKEN_ID {
        cout << "identificador" << endl; 
    }
    | func_call {
        cout << "llamada a funcion" << endl; 
    }
;

func_call:
    TOKEN_ID parentesis_simple {
        cout << "funcion simple" << endl; 
    }
    | TOKEN_ID parentesis_simple {
        cout << "funcion con parametros" << endl; 
    }
;


%%

void yyerror(const char *s){
    cerr << "Error de sintaxis en linea " << line_number << ", columna " << column_number << ": " << s << endl;
    exit(1);
}