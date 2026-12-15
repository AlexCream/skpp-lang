/* src/ast.h */
#ifndef AST_H
#define AST_H

#include <stdbool.h>

/* --- ENUMS: Identificadores de tipos --- */

// Tipos de nodos (Qué estructura gramatical es)
typedef enum {
    // Expresiones
    NODE_INT, NODE_REAL, NODE_BOOL, NODE_CHAR, NODE_STRING, NODE_ID,
    NODE_BINARY_OP, NODE_UNARY_OP, 
    NODE_FUNC_CALL,

    // Sentencias Simples
    NODE_VAR_DECL, NODE_ASSIGN, NODE_RETURN, NODE_BREAK,
    NODE_IO_OUT, NODE_IO_OUT_NL, NODE_IO_IN, NODE_EXIT,

    // Estructuras de Control
    NODE_IF, NODE_WHILE, NODE_DO_WHILE, NODE_FOR,
    NODE_SWITCH, NODE_CASE,
    NODE_BLOCK, // Para { ... }

    // Arrays
    NODE_ARRAY_DECL, NODE_ARRAY_ACCESS, NODE_ARRAY_ASSIGN,

    // Estructuras Globales
    NODE_FUNC_DECL, NODE_STRUCT_DECL, NODE_PROGRAM, NODE_MAIN
} NodeType;

// Tipos de datos variables (int, float, etc.)
typedef enum {
    TYPE_VOID, 
    TYPE_ERROR,
    TYPE_INT, 
    TYPE_REAL, 
    TYPE_BOOL, 
    TYPE_CHAR, 
    TYPE_STRING, 
    TYPE_CUSTOM // Para structs definidos por usuario
} DataType;

/* --- STRUCT PRINCIPAL (El Nodo del Árbol) --- */

typedef struct ASTNode {
    NodeType type;          // Tipo de nodo
    int line;
    struct ASTNode* next;   // Puntero al siguiente hermano (para listas)

    // Union anónima: Solo se usa un campo a la vez para ahorrar memoria
    union {
        // --- LITERALES ---
        int intValue;
        double realValue;
        bool boolValue;
        char charValue;
        char* stringValue; // Usado para cadenas y nombres de IDs

        // --- OPERACIONES (Aritmética / Lógica) ---
        struct {
            int op; // El token (TOKEN_OP_PLUS, etc.)
            struct ASTNode* left;
            struct ASTNode* right;
        } binOp;

        struct {
            int op;
            struct ASTNode* operand;
        } unaryOp;

        // --- VARIABLES Y ASIGNACIONES ---
        struct {
            DataType type;
            char* name;
            struct ASTNode* assignment; // Valor inicial (opcional)
        } varDecl;

        struct {
            char* name;
            struct ASTNode* expression;
        } assign;
        //cosa para los arrays
        struct { 
            DataType elemType;
            char* name; 
            ASTNode* size; 
            ASTNode* init; 
        } arrayDecl;

        struct { 
            char* name; 
            ASTNode* index;
        } arrayAccess;
        
        // --- CONTROL DE FLUJO ---
        struct {
            struct ASTNode* condition;
            struct ASTNode* thenBranch;
            struct ASTNode* elseBranch;
        } ifStmt;

        struct {
            struct ASTNode* condition;
            struct ASTNode* body;
        } whileStmt; // Sirve para While y Do-While

        struct {
            struct ASTNode* init;
            struct ASTNode* condition;
            struct ASTNode* step;
            struct ASTNode* body;
        } forStmt;

        // --- FUNCIONES Y STRUCTS ---
        struct {
            DataType returnType;
            char* name;
            struct ASTNode* params; // Lista de parámetros
            struct ASTNode* body;   // Cuerpo de la función o campos del struct
        } funcDecl; // Reutilizamos esta para STRUCT también

        struct {
            char* name;
            struct ASTNode* args;
        } funcCall;

        // --- SWITCHES ---
        struct{
            struct ASTNode* expr;   // La variable del switch (ID)
            struct ASTNode* cases;  // Lista de caso
        } switchStmt;

        struct{
            struct ASTNode* value;  // Expresión del case (NULL si es default)
            struct ASTNode* body;   // Cuerpo de instrucciones 
        }caseStmt;

    } data;
} ASTNode;

/* --- PROTOTIPOS DE FUNCIONES --- */
/* Estas son las funciones que usas en parser.y */

// Constructores de Valores
ASTNode* createIntNode(int value);
ASTNode* createRealNode(double value);
ASTNode* createBoolNode(bool value);
ASTNode* createStringNode(char* value);
ASTNode* createIdNode(char* value);

// Operaciones
ASTNode* createBinaryNode(int op, ASTNode* left, ASTNode* right);
ASTNode* createUnaryNode(int op, ASTNode* operand);
ASTNode* createAssignNode(char* name, ASTNode* expr);

// Sentencias
ASTNode* createVarDeclNode(DataType type, char* name, ASTNode* init);
ASTNode* createReturnNode(ASTNode* expr);
ASTNode* createReadNode(char* varName);
ASTNode* createWriteNode(ASTNode* expr);
ASTNode* createPrintlnNode(ASTNode* expr);
ASTNode* createExitNode();
ASTNode* createMainNode(ASTNode* body);
ASTNode* createNode(NodeType type);

// Control de Flujo
ASTNode* createIfNode(ASTNode* cond, ASTNode* thenB, ASTNode* elseB);
ASTNode* createWhileNode(ASTNode* cond, ASTNode* body);
ASTNode* createDoWhileNode(ASTNode* cond, ASTNode* body);
ASTNode* createForNode(ASTNode* init, ASTNode* cond, ASTNode* step, ASTNode* body);
//nodos de switch
ASTNode* createSwitchNode(ASTNode* expr, ASTNode* cases);
ASTNode* createCaseNode(ASTNode* value, ASTNode* body);

// Arrays
ASTNode* createArrayDeclNode(DataType elemType, char* name, ASTNode* size, ASTNode* init);
ASTNode* createArrayAccessNode(char* name, ASTNode* index);
ASTNode* createArrayAssignNode(char* name, ASTNode* index, ASTNode* expr);

// Globales
ASTNode* createFuncDeclNode(DataType returnType, char* name, ASTNode* params, ASTNode* body);
ASTNode* createFuncCallNode(char* name, ASTNode* args);
ASTNode* createStructNode(char* name, ASTNode* fields);

// Utilidades
void addSibling(ASTNode* node, ASTNode* sibling);
void printAST(ASTNode* node, int level);

#endif