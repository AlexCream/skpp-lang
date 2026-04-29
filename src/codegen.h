#ifndef CODEGEN_H
#define CODEGEN_H
#include <string>
#include <vector>
#include "ast.h"

enum InstructionType {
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
    INSTRUCTION_PRINT, // print x
    INSTRUCTION_READ, // read x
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
    std::vector<Instruction> code;  // Lista de instrucciones generadas
    int tempCount;                   // Contador de temporales (t0, t1, ...)
    int labelCount;                  // Contador de etiquetas (L0, L1, ...)
    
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
    void genIOOut(ASTNode* node);
    void genIOIn(ASTNode* node);
    void genArrayDecl(ASTNode* node);
    std::string opToString(int op);
};

#endif