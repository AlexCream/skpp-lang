#include "semantic.h"
#include "parser.tab.h"
#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

extern int error_count;

// ─────────────────────────────────────────────
//  Helpers de errores y tipos
// ─────────────────────────────────────────────

static void semanticError(ASTNode* node, const string& msg) {
    cerr << "Error semantico en linea " << (node ? node->line : 0) << ": " << msg << endl;
    error_count++;
    if (error_count >= 10) {
        cerr << "Demasiados errores, abortando analisis." << endl;
        exit(1);
    }
}

static const char* typeName(DataType t) {
    switch (t) {
        case TYPE_VOID:   return "void";
        case TYPE_ERROR: return "error";
        case TYPE_INT:    return "int";
        case TYPE_REAL:   return "real";
        case TYPE_BOOL:   return "bool";
        case TYPE_CHAR:   return "char";
        case TYPE_STRING: return "string";
        case TYPE_CUSTOM: return "custom";
        default:          return "desconocido";
    }
}

static bool isNumeric(DataType t) { return t == TYPE_INT || t == TYPE_REAL; }

// ¿Se puede asignar 'expr' a una variable de tipo 'declared'?
// TYPE_VOID se usa como centinela de error → no cascadar.
static bool assignCompatible(DataType declared, DataType expr) {
    if (expr == TYPE_ERROR || declared == TYPE_VOID) return true;
    if (declared == expr) return true;
    if (declared == TYPE_REAL && expr == TYPE_INT) return true; // widening int→real
    return false;
}

// Calcula el tipo resultado de un operador binario.
// Retorna TYPE_VOID si los tipos son incompatibles con ese operador.
static DataType binaryResultType(DataType left, DataType right, int op) {
    if (left == TYPE_ERROR || right == TYPE_ERROR) return TYPE_ERROR;

    // Concatenación: + entre string/char y cualquier cosa → string
    if (op == TOKEN_OP_PLUS &&
        (left == TYPE_STRING || left == TYPE_CHAR ||
         right == TYPE_STRING || right == TYPE_CHAR)) {
        return TYPE_STRING;
    }

    // Aritméticos: +, -, *, /, % → requieren numérico
    if (op == TOKEN_OP_PLUS || op == TOKEN_OP_MINUS ||
        op == TOKEN_OP_TIMES || op == TOKEN_OP_DIVIDE ||
        op == TOKEN_OP_RESIDUO) {
        if (!isNumeric(left) || !isNumeric(right)) return TYPE_ERROR;
        return (left == TYPE_REAL || right == TYPE_REAL) ? TYPE_REAL : TYPE_INT;
    }

    // Relacionales: <, >, <=, >= → requieren numérico, resultado bool
    if (op == TOKEN_OP_LESS || op == TOKEN_OP_GREATER ||
        op == TOKEN_OP_LESS_EQUALS || op == TOKEN_OP_GREATER_EQUALS) {
        if (!isNumeric(left) || !isNumeric(right)) return TYPE_ERROR;
        return TYPE_BOOL;
    }

    // Igualdad: ==, != → tipos iguales o ambos numéricos
    if (op == TOKEN_OP_EQUALS || op == TOKEN_OP_NOT_EQUALS) {
        if (left == right) return TYPE_BOOL;
        if (isNumeric(left) && isNumeric(right)) return TYPE_BOOL;
        return TYPE_ERROR;
    }

    // Lógicos: &&, || → ambos deben ser bool
    if (op == TOKEN_OP_AND || op == TOKEN_OP_OR) {
        if (left != TYPE_BOOL || right != TYPE_BOOL) return TYPE_ERROR;
        return TYPE_BOOL;
    }

    return TYPE_ERROR;
}

// ─────────────────────────────────────────────
//  Tabla de símbolos
// ─────────────────────────────────────────────

void pushScoope(SymbolTable* tabla, char* name) {
    tabla->scopes.push_back(map<string, Symbol>());
}

void popScoope(SymbolTable* tabla) {
    tabla->scopes.pop_back();
}

Symbol* lookupCurrentScope(SymbolTable* tabla, char* name) {
    auto& scope = tabla->scopes.back();
    auto it = scope.find(name);
    if (it == scope.end()) return NULL;
    return &(it->second);
}

int insertSymbol(SymbolTable* tabla, Symbol symbol) {
    if (lookupCurrentScope(tabla, symbol.name) != NULL) return 0;
    tabla->scopes.back()[symbol.name] = symbol;
    return 1;
}

Symbol* lookupSymbol(SymbolTable* tabla, char* name) {
    for (auto it = tabla->scopes.rbegin(); it != tabla->scopes.rend(); ++it) {
        auto found = it->find(name);
        if (found != it->end()) return &(found->second);
    }
    return NULL;
}

// ─────────────────────────────────────────────
//  Helpers adicionales
// ─────────────────────────────────────────────

// Verifica si un bloque contiene al menos un NODE_RETURN (búsqueda en superficie)
static bool hasReturnStatement(ASTNode* node) {
    while (node) {
        if (node->type == NODE_RETURN) return true;
        if (node->type == NODE_IF) {
            if (hasReturnStatement(node->data.ifStmt.thenBranch)) return true;
        }
        if (node->type == NODE_WHILE || node->type == NODE_DO_WHILE) {
            if (hasReturnStatement(node->data.whileStmt.body)) return true;
        }
        if (node->type == NODE_FOR) {
            if (hasReturnStatement(node->data.forStmt.body)) return true;
        }
        node = node->next;
    }
    return false;
}

// ─────────────────────────────────────────────
//  Análisis semántico principal
// ─────────────────────────────────────────────

DataType analyzeNode(ASTNode* node, SymbolTable* table) {
    if (!node) return TYPE_VOID;

    ASTNode* current = node;
    DataType result = TYPE_VOID;
    
    while (current) {
        switch (current->type) {
            
            // ── LITERALES ─────────────────────────────────
            case NODE_INT:    result = TYPE_INT;    break;
            case NODE_REAL:   result = TYPE_REAL;   break;
            case NODE_BOOL:   result = TYPE_BOOL;   break;
            case NODE_CHAR:   result = TYPE_CHAR;   break;
            case NODE_STRING: result = TYPE_STRING; break;

            // ── IDENTIFICADOR ─────────────────────────────
            case NODE_ID: {
                Symbol* s = lookupSymbol(table, current->data.stringValue);
                if (!s) semanticError(current, string("'") + current->data.stringValue + "' no declarado");
                result = s ? s->dataType : TYPE_ERROR;
                break;
            }    

            // ── DECLARACIÓN DE VARIABLE ───────────────────
            case NODE_VAR_DECL: {
                if (lookupCurrentScope(table, current->data.varDecl.name)) {
                    semanticError(current, string("redeclaracion de '") + current->data.varDecl.name + "'");
                } else {
                    Symbol s = {current->data.varDecl.name, (char*)"", current->data.varDecl.type, VARIABLE, 0, NULL, 0};
                    insertSymbol(table, s);
                }
                if (current->data.varDecl.assignment) {
                    DataType initType = analyzeNode(current->data.varDecl.assignment, table);
                    DataType declType = current->data.varDecl.type;
                    if (!assignCompatible(declType, initType)) {
                        semanticError(current,
                            string("tipo incompatible en declaracion de '") + current->data.varDecl.name +
                            "': se esperaba '" + typeName(declType) +
                            "' pero se encontro '" + typeName(initType) + "'");
                    }
                }
                break;
            }
            
            // ── DECLARACIÓN DE ARRAY ──────────────────────
            case NODE_ARRAY_DECL: {
                // Extraer el tamaño si es un literal entero (para validar límites)
                int arrSize = (current->data.arrayDecl.size &&
                               current->data.arrayDecl.size->type == NODE_INT)
                              ? current->data.arrayDecl.size->data.intValue : 0;

                if (lookupCurrentScope(table, current->data.arrayDecl.name)) {
                    semanticError(current, string("redeclaracion de '") + current->data.arrayDecl.name + "'");
                } else {
                    Symbol s = {current->data.arrayDecl.name, (char*)"", current->data.arrayDecl.elemType, ARRAY, arrSize, NULL, 0};
                    insertSymbol(table, s);
                }
                // El tamaño debe ser entero
                DataType sizeType = analyzeNode(current->data.arrayDecl.size, table);
                if (sizeType != TYPE_VOID && sizeType != TYPE_INT && sizeType != TYPE_ERROR) {
                    semanticError(current,
                        string("el tamaño del array '") + current->data.arrayDecl.name + "' debe ser de tipo 'int'");
                }
                // Verificar tipo de cada elemento en la lista de inicialización
                if (current->data.arrayDecl.init) {
                    DataType elemType = current->data.arrayDecl.elemType;
                    ASTNode* elem = current->data.arrayDecl.init;
                    while (elem) {
                        ASTNode* savedNext = elem->next; // procesar un elemento a la vez
                        elem->next = NULL;
                        DataType elemInitType = analyzeNode(elem, table);
                        elem->next = savedNext;
                        if (!assignCompatible(elemType, elemInitType)) {
                            semanticError(current,
                                string("tipo incompatible en inicializacion de array '") + current->data.arrayDecl.name +
                                "': se esperaba '" + typeName(elemType) +
                                "' pero se encontro '" + typeName(elemInitType) + "'");
                        }
                        elem = savedNext;
                    }
                }
                break;
            }

            // ── ACCESO A ARRAY ────────────────────────────
            case NODE_ARRAY_ACCESS: {
                Symbol* s = lookupSymbol(table, current->data.arrayAccess.name);
                if (!s)
                    semanticError(current, string("'") + current->data.arrayAccess.name + "' no declarado");
                else if (s->symbolKind != ARRAY)
                    semanticError(current, string("'") + current->data.arrayAccess.name + "' no es un array");
                DataType idxType = analyzeNode(current->data.arrayAccess.index, table);
                if (idxType != TYPE_VOID && idxType != TYPE_INT && idxType != TYPE_ERROR) {
                    semanticError(current,
                        string("el indice de '") + current->data.arrayAccess.name + "' debe ser de tipo 'int'");
                }
                // Verificar acceso fuera de límites si el índice es un literal
                if (s && s->arraySize > 0 &&
                    current->data.arrayAccess.index &&
                    current->data.arrayAccess.index->type == NODE_INT) {
                    int idx = current->data.arrayAccess.index->data.intValue;
                    if (idx < 0 || idx >= s->arraySize) {
                        semanticError(current,
                            string("indice ") + to_string(idx) +
                            " fuera de los limites del array '" + current->data.arrayAccess.name +
                            "' (tamaño: " + to_string(s->arraySize) + ")");
                    }
                }
                result = s ? s->dataType : TYPE_ERROR;  // después
                break;
            }
        
            // ── ASIGNACIÓN A ARRAY ────────────────────────
            // (reutiliza arrayDecl: size=índice, init=valor asignado)
            case NODE_ARRAY_ASSIGN: {
                Symbol* s = lookupSymbol(table, current->data.arrayDecl.name);
                if (!s)
                    semanticError(current, string("'") + current->data.arrayDecl.name + "' no declarado");
                else if (s->symbolKind != ARRAY)
                    semanticError(current, string("'") + current->data.arrayDecl.name + "' no es un array");
                DataType idxType = analyzeNode(current->data.arrayDecl.size, table);
                if (idxType != TYPE_VOID && idxType != TYPE_INT && idxType != TYPE_ERROR) {
                    semanticError(current,
                        string("el indice de '") + current->data.arrayDecl.name + "' debe ser de tipo 'int'");
                }
                // Verificar acceso fuera de límites si el índice es un literal
                if (s && s->arraySize > 0 &&
                    current->data.arrayDecl.size &&
                    current->data.arrayDecl.size->type == NODE_INT) {
                    int idx = current->data.arrayDecl.size->data.intValue;
                    if (idx < 0 || idx >= s->arraySize) {
                        semanticError(current,
                            string("indice ") + to_string(idx) +
                            " fuera de los limites del array '" + current->data.arrayDecl.name +
                            "' (tamaño: " + to_string(s->arraySize) + ")");
                    }
                }
                DataType valType = analyzeNode(current->data.arrayDecl.init, table);
                if (s && !assignCompatible(s->dataType, valType)) {
                    semanticError(current,
                        string("tipo incompatible en asignacion a array '") + current->data.arrayDecl.name +
                        "': se esperaba '" + typeName(s->dataType) +
                        "' pero se encontro '" + typeName(valType) + "'");
                }
                break;
            }

            // ── ASIGNACIÓN DE VARIABLE ────────────────────
        case NODE_ASSIGN: {
            Symbol* s = lookupSymbol(table, current->data.assign.name);
            if (!s) semanticError(current, string("'") + current->data.assign.name + "' no declarado");
                DataType exprType = analyzeNode(current->data.assign.expression, table);
                if (s && !assignCompatible(s->dataType, exprType)) {
                    semanticError(current,
                        string("tipo incompatible en asignacion a '") + current->data.assign.name +
                        "': se esperaba '" + typeName(s->dataType) +
                        "' pero se encontro '" + typeName(exprType) + "'");
                }
                break;
            }

            // ── OPERACIÓN BINARIA ─────────────────────────
            case NODE_BINARY_OP: {
                DataType leftType  = analyzeNode(current->data.binOp.left,  table);
                DataType rightType = analyzeNode(current->data.binOp.right, table);
                DataType res = binaryResultType(leftType, rightType, current->data.binOp.op);
                if (res == TYPE_ERROR && leftType != TYPE_ERROR && rightType != TYPE_ERROR){
                    semanticError(current,
                    string("operacion invalida entre tipos '") +
                    typeName(leftType) + "' y '" + typeName(rightType) + "'");
                }
                result = res;
                break;
            }

            // ── OPERACIÓN UNARIA ──────────────────────────
            case NODE_UNARY_OP: {
                DataType opType = analyzeNode(current->data.unaryOp.operand, table);
                int op = current->data.unaryOp.op;
                if (op == TOKEN_OP_NOT) {
                    if (opType != TYPE_VOID && opType != TYPE_BOOL && opType != TYPE_ERROR)
                        semanticError(current,
                            string("el operador '!' requiere tipo 'bool', se encontro '") + typeName(opType) + "'");
                    result = TYPE_BOOL;
                } else if (op == TOKEN_OP_MINUS) {
                    if (opType != TYPE_VOID && !isNumeric(opType) && opType != TYPE_ERROR)
                        semanticError(current,
                            string("el operador '-' (unario) requiere tipo numerico, se encontro '") + typeName(opType) + "'");
                    result = opType;
                } else if (op == TOKEN_OP_INCREMENT || op == TOKEN_OP_DECREMENT) {
                    if (opType != TYPE_VOID && !isNumeric(opType)  && opType != TYPE_ERROR)
                        semanticError(current,
                            string("los operadores '++/--' requieren tipo numerico, se encontro '") + typeName(opType) + "'");
                    result = opType;
                } else {
                    result = opType;
                }
                break;
            }

            // ── IO ────────────────────────────────────────
        case NODE_IO_OUT:
            analyzeNode(current->data.unaryOp.operand, table);
            break;

        case NODE_IO_IN: {
            Symbol* s = lookupSymbol(table, current->data.stringValue);
            if (!s) semanticError(current, string("'") + current->data.stringValue + "' no declarado");
            break;
        }            
        
            // ── RETORNO ───────────────────────────────────
            case NODE_RETURN: {
                DataType retType = analyzeNode(current->data.unaryOp.operand, table);
                DataType expected = table->currentReturnType;
                if (expected == TYPE_VOID) {
                    if (current->data.unaryOp.operand != NULL && retType != TYPE_VOID)
                        semanticError(current, "funcion void no debe retornar un valor");
                } else {
                    if (current->data.unaryOp.operand == NULL)
                        semanticError(current,
                            string("funcion debe retornar un valor de tipo '") + typeName(expected) + "'");
                    else if (!assignCompatible(expected, retType))
                        semanticError(current,
                            string("tipo de retorno incorrecto: se esperaba '") + typeName(expected) +
                            "' pero se encontro '" + typeName(retType) + "'");
                }
                break;
            }

            // ── BREAK ─────────────────────────────────────
            case NODE_BREAK:
                break;

            // ── DECLARACIÓN DE FUNCIÓN ────────────────────
            case NODE_FUNC_DECL: {
                // Extraer parámetros (count + types) para guardar en la tabla
                int paramCount = 0;
                ASTNode* p = current->data.funcDecl.params;
                while (p) { paramCount++; p = p->next; }

                DataType* paramTypes = NULL;
                if (paramCount > 0) {
                    paramTypes = (DataType*)malloc(paramCount * sizeof(DataType));
                    p = current->data.funcDecl.params;
                    for (int i = 0; i < paramCount; i++, p = p->next)
                        paramTypes[i] = p->data.varDecl.type;
                }

                if (lookupCurrentScope(table, current->data.funcDecl.name)) {
                    semanticError(current, string("redeclaracion de funcion '") + current->data.funcDecl.name + "'");
                    free(paramTypes);
                } else {
                    Symbol s = {current->data.funcDecl.name, (char*)"global", current->data.funcDecl.returnType, FUNCION, 0, paramTypes, paramCount};
                    insertSymbol(table, s);
                }
                pushScoope(table, current->data.funcDecl.name);
                DataType savedReturnType = table->currentReturnType;
                table->currentReturnType = current->data.funcDecl.returnType;
                analyzeNode(current->data.funcDecl.params, table);
                analyzeNode(current->data.funcDecl.body, table);
                // Verificar que funciones no-void contengan al menos un return
                if (current->data.funcDecl.returnType != TYPE_VOID &&
                    !hasReturnStatement(current->data.funcDecl.body)) {
                    semanticError(current,
                        string("funcion '") + current->data.funcDecl.name +
                        "' debe tener al menos un 'return' de tipo '" +
                        typeName(current->data.funcDecl.returnType) + "'");
                }
                table->currentReturnType = savedReturnType;
                popScoope(table);
                break;
            }
        
            // ── LLAMADA A FUNCIÓN ─────────────────────────
            case NODE_FUNC_CALL: {
                Symbol* s = lookupSymbol(table, current->data.funcCall.name);
                if (!s) {
                    semanticError(current, string("funcion '") + current->data.funcCall.name + "' no declarada");
                    analyzeNode(current->data.funcCall.args, table);
                    result = TYPE_ERROR;
                    break;
                }

                // Contar argumentos recibidos
                int argCount = 0;
                ASTNode* arg = current->data.funcCall.args;
                while (arg) { argCount++; arg = arg->next; }

                // Verificar número de argumentos
                if (argCount != s->paramCount) {
                    semanticError(current,
                        string("funcion '") + current->data.funcCall.name + "' espera " +
                        to_string(s->paramCount) + " argumento(s), pero se recibieron " +
                        to_string(argCount));
                }

                // Verificar tipo de cada argumento
                arg = current->data.funcCall.args;
                for (int i = 0; arg != NULL; i++) {
                    ASTNode* savedNext = arg->next;
                    arg->next = NULL;
                    DataType argType = analyzeNode(arg, table);
                    arg->next = savedNext;

                    if (s->paramTypes != NULL && i < s->paramCount &&
                        !assignCompatible(s->paramTypes[i], argType)) {
                        semanticError(current,
                            string("argumento ") + to_string(i + 1) +
                            " de '" + current->data.funcCall.name +
                            "': se esperaba '" + typeName(s->paramTypes[i]) +
                            "' pero se recibio '" + typeName(argType) + "'");
                    }
                    arg = savedNext;
                }

                result = s->dataType;
                break;
            }

            // ── IF / ELSE ─────────────────────────────────
            case NODE_IF: {
                DataType condType = analyzeNode(current->data.ifStmt.condition, table);
                if (condType != TYPE_VOID && condType != TYPE_BOOL  && condType != TYPE_ERROR)
                    semanticError(current,
                        string("la condicion del 'if' debe ser de tipo 'bool', se encontro '") + typeName(condType) + "'");
                pushScoope(table, (char*)"if");
                analyzeNode(current->data.ifStmt.thenBranch, table);
                popScoope(table);
                if (current->data.ifStmt.elseBranch) {
                    pushScoope(table, (char*)"else");
                    analyzeNode(current->data.ifStmt.elseBranch, table);
                    popScoope(table);
                }
                break;
            }

            // ── WHILE / DO-WHILE ──────────────────────────
        case NODE_WHILE:
            case NODE_DO_WHILE: {
                DataType condType = analyzeNode(current->data.whileStmt.condition, table);
                if (condType != TYPE_VOID && condType != TYPE_BOOL  && condType != TYPE_ERROR)
                    semanticError(current,
                        string("la condicion del bucle debe ser de tipo 'bool', se encontro '") + typeName(condType) + "'");
                pushScoope(table, (char*)"while");
                analyzeNode(current->data.whileStmt.body, table);
                popScoope(table);
                break;
            }

            // ── FOR ───────────────────────────────────────
            case NODE_FOR: {
            pushScoope(table, (char*)"for");
            analyzeNode(current->data.forStmt.init, table);
                DataType condType = analyzeNode(current->data.forStmt.condition, table);
                if (condType != TYPE_VOID && condType != TYPE_BOOL  && condType != TYPE_ERROR)
                    semanticError(current,
                        string("la condicion del 'for' debe ser de tipo 'bool', se encontro '") + typeName(condType) + "'");
                analyzeNode(current->data.forStmt.step, table);
                analyzeNode(current->data.forStmt.body, table);
                popScoope(table);
                break;
            }

            // ── SWITCH ────────────────────────────────────
        case NODE_SWITCH: {
                ASTNode* expr = current->data.switchStmt.expr;
                if (expr && expr->type == NODE_ID) {
                    Symbol* s = lookupSymbol(table, expr->data.stringValue);
                    if (!s)
                                semanticError(current,
                            string("variable '") + expr->data.stringValue + "' del switch no declarada");
                } else {
                    analyzeNode(expr, table);
                }            
                analyzeNode(current->data.switchStmt.cases, table);
            break;
        }

            // ── CASE / DEFAULT ────────────────────────────
        case NODE_CASE:
            analyzeNode(current->data.caseStmt.value, table);
            pushScoope(table, (char*)"case");
            analyzeNode(current->data.caseStmt.body, table);
            popScoope(table);
            break;

            // ── NODOS SIN ACCIÓN SEMÁNTICA ────────────────
            case NODE_BLOCK:
            case NODE_PROGRAM:
                break;

            // ── STRUCT ────────────────────────────────────
            case NODE_STRUCT_DECL: {
                if (lookupCurrentScope(table, current->data.funcDecl.name)) {
                    semanticError(current, string("redeclaracion de struct '") + current->data.funcDecl.name + "'");
                } else {
                    Symbol s = {current->data.funcDecl.name, (char*)"global", TYPE_CUSTOM, VARIABLE, 0, NULL, 0};
                    insertSymbol(table, s);
                }
                pushScoope(table, current->data.funcDecl.name);
                analyzeNode(current->data.funcDecl.body, table);
                popScoope(table);
                break;
            }

            default:
                break;
        }
        current = current->next;
    }
    return result;
}
