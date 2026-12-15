/* src/ast.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "parser.tab.h"
#include "helpers.h"

extern int line_number;

// Función auxiliar para reservar memoria
ASTNode* createNode(NodeType type) {
    ASTNode* newNode = (ASTNode*)malloc(sizeof(ASTNode));
    if (newNode == NULL) {
        fprintf(stderr, "Error fatal: Sin memoria.\n");
        exit(1);
    }
    newNode->type = type;
    newNode->line = line_number;
    newNode->next = NULL;
    return newNode;
}

// --- IMPLEMENTACIONES ---

ASTNode* createIntNode(int value) {
    ASTNode* node = createNode(NODE_INT);
    node->data.intValue = value;
    return node;
}

ASTNode* createRealNode(double value) {
    ASTNode* node = createNode(NODE_REAL);
    node->data.realValue = value;
    return node;
}

ASTNode* createBoolNode(bool value) {
    ASTNode* node = createNode(NODE_BOOL);
    node->data.boolValue = value;
    return node;
}

ASTNode* createCharNode(char value) {
    ASTNode* node = createNode(NODE_CHAR);
    node->data.charValue = value;
    return node;
}

ASTNode* createStringNode(char* value) {
    ASTNode* node = createNode(NODE_STRING);
    node->data.stringValue = strdup(value); // Duplicamos para no perder la referencia
    return node;
}

ASTNode* createIdNode(char* value) {
    ASTNode* node = createNode(NODE_ID);
    node->data.stringValue = strdup(value);
    return node;
}

ASTNode* createBinaryNode(int op, ASTNode* left, ASTNode* right) {
    ASTNode* node = createNode(NODE_BINARY_OP);
    node->data.binOp.op = op;
    node->data.binOp.left = left;
    node->data.binOp.right = right;
    return node;
}

ASTNode* createUnaryNode(int op, ASTNode* operand) {
    ASTNode* node = createNode(NODE_UNARY_OP);
    node->data.unaryOp.op = op;
    node->data.unaryOp.operand = operand;
    return node;
}

ASTNode* createAssignNode(char* name, ASTNode* expr) {
    ASTNode* node = createNode(NODE_ASSIGN);
    node->data.assign.name = strdup(name);
    node->data.assign.expression = expr;
    return node;
}

ASTNode* createVarDeclNode(DataType type, char* name, ASTNode* init) {
    ASTNode* node = createNode(NODE_VAR_DECL);
    node->data.varDecl.type = type;
    node->data.varDecl.name = strdup(name);
    node->data.varDecl.assignment = init;
    return node;
}

ASTNode* createReturnNode(ASTNode* expr) {
    ASTNode* node = createNode(NODE_RETURN);
    node->data.unaryOp.operand = expr; // Reutilizamos unaryOp
    return node;
}

ASTNode* createReadNode(char* varName) {
    ASTNode* node = createNode(NODE_IO_IN);
    node->data.stringValue = strdup(varName);
    return node;
}

ASTNode* createWriteNode(ASTNode* expr) {
    ASTNode* node = createNode(NODE_IO_OUT);
    node->data.unaryOp.operand = expr;
    return node;
}

ASTNode* createPrintlnNode(ASTNode* expr) {
    ASTNode* node = createNode(NODE_IO_OUT_NL);
    node->data.unaryOp.operand = expr;
    return node;
}

ASTNode* createExitNode() {
    return createNode(NODE_EXIT);
}

ASTNode* createMainNode(ASTNode* body) {
    ASTNode* node = createNode(NODE_MAIN);
    node->data.unaryOp.operand = body;
    return node;
}


// --- CONTROL DE FLUJO ---

ASTNode* createIfNode(ASTNode* cond, ASTNode* thenB, ASTNode* elseB) {
    ASTNode* node = createNode(NODE_IF);
    node->data.ifStmt.condition = cond;
    node->data.ifStmt.thenBranch = thenB;
    node->data.ifStmt.elseBranch = elseB;
    return node;
}

ASTNode* createWhileNode(ASTNode* cond, ASTNode* body) {
    ASTNode* node = createNode(NODE_WHILE);
    node->data.whileStmt.condition = cond;
    node->data.whileStmt.body = body;
    return node;
}

ASTNode* createDoWhileNode(ASTNode* cond, ASTNode* body) {
    ASTNode* node = createNode(NODE_DO_WHILE);
    node->data.whileStmt.condition = cond;
    node->data.whileStmt.body = body;
    return node;
}

ASTNode* createForNode(ASTNode* init, ASTNode* cond, ASTNode* step, ASTNode* body) {
    ASTNode* node = createNode(NODE_FOR);
    node->data.forStmt.init = init;
    node->data.forStmt.condition = cond;
    node->data.forStmt.step = step;
    node->data.forStmt.body = body;
    return node;
}
//cosas de switch
ASTNode* createSwitchNode(ASTNode* expr, ASTNode* cases) {
    ASTNode* node = createNode(NODE_SWITCH);
    node->data.switchStmt.expr = expr;
    node->data.switchStmt.cases = cases;
    return node;
}


ASTNode* createCaseNode(ASTNode* value, ASTNode* body) {
    ASTNode* node = createNode(NODE_CASE);
    node->data.caseStmt.value = value;  // NULL = default
    node->data.caseStmt.body = body;
    return node;
}

// --- ARRAYS ---

ASTNode* createArrayDeclNode(DataType elemType, char* name, ASTNode* size, ASTNode* init) {
    ASTNode* node = createNode(NODE_ARRAY_DECL);
    node->data.arrayDecl.elemType = elemType;
    node->data.arrayDecl.name = strdup(name);
    node->data.arrayDecl.size = size;
    node->data.arrayDecl.init = init;
    return node;
}

ASTNode* createArrayAccessNode(char* name, ASTNode* index) {
    ASTNode* node = createNode(NODE_ARRAY_ACCESS);
    node->data.arrayAccess.name = strdup(name);
    node->data.arrayAccess.index = index;
    return node;
}

// Reutiliza arrayDecl: size=índice, init=valor asignado
ASTNode* createArrayAssignNode(char* name, ASTNode* index, ASTNode* expr) {
    ASTNode* node = createNode(NODE_ARRAY_ASSIGN);
    node->data.arrayDecl.elemType = TYPE_VOID;
    node->data.arrayDecl.name = strdup(name);
    node->data.arrayDecl.size = index;
    node->data.arrayDecl.init = expr;
    return node;
}

// --- GLOBALES ---

ASTNode* createFuncDeclNode(DataType returnType, char* name, ASTNode* params, ASTNode* body) {
    ASTNode* node = createNode(NODE_FUNC_DECL);
    node->data.funcDecl.returnType = returnType;
    node->data.funcDecl.name = strdup(name);
    node->data.funcDecl.params = params;
    node->data.funcDecl.body = body;
    return node;
}

ASTNode* createFuncCallNode(char* name, ASTNode* args) {
    ASTNode* node = createNode(NODE_FUNC_CALL);
    node->data.funcCall.name = strdup(name);
    node->data.funcCall.args = args;
    return node;
}

ASTNode* createStructNode(char* name, ASTNode* fields) {
    ASTNode* node = createNode(NODE_STRUCT_DECL);
    node->data.funcDecl.name = strdup(name); // Reutilizamos estructura de funcion
    node->data.funcDecl.body = fields; 
    node->data.funcDecl.params = NULL;
    return node;
}

// --- UTILIDADES ---

void addSibling(ASTNode* node, ASTNode* sibling) {
    if (node == NULL) return;
    ASTNode* current = node;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = sibling;
}

// Función recursiva para visualizar el árbol
void printIndent(int level) {
    for (int i = 0; i < level; i++) printf("  ");
}

// const char* getOperatorName(int op) {
//     // Estos valores dependen de cómo Bison asignó los números
//     // Puedes verificarlos en parser.tab.h
//     switch(op) {
//         // Aritméticos
//         case TOKEN_OP_PLUS: return "+";      // TOKEN_OP_PLUS
//         case TOKEN_OP_MINUS: return "-";      // TOKEN_OP_MINUS
//         case TOKEN_OP_TIMES: return "*";      // TOKEN_OP_TIMES
//         case TOKEN_OP_DIVIDE: return "/";      // TOKEN_OP_DIVIDE
//         case TOKEN_OP_RESIDUO: return "%";      // TOKEN_OP_RESIDUO
        
//         // Incremento/Decremento (ajusta estos números según tu parser.tab.h)
//         case TOKEN_OP_INCREMENT: return "++";     // TOKEN_OP_INCREMENT
//         case TOKEN_OP_DECREMENT: return "--";     // TOKEN_OP_DECREMENT
        
//         // Lógicos
//         case TOKEN_OP_AND: return "&&";     // TOKEN_OP_AND
//         case TOKEN_OP_OR: return "||";     // TOKEN_OP_OR
//         case TOKEN_OP_NOT: return "!";      // TOKEN_OP_NOT
        
//         // Relacionales
//         case TOKEN_OP_EQUALS: return "==";     // TOKEN_OP_EQUALS
//         case TOKEN_OP_NOT_EQUALS: return "!=";     // TOKEN_OP_NOT_EQUALS
//         case TOKEN_OP_LESS: return "<";      // TOKEN_OP_LESS
//         case TOKEN_OP_GREATER: return ">";      // TOKEN_OP_GREATER
//         case TOKEN_OP_LESS_EQUALS: return "<=";     // TOKEN_OP_LESS_EQUALS
//         case TOKEN_OP_GREATER_EQUALS: return ">=";     // TOKEN_OP_GREATER_EQUALS
        
//         default: 
//             return "UNKNOWN_OP";
//     }
// }

void printAST(ASTNode* node, int level) {
    if (node == NULL) return;

    ASTNode* current = node;
    while (current != NULL) {
        printIndent(level);
        
        switch(current->type) {
            case NODE_INT: 
                printf("- INT: %d\n", current->data.intValue); 
                break;
                
            case NODE_REAL: 
                printf("- REAL: %f\n", current->data.realValue); 
                break;
                
            case NODE_BOOL:
                printf("- BOOL: %s\n", current->data.boolValue ? "true" : "false");
                break;
                
            case NODE_CHAR:
                printf("- CHAR: '%c'\n", current->data.charValue);
                break;
                
            case NODE_STRING:
                printf("- STRING: \"%s\"\n", current->data.stringValue);
                break;
                
            case NODE_ID: 
                printf("- ID: %s\n", current->data.stringValue); 
                break;
                
            case NODE_BINARY_OP: 
                printf("- BINARY_OP: %s (op=%d)\n", 
                       getOperatorName(current->data.binOp.op),
                       current->data.binOp.op);
                printIndent(level); printf("  Left:\n");
                printAST(current->data.binOp.left, level + 2);
                printIndent(level); printf("  Right:\n");
                printAST(current->data.binOp.right, level + 2);
                break;
                
            case NODE_UNARY_OP: 
                printf("- UNARY_OP: %s (op=%d)\n", 
                       getOperatorName(current->data.unaryOp.op),
                       current->data.unaryOp.op);
                printIndent(level); printf("  Operand:\n");
                printAST(current->data.unaryOp.operand, level + 2);
                break;
                
            case NODE_ASSIGN:
                printf("- ASSIGN: %s\n", current->data.assign.name);
                printIndent(level); printf("  Expression:\n");
                printAST(current->data.assign.expression, level + 2);
                break;
                
            case NODE_VAR_DECL:
                printf("- VAR_DECL: %s (type=%d)\n", 
                       current->data.varDecl.name,
                       current->data.varDecl.type);
                if(current->data.varDecl.assignment) {
                    printIndent(level); printf("  Initial value:\n");
                    printAST(current->data.varDecl.assignment, level + 2);
                }
                break;
                
            case NODE_FUNC_DECL:
                printf("- FUNC_DECL: %s (return type=%d)\n", 
                       current->data.funcDecl.name,
                       current->data.funcDecl.returnType);
                printIndent(level); printf("  Params:\n");
                if (current->data.funcDecl.params) {
                    printAST(current->data.funcDecl.params, level + 2);
                } else {
                    printIndent(level + 2); printf("(none)\n");
                }
                printIndent(level); printf("  Body:\n");
                if (current->data.funcDecl.body) {
                    printAST(current->data.funcDecl.body, level + 2);
                } else {
                    printIndent(level + 2); printf("(empty)\n");
                }
                break;
                
            case NODE_FUNC_CALL:
                printf("- FUNC_CALL: %s\n", current->data.funcCall.name);
                printIndent(level); printf("  Arguments:\n");
                if (current->data.funcCall.args) {
                    printAST(current->data.funcCall.args, level + 2);
                } else {
                    printIndent(level + 2); printf("(none)\n");
                }
                break;
                
            case NODE_IF:
                printf("- IF\n");
                printIndent(level); printf("  Condition:\n");
                printAST(current->data.ifStmt.condition, level + 2);
                printIndent(level); printf("  Then:\n");
                printAST(current->data.ifStmt.thenBranch, level + 2);
                if (current->data.ifStmt.elseBranch) {
                    printIndent(level); printf("  Else:\n");
                    printAST(current->data.ifStmt.elseBranch, level + 2);
                }
                break;
                
            case NODE_WHILE:
                printf("- WHILE\n");
                printIndent(level); printf("  Condition:\n");
                printAST(current->data.whileStmt.condition, level + 2);
                printIndent(level); printf("  Body:\n");
                printAST(current->data.whileStmt.body, level + 2);
                break;
                
            case NODE_DO_WHILE:
                printf("- DO_WHILE\n");
                printIndent(level); printf("  Body:\n");
                printAST(current->data.whileStmt.body, level + 2);
                printIndent(level); printf("  Condition:\n");
                printAST(current->data.whileStmt.condition, level + 2);
                break;
                
            case NODE_FOR:
                printf("- FOR\n");
                printIndent(level); printf("  Init:\n");
                printAST(current->data.forStmt.init, level + 2);
                printIndent(level); printf("  Condition:\n");
                printAST(current->data.forStmt.condition, level + 2);
                printIndent(level); printf("  Step:\n");
                printAST(current->data.forStmt.step, level + 2);
                printIndent(level); printf("  Body:\n");
                printAST(current->data.forStmt.body, level + 2);
                break;

            //switch
            case NODE_SWITCH:
                printf("- SWITCH\n");
                printIndent(level); printf("  Expr:\n");
                printAST(current->data.switchStmt.expr, level + 2);
                printIndent(level); printf("  Cases:\n");
                printAST(current->data.switchStmt.cases, level + 2);
                break;
            
            case NODE_CASE:
                if (current->data.caseStmt.value) {
                    printf("- CASE\n");
                    printIndent(level); printf("  Value:\n");
                    printAST(current->data.caseStmt.value, level + 2);
                } else {
                    printf("- DEFAULT\n");
                }
                if (current->data.caseStmt.body) {
                    printIndent(level); printf("  Body:\n");
                    printAST(current->data.caseStmt.body, level + 2);
                }
                break;    
            //finswitch
            case NODE_RETURN:
                printf("- RETURN\n");
                if (current->data.unaryOp.operand) {
                    printIndent(level); printf("  Value:\n");
                    printAST(current->data.unaryOp.operand, level + 2);
                }
                break;
                
            case NODE_BREAK:
                printf("- BREAK\n");
                break;
                
            case NODE_IO_OUT:
                printf("- PRINT\n");
                printIndent(level); printf("  Expression:\n");
                printAST(current->data.unaryOp.operand, level + 2);
                break;

            case NODE_IO_OUT_NL:
                printf("- PRINTLN\n");
                printIndent(level); printf("  Expression:\n");
                printAST(current->data.unaryOp.operand, level + 2);
                break;

            case NODE_EXIT:
                printf("- EXIT\n");
                break;

            case NODE_MAIN:
                printf("- MAIN\n");
                printIndent(level); printf("  Body:\n");
                if (current->data.unaryOp.operand) {
                    printAST(current->data.unaryOp.operand, level + 2);
                } else {
                    printIndent(level + 2); printf("(empty)\n");
                }
                break;

            case NODE_IO_IN:
                printf("- READ: %s\n", current->data.stringValue);
                break;
                
            case NODE_ARRAY_DECL:
                printf("- ARRAY_DECL: %s (elemType=%d)\n",
                       current->data.arrayDecl.name,
                       current->data.arrayDecl.elemType);
                printIndent(level); printf("  Size:\n");
                printAST(current->data.arrayDecl.size, level + 2);
                if (current->data.arrayDecl.init) {
                    printIndent(level); printf("  Init:\n");
                    printAST(current->data.arrayDecl.init, level + 2);
                }
                break;

            case NODE_ARRAY_ACCESS:
                printf("- ARRAY_ACCESS: %s\n", current->data.arrayAccess.name);
                printIndent(level); printf("  Index:\n");
                printAST(current->data.arrayAccess.index, level + 2);
                break;

            case NODE_ARRAY_ASSIGN:
                printf("- ARRAY_ASSIGN: %s\n", current->data.arrayDecl.name);
                printIndent(level); printf("  Index:\n");
                printAST(current->data.arrayDecl.size, level + 2);
                printIndent(level); printf("  Value:\n");
                printAST(current->data.arrayDecl.init, level + 2);
                break;

            case NODE_STRUCT_DECL:
                printf("- STRUCT: %s\n", current->data.funcDecl.name);
                printIndent(level); printf("  Fields:\n");
                printAST(current->data.funcDecl.body, level + 2);
                break;
                
            default: 
                printf("- UNKNOWN NODE TYPE: %d\n", current->type);
        }
        
        // Procesar el siguiente hermano
        current = current->next;
    }
}