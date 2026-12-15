#include "ast.h"
#include "helpers.h"
#include "parser.tab.h"

const char* getOperatorName(int op) {
    // Estos valores dependen de cómo Bison asignó los números
    // Puedes verificarlos en parser.tab.h
    switch(op) {
        // Aritméticos
        case TOKEN_OP_PLUS: return "+";      // TOKEN_OP_PLUS
        case TOKEN_OP_MINUS: return "-";      // TOKEN_OP_MINUS
        case TOKEN_OP_TIMES: return "*";      // TOKEN_OP_TIMES
        case TOKEN_OP_DIVIDE: return "/";      // TOKEN_OP_DIVIDE
        case TOKEN_OP_RESIDUO: return "%";      // TOKEN_OP_RESIDUO
        
        // Incremento/Decremento (ajusta estos números según tu parser.tab.h)
        case TOKEN_OP_INCREMENT: return "++";     // TOKEN_OP_INCREMENT
        case TOKEN_OP_DECREMENT: return "--";     // TOKEN_OP_DECREMENT
        
        // Lógicos
        case TOKEN_OP_AND: return "&&";     // TOKEN_OP_AND
        case TOKEN_OP_OR: return "||";     // TOKEN_OP_OR
        case TOKEN_OP_NOT: return "!";      // TOKEN_OP_NOT
        
        // Relacionales
        case TOKEN_OP_EQUALS: return "==";     // TOKEN_OP_EQUALS
        case TOKEN_OP_NOT_EQUALS: return "!=";     // TOKEN_OP_NOT_EQUALS
        case TOKEN_OP_LESS: return "<";      // TOKEN_OP_LESS
        case TOKEN_OP_GREATER: return ">";      // TOKEN_OP_GREATER
        case TOKEN_OP_LESS_EQUALS: return "<=";     // TOKEN_OP_LESS_EQUALS
        case TOKEN_OP_GREATER_EQUALS: return ">=";     // TOKEN_OP_GREATER_EQUALS
        
        default: 
            return "UNKNOWN_OP";
    }
}