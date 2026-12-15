#ifndef CODEGEN_H
#define CODEGEN_H
#include <string>
#include <vector>
#include <map>
#include "ast.h"

enum InstructionType {
    // DECLARACIONES
    INSTRUCTION_DECLARE,  // declare f_FUNC_loc_0_0_var_X : real

    // ASIGNACIONES
    INSTRUCTION_ASSIGN, // x = y
    INSTRUCTION_OP, // x = y op z
    INSTRUCTION_UNARY, // x = op y

    // SALTOS
    INSTRUCTION_LABEL, // L1:
    INSTRUCTION_GOTO, // goto L1
    INSTRUCTION_IF_GOTO, // if x goto L1
    INSTRUCTION_IF_FALSE_GOTO, // ifFalse x goto L1

    // FUNCIONES
    INSTRUCTION_FUNC_BEGIN, // begin_func f
    INSTRUCTION_FUNC_END, // end_func f
    INSTRUCTION_PARAM, // param x
    INSTRUCTION_CALL, // call f, n
    INSTRUCTION_RETURN, // return x

    // ARRAYS
    INSTRUCTION_ARRAY_LOAD, // x = a[i]
    INSTRUCTION_ARRAY_STORE, // a[i] = x

    // I/O
    INSTRUCTION_PRINT,    // print x
    INSTRUCTION_PRINTLN,  // println x
    INSTRUCTION_READ,     // read x

    // CONTROL DE PROGRAMA
    INSTRUCTION_EXIT,          // exit
    INSTRUCTION_PROGRAM_BEGIN, // program_begin
    INSTRUCTION_PROGRAM_END,   // program_end
};

struct Instruction {
    InstructionType type;
    std::string result;
    std::string arg1;
    std::string arg2;
    std::string op;

    Instruction(
        InstructionType t,
        std::string res = "",
        std::string a1  = "",
        std::string a2  = "",
        std::string oper = "")
        : type(t), result(res), arg1(a1), arg2(a2), op(oper){}
};

class CodeGenerator {
public:
    CodeGenerator();
    void generate(ASTNode* node);
    void printCode(std::string titulo) const;
    const std::vector<Instruction>& getCode() const { return code; }

private:
    std::vector<Instruction> code;      // Instrucciones del scope global + main (en orden)
    std::vector<Instruction> funcCode;  // Instrucciones de func declarations (al final)
    bool inFuncDecl;                    // true mientras se genera el cuerpo de una función
    int tempCount;                       // Contador de temporales (t0, t1, ...)
    int labelCount;                      // Contador de etiquetas (L0, L1, ...)
    bool mainDefined;                    // Indica si se encontró el bloque main{}

    // ── Tracking de scope ────────────────────────────────────────────────────
    std::string currentFunction;    // Nombre de la función actual ("" = scope global)
    int         scopeDepth;         // Profundidad actual (0 = cuerpo de función)
    int         scopeCounter;       // ID único de scope por función (se reinicia por función)

    struct ScopeEntry {
        std::string type;   // "loc", "if", "else", "for", "while", "do", "sw", "case"
        int         id;     // ID global del scope dentro de la función
        int         depth;  // Profundidad cuando se entró al scope
    };
    std::vector<ScopeEntry>                          scopeStack;   // Pila de scopes activos
    std::vector<std::map<std::string, std::string>>  varMapStack;  // Pila de mapas nombre→nombre_calificado

    // ── Helpers de scope ─────────────────────────────────────────────────────
    void        enterScope(const std::string& type);
    void        exitScope();
    std::string qualifyVar(const std::string& name, const std::string& kind, DataType dtype);
    std::string resolveVar(const std::string& name);
    std::string dataTypeToString(DataType dt);

    std::string newTemp();           // Retorna "t0", "t1", ...
    std::string newLabel();          // Retorna "L0", "L1", ...

    void emit(Instruction instr);

    std::string genExpr(ASTNode* node);   // Para expresiones
    void        genStmt(ASTNode* node);   // Para sentencias/declaraciones

    std::string genBinaryOp(ASTNode* node);
    std::string genUnaryOp(ASTNode* node);
    std::string genFuncCall(ASTNode* node);
    std::string genArrayAccess(ASTNode* node);

    void genVarDecl(ASTNode* node);
    void genAssign(ASTNode* node);
    void genArrayAssign(ASTNode* node);
    void genIf(ASTNode* node);
    void genWhile(ASTNode* node);
    void genDoWhile(ASTNode* node);
    void genFor(ASTNode* node);
    void genSwitch(ASTNode* node);
    void genFuncDecl(ASTNode* node);
    void genReturn(ASTNode* node);
    void genBlock(ASTNode* node);
    void genMain(ASTNode* node);
    void genIOOut(ASTNode* node);
    void genIOOutNL(ASTNode* node);
    void genIOIn(ASTNode* node);
    void genArrayDecl(ASTNode* node);
    std::string opToString(int op);
};

#endif
