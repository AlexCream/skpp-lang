#ifndef ANALIZADORES_H
#define ANALIZADORES_H

#include <string>
#include <vector>

// 1. Define la estructura Token.
struct Token {
    std::string tipo;
    std::string lexema;
    int linea;
};

class analizadores
{
public:
    analizadores();
    ~analizadores();

    std::vector<Token> lexico(const std::string& Texto);

    std::vector<Token> tablaTokens;
};

#endif // ANALIZADORES_H
