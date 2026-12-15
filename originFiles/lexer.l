%{
    #include <stdlib.h>
    #include <stdio.h>
    #include <iostream>
    #include <string>
    #include "ast.h"
    #include "parser.tab.h"
    extern int error_count;

    using namespace std;
    int line_number = 1;
    int column_number = 1;
%}
%option noyywrap
%%
"scan" {
    column_number += yyleng;
    return TOKEN_IO_IN;
}

"println" {
    column_number += yyleng;
    return TOKEN_IO_OUT_JMPLN;
}

"print" {
    column_number += yyleng;
    return TOKEN_IO_OUT;
}

"exit" {
    column_number += yyleng;
    return TOKEN_EXIT;
}

"main" {
    column_number += yyleng;
    return TOKEN_MAIN;
}

"break" {
    column_number += yyleng;
    return TOKEN_BREAK;
}

[A-Z_][A-Z0-9_]* {
    column_number += yyleng;
    yylval.valor_cadena = strdup(yytext);
    return TOKEN_ID;
}

";" {
    column_number += yyleng;
    return TOKEN_END;
}

":" {
    column_number += yyleng;
    return TOKEN_START;
}

"," {
    column_number += yyleng;
    return TOKEN_COMMA;
}

"." {
    column_number += yyleng;
    return TOKEN_DOT;
}

"var" {
    column_number += yyleng;
    return TOKEN_VAR;
}

"bool" {
    column_number += yyleng;
    return TOKEN_TYPE_BOOL;
}

"int" {
    column_number += yyleng;
    return TOKEN_TYPE_INT;
}

"real" {
    column_number += yyleng;
    return TOKEN_TYPE_REAL;
}

"char" {
    column_number += yyleng;
    return TOKEN_TYPE_CHAR;
}

"string" {
    column_number += yyleng;
    return TOKEN_TYPE_STRING;
}

"func" {
    column_number += yyleng;
    return TOKEN_FUNC;
}

"return" {
    column_number += yyleng;
    return TOKEN_FUNC_RETURN;
}

"if" {
    column_number += yyleng;
    return TOKEN_CMP_IF;
}

"else" {
    column_number += yyleng;
    return TOKEN_CMP_ELSE;
}

"switch" {
    column_number += yyleng;
    return TOKEN_CMP_SWITCH;
}

"case" {
    column_number += yyleng;
    return TOKEN_CMP_CASE;
}

"default" {
    column_number += yyleng;
    return TOKEN_CMP_DEFAULT;
}

"while" {
    column_number += yyleng;
    return TOKEN_REC_WHILE;
}

"for" {
    column_number += yyleng;
    return TOKEN_REC_FOR;
}

"do" {
    column_number += yyleng;
    return TOKEN_REC_DO;
}

"true" {
    column_number += yyleng;
    yylval.valor_booleano = true;
    return TOKEN_TRUE;
}

"false" {
    column_number += yyleng;
    yylval.valor_booleano = false;
    return TOKEN_FALSE;
}

[0-9]+\.[0-9]+ {
    column_number += yyleng;
    yylval.valor_real = atof(yytext);
    return TOKEN_REAL;
}

[0-9]+ {
    column_number += yyleng;
    yylval.valor_entero = atoi(yytext);
    return TOKEN_INT;
}

\'([^\\\n]|\\.)\' {
    column_number += yyleng;
    yylval.valor_caracter = yytext[1];
    return TOKEN_CHAR;
}

\"([^\\\n\"]|\\.)*\" {
    column_number += yyleng;
    yylval.valor_cadena = strdup(yytext);
    return TOKEN_STRING;
}

"==" {
    column_number += yyleng;
    return TOKEN_OP_EQUALS;
}

"!=" {
    column_number += yyleng;
    return TOKEN_OP_NOT_EQUALS;
}

"<=" {
    column_number += yyleng;
    return TOKEN_OP_LESS_EQUALS;
}

">=" {
    column_number += yyleng;
    return TOKEN_OP_GREATER_EQUALS;
}

"&&" {
    column_number += yyleng;
    return TOKEN_OP_AND;
}

"||" {
    column_number += yyleng;
    return TOKEN_OP_OR;
}

"=" {
    column_number += yyleng;
    return TOKEN_OP_ASIGN;
}

"++" {
    column_number += yyleng;
    return TOKEN_OP_INCREMENT;
}

"--" {
    column_number += yyleng;
    return TOKEN_OP_DECREMENT;
}

"+" {
    column_number += yyleng;
    return TOKEN_OP_PLUS;
}

"-" {
    column_number += yyleng;
    return TOKEN_OP_MINUS;
}

"*" {
    column_number += yyleng;
    return TOKEN_OP_TIMES;
}

"/" {
    column_number += yyleng;
    return TOKEN_OP_DIVIDE;
}

"%" {
    column_number += yyleng;
    return TOKEN_OP_RESIDUO;
}

"<" {
    column_number += yyleng;
    return TOKEN_OP_LESS;
}

">" {
    column_number += yyleng;
    return TOKEN_OP_GREATER;
}

"!" {
    column_number += yyleng;
    return TOKEN_OP_NOT;
}

"(" {
    column_number += yyleng;
    return TOKEN_PAREN_OPEN;
}

")" {
    column_number += yyleng;
    return TOKEN_PAREN_CLOSE;
}

"[" {
    column_number += yyleng;
    return TOKEN_CORCH_OPEN;
}

"]" {
    column_number += yyleng;
    return TOKEN_CORCH_CLOSE;
}

"{" {
    column_number += yyleng;
    return TOKEN_LLAVE_OPEN;
}

"}" {
    column_number += yyleng;
    return TOKEN_LLAVE_CLOSE;
}

"//".* {
    column_number += yyleng;
}

\/\*([^*]|\*+[^/*])*\*+\/ {
    int len = yyleng;
    for (int i = 0; i < len; ++i) {
        if (yytext[i] == '\n') {
            line_number++;
            column_number = 1;
        } else {
            column_number++;
        }
    }
}

[ \t\r\f\v]+ { column_number += yyleng; }

\n { line_number++; column_number = 1; }

[A-Za-z_][A-Za-z0-9_]* {
    cerr << "Error linea " << line_number 
        << ", columna " << column_number 
        << ": lexyc error, identificador '" << yytext
        << "' contiene caracteres en minuscula. Los identificadores se deben declarar en MAYUSCULA" << endl;
    error_count++;
}

. {
    cerr << "Error lexico en linea" << line_number 
        << ", columna " << column_number 
        << ":  lexyc error, caracter invalido '" << yytext << endl;
    error_count++;
}

%%
