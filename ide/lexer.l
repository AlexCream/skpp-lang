%option noyywrap
%option c++

%{
#include <iostream>
#include <string>
#include "analizadores.h"
extern analizadores* current_analizador;
using namespace std;

int lineaActual = 1;
%}

STRING  \"([^\\\"]|\\.)*\"
REAL     [0-9]+\.[0-9]+
NUMBER   [0-9]+
END ";"
ID  [a-zA-Z_][a-zA-Z0-9_]*
SKIBIDI [Ss][Kk][Ii][Bb][Ii][Dd][Ii]
KEYWORD (if|else|while|do|for|switch|case|default|break)
ESTADOPROTECCION (public|private|protected)
ESTRUCTURAS (class|struct)
TIPOSDEDATOS (int|float|double|char|string)
FUNCTION (funk|return|void)

%%

{SKIBIDI}   {current_analizador->tablaTokens.push_back({"skibidi", "https://www.youtube.com/watch?v=tzD9OxAHtzU&list=PLMbdQkJ_UPvtVssWTSn5KA62KauOVhzml", lineaActual});}

{KEYWORD}  { current_analizador->tablaTokens.push_back({"keyword", yytext, lineaActual});}

{ESTADOPROTECCION}    {current_analizador->tablaTokens.push_back({"protection", yytext, lineaActual});}

{ESTRUCTURAS}    {current_analizador->tablaTokens.push_back({"structure", yytext, lineaActual});}

{FUNCTION}    {current_analizador->tablaTokens.push_back({"structure", yytext, lineaActual});}

"{" {current_analizador->tablaTokens.push_back({"in_struct", yytext, lineaActual});}

"}" {current_analizador->tablaTokens.push_back({"end_struct", yytext, lineaActual});}

"(" {current_analizador->tablaTokens.push_back({"in_params", yytext, lineaActual});}

")" {current_analizador->tablaTokens.push_back({"end_params", yytext, lineaActual});}

":" {current_analizador->tablaTokens.push_back({"inicio", yytext, lineaActual});}

{TIPOSDEDATOS}    {current_analizador->tablaTokens.push_back({"tipodedato", yytext, lineaActual});}

{REAL}  {current_analizador->tablaTokens.push_back({"real", yytext, lineaActual});}

{NUMBER}    {current_analizador->tablaTokens.push_back({"integer", yytext, lineaActual});}

{STRING}    {current_analizador->tablaTokens.push_back({"string", yytext, lineaActual});}

"&&"    {current_analizador->tablaTokens.push_back({"op_and", yytext, lineaActual});}

"||"    {current_analizador->tablaTokens.push_back({"op_or", yytext, lineaActual});}

"=="    {current_analizador->tablaTokens.push_back({"op_igual", yytext, lineaActual});}

"!="    {current_analizador->tablaTokens.push_back({"op_diferente", yytext, lineaActual});}

">="    {current_analizador->tablaTokens.push_back({"op_mayor_igual", yytext, lineaActual});}

"<="    {current_analizador->tablaTokens.push_back({"op_menor_igual", yytext, lineaActual});}

"+" {current_analizador->tablaTokens.push_back({"op_suma", yytext, lineaActual});}

"-" {current_analizador->tablaTokens.push_back({"op_resta", yytext, lineaActual});}

"*" {current_analizador->tablaTokens.push_back({"op_mult", yytext, lineaActual});}

"/" {current_analizador->tablaTokens.push_back({"op_div", yytext, lineaActual});}

"=" {current_analizador->tablaTokens.push_back({"op_asignacion", yytext, lineaActual});}

">" {current_analizador->tablaTokens.push_back({"op_mayor", yytext, lineaActual});}

"<" {current_analizador->tablaTokens.push_back({"op_menor", yytext, lineaActual});}

"!" {current_analizador->tablaTokens.push_back({"op_not", yytext, lineaActual});}

{END}   {current_analizador->tablaTokens.push_back({"endln", yytext, lineaActual});}

{ID}    {current_analizador->tablaTokens.push_back({"id", yytext, lineaActual});}

[ \t]+  {;}

\n  {lineaActual++; }

.   {current_analizador->tablaTokens.push_back({"Desconocido", yytext, lineaActual}); }
%%
