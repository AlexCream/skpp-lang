%{
#include <iostream>
#include <string>
#include <tuple>
#include <vector>
#include <cstdio>
// Si se usa Bison, puede añadirse "parser.tab.h" generado por bison.

// vector< tuple< CODIGO, TOKEN , lexema, linea, columna > >
std::vector<std::tuple<int, std::string, std::string, int, int>> TOKENS;

// Señalización de error léxico para que el driver pueda detectarlo
bool lex_error = false;
std::string lex_error_msg;

int line_number = 1;
int column_number = 1;

%}

%option noyywrap

%%
"scan" {
    TOKENS.emplace_back(0, "TOKEN_IO_IN", yytext, line_number, column_number);
    column_number += yyleng;
}

"print" {
    TOKENS.emplace_back(1, "TOKEN_IO_OUT", yytext, line_number, column_number);
    column_number += yyleng;
}

"break" {
    TOKENS.emplace_back(2, "TOKEN_END_BREAK", yytext, line_number, column_number);
    column_number += yyleng;
}

"SKIBIDI" { TOKENS.emplace_back(10, "TOKEN_SKIBIDI", yytext, line_number, column_number); column_number += yyleng;}

[A-Z_][A-Z0-9_]* {
    TOKENS.emplace_back(20, "TOKEN_ID", yytext, line_number, column_number);
    column_number += yyleng;
}

";" {
    TOKENS.emplace_back(30, "TOKEN_END", yytext, line_number, column_number);
    column_number += yyleng;
}

":" {
    TOKENS.emplace_back(31, "TOKEN_START", yytext, line_number, column_number);
    column_number += yyleng;
}

"," {
    TOKENS.emplace_back(32, "TOKEN_START", yytext, line_number, column_number);
    column_number += yyleng;
}

"var" {
    TOKENS.emplace_back(40, "TOKEN_VAR", yytext, line_number, column_number);
    column_number += yyleng;
}

"bool" {
    TOKENS.emplace_back(41, "TOKEN_TYPE_BOOL", yytext, line_number, column_number);
    column_number += yyleng;
}

"int" {
    TOKENS.emplace_back(42, "TOKEN_TYPE_INT", yytext, line_number, column_number);
    column_number += yyleng;
}

"real" {
    TOKENS.emplace_back(43, "TOKEN_TYPE_REAL", yytext, line_number, column_number);
    column_number += yyleng;
}

"char" {
    TOKENS.emplace_back(44, "TOKEN_TYPE_CHAR", yytext, line_number, column_number);
    column_number += yyleng;
}

"string" {
    TOKENS.emplace_back(45, "TOKEN_TYPE_STRING", yytext, line_number, column_number);
    column_number += yyleng;
}

"struct" {
    TOKENS.emplace_back(50, "TOKEN_STRUCT", yytext, line_number, column_number);
    column_number += yyleng;
}

"func" {
    TOKENS.emplace_back(60, "TOKEN_FUNC", yytext, line_number, column_number);
    column_number += yyleng;
}

"void" {
    TOKENS.emplace_back(61, "TOKEN_FUNC_VOID", yytext, line_number, column_number);
    column_number += yyleng;
}

"return" {
    TOKENS.emplace_back(62, "TOKEN_FUNC_RETURN", yytext, line_number, column_number);
    column_number += yyleng;
}

"if" {
    TOKENS.emplace_back(70, "TOKEN_CMP_IF", yytext, line_number, column_number);
    column_number += yyleng;
}

"else" {
    TOKENS.emplace_back(71, "TOKEN_CMP_ELSE", yytext, line_number, column_number);
    column_number += yyleng;
}

"switch" {
    TOKENS.emplace_back(80, "TOKEN_CMP_SWITCH", yytext, line_number, column_number);
    column_number += yyleng;
}

"case" {
    TOKENS.emplace_back(81, "TOKEN_CMP_CASE", yytext, line_number, column_number);
    column_number += yyleng;
}

"default" {
    TOKENS.emplace_back(82, "TOKEN_CMP_DEFAULT", yytext, line_number, column_number);
    column_number += yyleng;
}

"while" {
    TOKENS.emplace_back(90, "TOKEN_REC_WHILE", yytext, line_number, column_number);
    column_number += yyleng;
}

"for" {
    TOKENS.emplace_back(91, "TOKEN_REC_FOR", yytext, line_number, column_number);
    column_number += yyleng;
}

"do" {
    TOKENS.emplace_back(92, "TOKEN_REC_DO", yytext, line_number, column_number);
    column_number += yyleng;
}

"true" {
    TOKENS.emplace_back(100, "TOKEN_TRUE", yytext, line_number, column_number);
    column_number += yyleng;
}

"false" {
    TOKENS.emplace_back(101, "TOKEN_FALSE", yytext, line_number, column_number);
    column_number += yyleng;
}

[0-9]+\.[0-9]+ {
    TOKENS.emplace_back(103, "TOKEN_REAL", yytext, line_number, column_number);
    column_number += yyleng;
}

[0-9]+ {
    TOKENS.emplace_back(102, "TOKEN_INT", yytext, line_number, column_number);
    column_number += yyleng;
}

\'([^\\\n]|\\.)\' {
    TOKENS.emplace_back(104, "TOKEN_CHAR", yytext, line_number, column_number);
    column_number += yyleng;
}

\"([^\\\n\"]|\\.)*\" {
    TOKENS.emplace_back(105, "TOKEN_STRING", yytext, line_number, column_number);
    column_number += yyleng;
}

"==" {
    TOKENS.emplace_back(120, "TOKEN_OP_EQUALS", yytext, line_number, column_number);
    column_number += yyleng;
}

"!=" {
    TOKENS.emplace_back(121, "TOKEN_OP_NOT_EQUALS", yytext, line_number, column_number);
    column_number += yyleng;
}

"<=" {
    TOKENS.emplace_back(122, "TOKEN_OP_LESS_EQUALS", yytext, line_number, column_number);
    column_number += yyleng;
}

">=" {
    TOKENS.emplace_back(123, "TOKEN_OP_GREATER_EQUALS", yytext, line_number, column_number);
    column_number += yyleng;
}

"&&" {
    TOKENS.emplace_back(131, "TOKEN_OP_AND", yytext, line_number, column_number);
    column_number += yyleng;
}

"||" {
    TOKENS.emplace_back(132, "TOKEN_OP_OR", yytext, line_number, column_number);
    column_number += yyleng;
}

"=" {
    TOKENS.emplace_back(110, "TOKEN_OP_ASIGN", yytext, line_number, column_number);
    column_number += yyleng;
}

"+" {
    TOKENS.emplace_back(111, "TOKEN_OP_PLUS", yytext, line_number, column_number);
    column_number += yyleng;
}

"-" {
    TOKENS.emplace_back(112, "TOKEN_OP_MINUS", yytext, line_number, column_number);
    column_number += yyleng;
}

"*" {
    TOKENS.emplace_back(113, "TOKEN_OP_TIMES", yytext, line_number, column_number);
    column_number += yyleng;
}

"/" {
    TOKENS.emplace_back(114, "TOKEN_OP_DIVIDE", yytext, line_number, column_number);
    column_number += yyleng;
}

"%" {
    TOKENS.emplace_back(115, "TOKEN_OP_RESIDUO", yytext, line_number, column_number);
    column_number += yyleng;
}

"<" {
    TOKENS.emplace_back(124, "TOKEN_OP_LESS", yytext, line_number, column_number);
    column_number += yyleng;
}

">" {
    TOKENS.emplace_back(125, "TOKEN_OP_GREATER", yytext, line_number, column_number);
    column_number += yyleng;
}

"!" {
    TOKENS.emplace_back(130, "TOKEN_OP_NOT", yytext, line_number, column_number);
    column_number += yyleng;
}

"(" {
    TOKENS.emplace_back(140, "TOKEN_PAREN_OPEN", yytext, line_number, column_number);
    column_number += yyleng;
}

")" {
    TOKENS.emplace_back(141, "TOKEN_PAREN_CLOSE", yytext, line_number, column_number);
    column_number += yyleng;
}

"[" {
    TOKENS.emplace_back(142, "TOKEN_CORCH_OPEN", yytext, line_number, column_number);
    column_number += yyleng;
}

"]" {
    TOKENS.emplace_back(143, "TOKEN_CORCH_CLOSE", yytext, line_number, column_number);
    column_number += yyleng;
}

"{" {
    TOKENS.emplace_back(144, "TOKEN_LLAVE_OPEN", yytext, line_number, column_number);
    column_number += yyleng;
}

"}" {
    TOKENS.emplace_back(145, "TOKEN_LLAVE_CLOSE", yytext, line_number, column_number);
    column_number += yyleng;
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
    lex_error = true;
    lex_error_msg = std::string("Error: Identifier '") + yytext
                    + "' contains lowercase letters. Variables must be in UPPERCASE at line "
                    + std::to_string(line_number) + ", column " + std::to_string(column_number);
    column_number += yyleng;
}

. {
    lex_error = true;
    lex_error_msg = std::string("Error: Invalid character '") + std::string(1, yytext[0])
                    + "' at line " + std::to_string(line_number) + ", column " + std::to_string(column_number);
    column_number++;
}

%%
