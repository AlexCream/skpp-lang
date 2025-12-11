%{
#include <stdlib.h>
#include <stdio.h>
#include <iostream>
#include <string>

using namespace std;

int yylex();
void yyerror(const char *s);

int identacion = 0;
extern int line_number;
extern int column_number;
%}

%union{
    int valor_entero;
    bool valor_booleano;
    double valor_real;
    char valor_caracter;
    char *valor_cadena;
}

%token TOKEN_IO_OUT
%token TOKEN_IO_IN
%token TOKEN_BREAK
%token TOKEN_ID
%token TOKEN_END
%token TOKEN_START
%token TOKEN_COMMA
%token TOKEN_VAR
%token TOKEN_TYPE_BOOL
%token TOKEN_TYPE_INT
%token TOKEN_TYPE_REAL
%token TOKEN_TYPE_CHAR
%token TOKEN_TYPE_STRING
%token TOKEN_STRUCT
%token TOKEN_FUNC
%token TOKEN_FUNC_VOID
%token TOKEN_FUNC_RETURN
%token TOKEN_CMP_IF
%token TOKEN_CMP_ELSE
%token TOKEN_CMP_SWITCH
%token TOKEN_CMP_CASE
%token TOKEN_CMP_DEFAULT
%token TOKEN_REC_WHILE
%token TOKEN_REC_FOR
%token TOKEN_REC_DO
%token <valor_booleano> TOKEN_TRUE
%token <valor_booleano> TOKEN_FALSE
%token <valor_real> TOKEN_REAL
%token <valor_entero> TOKEN_INT
%token <valor_caracter> TOKEN_CHAR
%token <valor_cadena> TOKEN_STRING
%token TOKEN_OP_EQUALS
%token TOKEN_OP_NOT_EQUALS
%token TOKEN_OP_LESS_EQUALS
%token TOKEN_OP_GREATER_EQUALS
%token TOKEN_OP_LESS
%token TOKEN_OP_GREATER
%token TOKEN_OP_AND
%token TOKEN_OP_OR
%token TOKEN_OP_NOT
%token TOKEN_OP_ASIGN
%token TOKEN_OP_PLUS
%token TOKEN_OP_MINUS
%token TOKEN_OP_TIMES
%token TOKEN_OP_DIVIDE
%token TOKEN_OP_RESIDUO
%token TOKEN_PAREN_OPEN
%token TOKEN_PAREN_CLOSE
%token TOKEN_CORCH_OPEN
%token TOKEN_CORCH_CLOSE
%token TOKEN_LLAVE_OPEN
%token TOKEN_LLAVE_CLOSE

%%

expresion : TOKEN_TRUE
| TOKEN_FALSE
| TOKEN_INT
| TOKEN_REAL
| TOKEN_CHAR
| TOKEN_STRING
| expresion TOKEN_OP_PLUS expresion
| expresion TOKEN_OP_MINUS expresion
| expresion TOKEN_OP_TIMES expresion
| expresion TOKEN_OP_DIVIDE expresion
| expresion TOKEN_OP_RESIDUO expresion
| expresion TOKEN_OP_EQUALS expresion
| expresion TOKEN_OP_NOT_EQUALS expresion
| expresion TOKEN_OP_LESS_EQUALS expresion
| expresion TOKEN_OP_GREATER_EQUALS expresion
| expresion TOKEN_OP_LESS expresion
| expresion TOKEN_OP_GREATER expresion
| expresion TOKEN_OP_AND expresion
| expresion TOKEN_OP_OR expresion
| expresion TOKEN_OP_NOT expresion
| TOKEN_PAREN_OPEN expresion TOKEN_PAREN_CLOSE
| TOKEN_CORCH_OPEN expresion TOKEN_CORCH_CLOSE
| TOKEN_LLAVE_OPEN expresion TOKEN_LLAVE_CLOSE
| TOKEN_ID TOKEN_OP_ASIGN expresion

%%

void yyerror(const char *s){
    cerr << "Error de sintaxis en linea " << line_number << ", columna " << column_number << ": " << s << endl;
    exit(1);
}