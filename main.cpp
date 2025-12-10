#include <iostream>
#include <vector>
#include <string>
#include <tuple>
#include <fstream>
#include <iomanip> // Para std::setw

// Declaraciones de variables y funciones que Flex exportará.
// Estas se encuentran definidas en el lexer.l y su .cpp generado.
extern std::vector<std::tuple<int, std::string, std::string, int, int>> TOKENS;
extern bool lex_error;
extern std::string lex_error_msg;
extern FILE* yyin;

// La función principal del analizador léxico generada por Flex.
extern int yylex();

int main(int argc, char* argv[]) {
    // 1. Validar que se pasó un archivo como argumento.
    if (argc != 2) {
        std::cerr << "Uso: " << argv[0] << " <archivo_de_entrada>" << std::endl;
        return 1;
    }

    // 2. Intentar abrir el archivo.
    yyin = fopen(argv[1], "r");
    if (!yyin) {
        std::cerr << "Error: No se pudo abrir el archivo '" << argv[1] << "'" << std::endl;
        return 1;
    }

    // 3. Invocar al analizador léxico.
    yylex();

    // 4. Comprobar si hubo un error léxico.
    if (lex_error) {
        std::cerr << lex_error_msg << std::endl;
        fclose(yyin);
        return 1;
    }

    // 5. Si no hubo errores, imprimir el vector de tokens.
    std::cout << std::left << std::setw(10) << "CODIGO" << std::setw(25) << "TOKEN" << std::setw(20) << "LEXEMA" << std::setw(10) << "LINEA" << std::setw(10) << "COLUMNA" << std::endl;
    std::cout << std::string(75, '-') << std::endl;
    for (const auto& token : TOKENS) {
        std::cout << std::left << std::setw(10) << std::get<0>(token) << std::setw(25) << std::get<1>(token) << std::setw(20) << std::get<2>(token) << std::setw(10) << std::get<3>(token) << std::setw(10) << std::get<4>(token) << std::endl;
    }

    fclose(yyin);
    return 0;
}