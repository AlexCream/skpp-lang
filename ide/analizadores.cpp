#include "analizadores.h"
#include "qlogging.h"
#include <FlexLexer.h>
#include <QDebug>
#include <sstream>

analizadores::analizadores(){}

analizadores* current_analizador = nullptr;

std::vector<Token> analizadores::lexico(const std::string& Texto) {
    tablaTokens.clear();
    std::istringstream input_stream(Texto);

    yyFlexLexer lexer(&input_stream);

    current_analizador = this;

    lexer.yylex();

    current_analizador = nullptr;
    return tablaTokens;
}
