/* src/ast.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

// Función auxiliar para reservar memoria
ASTNode* createNode(NodeType type) {
    ASTNode* newNode = (ASTNode*)malloc(sizeof(ASTNode));
    if (newNode == NULL) {
        fprintf(stderr, "Error fatal: Sin memoria.\n");
        exit(1);
    }
    newNode->type = type;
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

void printAST(ASTNode* node, int level) {
    if (node == NULL) return;

    ASTNode* current = node;
    while (current != NULL) {
        printIndent(level);
        printf("- Node Type: %d ", current->type);
        
        switch(current->type) {
            case NODE_INT: printf("(INT: %d)\n", current->data.intValue); break;
            case NODE_REAL: printf("(REAL: %f)\n", current->data.realValue); break;
            case NODE_ID: printf("(ID: %s)\n", current->data.stringValue); break;
            case NODE_BINARY_OP: 
                printf("(OP: %d)\n", current->data.binOp.op);
                printAST(current->data.binOp.left, level + 1);
                printAST(current->data.binOp.right, level + 1);
                break;
            case NODE_FUNC_DECL:
                printf("(FUNC: %s)\n", current->data.funcDecl.name);
                printIndent(level+1); printf("Params:\n");
                printAST(current->data.funcDecl.params, level+2);
                printIndent(level+1); printf("Body:\n");
                printAST(current->data.funcDecl.body, level+2);
                break;
            case NODE_VAR_DECL:
                printf("(VAR: %s)\n", current->data.varDecl.name);
                if(current->data.varDecl.assignment) 
                    printAST(current->data.varDecl.assignment, level+1);
                break;
            // ... Puedes agregar más casos para depurar ...
            default: printf("\n");
        }
        
        // Si tiene hijos específicos de control de flujo, imprímelos aquí
        // (ej: ifStmt.thenBranch)
        
        current = current->next;
    }
}