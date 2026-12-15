#include "codegen.h"
#include "helpers.h"
#include <iostream>
#include <fstream>
#include <stdexcept>
#include <filesystem>

CodeGenerator::CodeGenerator()
    : tempCount(0), labelCount(0),
      currentFunction(""), scopeDepth(0), scopeCounter(0),
      mainDefined(false), inFuncDecl(false) {}

// ── Scope helpers ─────────────────────────────────────────────────────────────

void CodeGenerator::enterScope(const std::string& type) {
    ScopeEntry entry;
    entry.type  = type;
    entry.id    = scopeCounter++;
    entry.depth = scopeDepth;
    scopeStack.push_back(entry);
    varMapStack.push_back({});
    scopeDepth++;
}

void CodeGenerator::exitScope() {
    scopeStack.pop_back();
    varMapStack.pop_back();
    scopeDepth--;
}

// Genera el nombre calificado, lo registra en el scope actual y emite DECLARE.
std::string CodeGenerator::qualifyVar(const std::string& name, const std::string& kind, DataType dtype) {
    if (currentFunction.empty() || scopeStack.empty()) {
        // Scope global: sin calificación
        return name;
    }
    const ScopeEntry& top = scopeStack.back();
    std::string qname = "f_" + currentFunction
                      + "_" + top.type
                      + "_" + std::to_string(top.id)
                      + "_" + std::to_string(top.depth)
                      + "_" + kind
                      + "_" + name;

    // Registrar en el mapa del scope actual
    varMapStack.back()[name] = qname;

    // Emitir la declaración en el TAC
    emit(Instruction(INSTRUCTION_DECLARE, qname, dataTypeToString(dtype), kind));
    return qname;
}

// Busca el nombre calificado recorriendo la pila de maps de dentro hacia afuera.
std::string CodeGenerator::resolveVar(const std::string& name) {
    for (int i = static_cast<int>(varMapStack.size()) - 1; i >= 0; i--) {
        auto it = varMapStack[i].find(name);
        if (it != varMapStack[i].end()) {
            return it->second;
        }
    }
    return name;  // No encontrado → global, temporal o literal
}

std::string CodeGenerator::dataTypeToString(DataType dt) {
    switch (dt) {
        case TYPE_INT:    return "int";
        case TYPE_REAL:   return "real";
        case TYPE_BOOL:   return "bool";
        case TYPE_CHAR:   return "char";
        case TYPE_STRING: return "string";
        default:          return "void";
    }
}

std::string CodeGenerator::newTemp() {
    return "t" + std::to_string(tempCount++);
}

std::string CodeGenerator::newLabel() {
    return "L" + std::to_string(labelCount++);
}

void CodeGenerator::emit(Instruction instr) {
    if (inFuncDecl)
        funcCode.push_back(instr);
    else
        code.push_back(instr);
}

void CodeGenerator::printCode(std::string titulo) const {
    std::filesystem::create_directories("intermedio");
    std::string nombrearchivo = std::string("intermedio/") + titulo + std::string(".skptac");
    std::ofstream archivo(nombrearchivo);

    // Helper lambda para serializar una instrucción al archivo
    auto writeInstr = [&](const Instruction& instruction) {
        switch (instruction.type) {
                case INSTRUCTION_DECLARE:
                    // declare f_FUNC_loc_0_0_var_X : real
                    archivo << "declare " << instruction.result
                            << " : " << instruction.arg1 << std::endl;
                    break;
                case INSTRUCTION_ASSIGN:
                    //x = t0            ← TAC_ASSIGN
                    archivo << instruction.result << " = " << instruction.arg1 << std::endl;
                    break;
                case INSTRUCTION_OP:
                    // t0 = 3 + 5        ← TAC_ASSIGN_OP
                    archivo << instruction.result << " = " << instruction.arg1 << " " << instruction.op << " " << instruction.arg2 << std::endl;
                    break;
                case INSTRUCTION_UNARY:
                    // t0 = - 5        ← TAC_UNARY_OP
                    archivo << instruction.result << " = " << instruction.op << " " << instruction.arg1 << std::endl;
                    break;
                case INSTRUCTION_LABEL:
                    //L0:               ← TAC_LABEL
                    archivo << std::endl << instruction.result << ":" << std::endl;
                    break;
                case INSTRUCTION_GOTO:
                    //goto L1           ← TAC_GOTO
                    archivo << "goto " << instruction.result << std::endl;
                    break;
                case INSTRUCTION_IF_GOTO:
                    //if t1 goto L0     ← TAC_IF_GOTO
                    archivo << "if " << instruction.arg1 << " goto " << instruction.result << std::endl;
                    break;
                case INSTRUCTION_IF_FALSE_GOTO:
                    //ifFalse t1 goto L0     ← TAC_IF_GOTO
                    archivo << "ifFalse " << instruction.arg1 << " goto " << instruction.result << std::endl;
                    break;
                case INSTRUCTION_FUNC_BEGIN:
                    //begin_func f      ← TAC_FUNC_BEGIN
                    archivo << std::endl << "begin_func " << instruction.result << std::endl;
                    break;
                case INSTRUCTION_FUNC_END:
                    //end_func f        ← TAC_FUNC_END
                    archivo << "end_func " << instruction.result << std::endl;
                    break;
                case INSTRUCTION_PARAM:
                    //param x           ← TAC_PARAM
                    archivo << "param " << instruction.result << std::endl;
                    break;
                case INSTRUCTION_CALL:
                    //call f, 2         ← TAC_CALL
                    archivo << "call " << instruction.result << ", "  << instruction.arg1 << std::endl;
                    break;
                case INSTRUCTION_RETURN:
                    //return t2         ← TAC_RETURN
                    archivo << "return " << instruction.arg1 << std::endl;
                    break;
                case INSTRUCTION_ARRAY_LOAD:
                    //t3 = a[i]         ← TAC_ARRAY_LOAD
                    archivo << instruction.result << " = " << instruction.arg1 << "[" << instruction.arg2 << "]" << std::endl; 
                    break;  
                case INSTRUCTION_ARRAY_STORE:
                    //a[i] = t3         ← TAC_ARRAY_STORE
                    archivo << instruction.arg1 << "[" << instruction.arg2  << "]" << " = " << instruction.result <<std::endl;
                    break;
                case INSTRUCTION_PRINT:
                    //print x           ← TAC_PRINT
                    archivo << "print " << instruction.result << std::endl;
                    break;
                case INSTRUCTION_PRINTLN:
                    //println x         ← TAC_PRINTLN
                    archivo << "println " << instruction.result << std::endl;
                    break;
                case INSTRUCTION_READ:
                    //read x            ← TAC_READ
                    archivo << "scan " << instruction.result << std::endl;
                    break;
                case INSTRUCTION_EXIT:
                    //exit              ← TAC_EXIT
                    archivo << "exit" << std::endl;
                    break;
                case INSTRUCTION_PROGRAM_BEGIN:
                    archivo << std::endl << "program_begin" << std::endl;
                    break;
                case INSTRUCTION_PROGRAM_END:
                    archivo << "program_end" << std::endl;
                    break;
                default:
                    throw std::runtime_error("Unknown instruction type");
        }
    };  // fin del lambda writeInstr

    if (archivo.is_open()) {
        std::cout << "Generando el archivo de codigo intermedio exitosamente." << std::endl;
        archivo << "START" << std::endl;

        // Primero: código del scope global + main (en orden de aparición)
        for (const auto& instr : code)     writeInstr(instr);

        // Después: declaraciones de funciones (siempre al final del TAC)
        for (const auto& instr : funcCode) writeInstr(instr);

        archivo << "END" << std::endl;
        archivo.close();
    } else {
        std::cout << "Error al abrir el archivo." << std::endl;
    }
};


std::string CodeGenerator::genExpr(ASTNode* node) {
    switch (node->type) {

        case NODE_INT:
            // Los literales no generan instrucciones
            // Solo retornamos el valor como string directamente
            return std::to_string(node->data.intValue);

        case NODE_REAL:
            return std::to_string(node->data.realValue);

        case NODE_BOOL:
            return node->data.boolValue ? "true" : "false";

        case NODE_CHAR:
            return std::string(1, node->data.charValue);

        case NODE_STRING:
            return std::string(node->data.stringValue);

        case NODE_ID:
            return resolveVar(std::string(node->data.stringValue));

        case NODE_BINARY_OP:  return genBinaryOp(node);
        case NODE_UNARY_OP:   return genUnaryOp(node);
        case NODE_FUNC_CALL:  return genFuncCall(node);
        case NODE_ARRAY_ACCESS: return genArrayAccess(node);

        default:
            throw std::runtime_error("genExpr: nodo no es expresion");
    }
}

void CodeGenerator::genStmt(ASTNode* node) {
    if (node == nullptr) return;  // ← importante para ramas opcionales

    switch (node->type) {
        case NODE_VAR_DECL:     genVarDecl(node);    break;
        case NODE_ASSIGN:       genAssign(node);      break;
        case NODE_ARRAY_ASSIGN: genArrayAssign(node); break;
        case NODE_IF:           genIf(node);          break;
        case NODE_WHILE:        genWhile(node);       break;
        case NODE_DO_WHILE:     genDoWhile(node);     break;
        case NODE_FOR:          genFor(node);         break;
        case NODE_SWITCH:       genSwitch(node);      break;
        case NODE_FUNC_DECL:    genFuncDecl(node);    break;
        case NODE_MAIN:         genMain(node);        break;
        case NODE_RETURN:       genReturn(node);      break;
        case NODE_BLOCK:        genBlock(node);       break;
        case NODE_IO_OUT:       genIOOut(node);       break;
        case NODE_IO_OUT_NL:    genIOOutNL(node);     break;
        case NODE_IO_IN:        genIOIn(node);        break;
        case NODE_EXIT:
            emit(Instruction(INSTRUCTION_EXIT));
            break;
        case NODE_FUNC_CALL:
            // Una llamada a función puede ser sentencia (sin usar el resultado)
            genFuncCall(node);  break;
        case NODE_PROGRAM:
            // El programa es una lista de declaraciones
            genBlock(node);     break;
        case NODE_ID:
            // Expresión sin efecto, no genera TAC
            break;
        case NODE_ARRAY_DECL:
            genArrayDecl(node);
            break;
        case NODE_UNARY_OP:
            // Expresión unaria usada como sentencia (ej: --TIME;)
            // Evaluamos pero descartamos el resultado
            genUnaryOp(node);
        break;

        default:
            throw std::runtime_error("genStmt: tipo de nodo no manejado");
    }
}

void CodeGenerator::genBlock(ASTNode* node) {
    ASTNode* current = node;
    while (current != nullptr) {
        genStmt(current);
        current = current->next;
    }
}

void CodeGenerator::generate(ASTNode* node) {
    genBlock(node);
    if (!mainDefined) {
        throw std::runtime_error(
            "Error de compilacion: el programa no tiene un bloque main{}. "
            "El punto de entrada es obligatorio.");
    }
}

void CodeGenerator::genVarDecl(ASTNode* node) {
    std::string qname = qualifyVar(
        node->data.varDecl.name,
        "var",
        node->data.varDecl.type
    );
    if (node->data.varDecl.assignment != nullptr) {
        std::string val = genExpr(node->data.varDecl.assignment);
        emit(Instruction(INSTRUCTION_ASSIGN, qname, val));
    }
}

void CodeGenerator::genAssign(ASTNode* node) {
    std::string qname = resolveVar(node->data.assign.name);
    std::string val   = genExpr(node->data.assign.expression);
    emit(Instruction(INSTRUCTION_ASSIGN, qname, val));
}

void CodeGenerator::genIOOut(ASTNode* node) {
    std::string val = genExpr(node->data.unaryOp.operand);
    emit(Instruction(INSTRUCTION_PRINT, val));
}

void CodeGenerator::genIOOutNL(ASTNode* node) {
    std::string val = genExpr(node->data.unaryOp.operand);
    emit(Instruction(INSTRUCTION_PRINTLN, val));
}

void CodeGenerator::genIOIn(ASTNode* node) {
    std::string qname = resolveVar(node->data.stringValue);
    emit(Instruction(INSTRUCTION_READ, qname));
}

void CodeGenerator::genReturn(ASTNode* node) {
    if (node->data.unaryOp.operand == nullptr) {
        emit(Instruction(INSTRUCTION_RETURN));
    } else {
        std::string val = genExpr(node->data.unaryOp.operand);
        emit(Instruction(INSTRUCTION_RETURN, "", val));
    }
}

std::string CodeGenerator::genBinaryOp(ASTNode* node) {
    std::string left  = genExpr(node->data.binOp.left);
    std::string right = genExpr(node->data.binOp.right);
    std::string op    = getOperatorName(node->data.binOp.op);
    std::string temp  = newTemp();
    emit(Instruction(INSTRUCTION_OP, temp, left, right, op));
    return temp;
}

std::string CodeGenerator::genUnaryOp(ASTNode* node) {
    std::string operand = genExpr(node->data.unaryOp.operand);
    std::string op      = getOperatorName(node->data.unaryOp.op);
    std::string temp    = newTemp();
    emit(Instruction(INSTRUCTION_UNARY, temp, operand, "", op));
    return temp;
}

// ─── IF ───────────────────────────────────────────────────────────────────────
// Patron:
//   evaluar condicion → t0
//   if_false t0 goto L_else
//   [then body]
//   goto L_end
//   L_else:
//   [else body]   (si existe)
//   L_end:
void CodeGenerator::genIf(ASTNode* node) {
    std::string labelElse = newLabel();
    std::string labelEnd  = newLabel();

    // Evaluar condición (antes de entrar al scope)
    std::string cond = genExpr(node->data.ifStmt.condition);
    emit(Instruction(INSTRUCTION_IF_FALSE_GOTO, labelElse, cond));

    // Cuerpo del then — scope propio
    enterScope("if");
    genBlock(node->data.ifStmt.thenBranch);
    exitScope();

    emit(Instruction(INSTRUCTION_GOTO, labelEnd));
    emit(Instruction(INSTRUCTION_LABEL, labelElse));

    // Cuerpo del else — scope propio
    if (node->data.ifStmt.elseBranch != nullptr) {
        enterScope("else");
        ASTNode* current = node->data.ifStmt.elseBranch;
        while (current != nullptr) {
            genStmt(current);
            current = current->next;
        }
        exitScope();
    }

    emit(Instruction(INSTRUCTION_LABEL, labelEnd));
}


void CodeGenerator::genArrayDecl(ASTNode* node) {
    std::string qname = qualifyVar(
        node->data.arrayDecl.name,
        "var",
        node->data.arrayDecl.elemType
    );

    if (node->data.arrayDecl.init == nullptr) return;

    ASTNode* initVal = node->data.arrayDecl.init;
    int index = 0;
    while (initVal != nullptr) {
        std::string val = genExpr(initVal);
        std::string idx = std::to_string(index);
        emit(Instruction(INSTRUCTION_ARRAY_STORE, val, qname, idx));
        index++;
        initVal = initVal->next;
    }
}


// ─── WHILE ────────────────────────────────────────────────────────────────────
// Patron:
//   L_start:
//   evaluar condicion → t0
//   if_false t0 goto L_end
//   [body]
//   goto L_start
//   L_end:
void CodeGenerator::genWhile(ASTNode* node) {
    std::string labelStart = newLabel();
    std::string labelEnd   = newLabel();

    emit(Instruction(INSTRUCTION_LABEL, labelStart));
    std::string cond = genExpr(node->data.whileStmt.condition);
    emit(Instruction(INSTRUCTION_IF_FALSE_GOTO, labelEnd, cond));

    enterScope("while");
    genBlock(node->data.whileStmt.body);
    exitScope();

    emit(Instruction(INSTRUCTION_GOTO, labelStart));
    emit(Instruction(INSTRUCTION_LABEL, labelEnd));
}

// ─── DO-WHILE ─────────────────────────────────────────────────────────────────
// Patron:
//   L_start:
//   [body]
//   evaluar condicion → t0
//   if t0 goto L_start
// Diferencia con while: el cuerpo se ejecuta ANTES de evaluar la condición
void CodeGenerator::genDoWhile(ASTNode* node) {
    std::string labelStart = newLabel();

    emit(Instruction(INSTRUCTION_LABEL, labelStart));

    enterScope("do");
    genBlock(node->data.whileStmt.body);
    exitScope();

    std::string cond = genExpr(node->data.whileStmt.condition);
    emit(Instruction(INSTRUCTION_IF_GOTO, labelStart, cond));
}

// ─── FOR ──────────────────────────────────────────────────────────────────────
// Patron:
//   [init]
//   L_start:
//   evaluar condicion → t0
//   if_false t0 goto L_end
//   [body]
//   [step]
//   goto L_start
//   L_end:
void CodeGenerator::genFor(ASTNode* node) {
    std::string labelStart = newLabel();
    std::string labelEnd   = newLabel();

    // El init (declaración o asignación) vive dentro del scope del for
    enterScope("for");

    if (node->data.forStmt.init != nullptr) {
        genStmt(node->data.forStmt.init);
    }

    emit(Instruction(INSTRUCTION_LABEL, labelStart));
    std::string cond = genExpr(node->data.forStmt.condition);
    emit(Instruction(INSTRUCTION_IF_FALSE_GOTO, labelEnd, cond));

    genBlock(node->data.forStmt.body);

    if (node->data.forStmt.step != nullptr) {
        genStmt(node->data.forStmt.step);
    }

    emit(Instruction(INSTRUCTION_GOTO, labelStart));
    emit(Instruction(INSTRUCTION_LABEL, labelEnd));

    exitScope();
}

// ─── SWITCH ───────────────────────────────────────────────────────────────────
// Patron para cada case:
//   evaluar expr del switch → t0
//   evaluar valor del case  → t1
//   t2 = t0 == t1
//   if_false t2 goto L_next_case
//   [body del case]
//   goto L_end
//   L_next_case:
//   ...
//   L_end:
void CodeGenerator::genSwitch(ASTNode* node) {
    std::string labelEnd  = newLabel();
    std::string switchVal = genExpr(node->data.switchStmt.expr);

    ASTNode* caseNode = node->data.switchStmt.cases;
    while (caseNode != nullptr) {
        std::string labelNext = newLabel();

        if (caseNode->data.caseStmt.value != nullptr) {
            std::string caseVal = genExpr(caseNode->data.caseStmt.value);
            std::string temp    = newTemp();
            emit(Instruction(INSTRUCTION_OP, temp, switchVal, caseVal, "=="));
            emit(Instruction(INSTRUCTION_IF_FALSE_GOTO, labelNext, temp));
        }

        if (caseNode->data.caseStmt.body != nullptr) {
            enterScope("case");
            genBlock(caseNode->data.caseStmt.body);
            exitScope();
        }

        emit(Instruction(INSTRUCTION_GOTO, labelEnd));
        emit(Instruction(INSTRUCTION_LABEL, labelNext));
        caseNode = caseNode->next;
    }

    emit(Instruction(INSTRUCTION_LABEL, labelEnd));
}

// ─── FUNC DECL ────────────────────────────────────────────────────────────────
// Patron:
//   begin_func f
//   declare f_F_param_X : tipo param
//   declare f_F_loc_0_0_var_Y : tipo
//   [body]
//   end_func f
void CodeGenerator::genFuncDecl(ASTNode* node) {
    std::string name = node->data.funcDecl.name;

    // Redirigir todas las instrucciones de esta función al buffer de funciones
    inFuncDecl = true;

    // Resetear contexto de scope para esta función
    currentFunction = name;
    scopeCounter    = 0;
    scopeDepth      = 0;
    scopeStack.clear();
    varMapStack.clear();

    emit(Instruction(INSTRUCTION_FUNC_BEGIN, name));

    // Entrar al scope del cuerpo de la función (loc)
    enterScope("loc");

    // Declarar parámetros en el scope local con kind "param"
    ASTNode* param = node->data.funcDecl.params;
    while (param != nullptr) {
        std::string pname = param->data.varDecl.name;
        DataType    ptype = param->data.varDecl.type;
        std::string qname = "f_" + name + "_param_" + pname;
        varMapStack.back()[pname] = qname;
        emit(Instruction(INSTRUCTION_DECLARE, qname, dataTypeToString(ptype), "param"));
        param = param->next;
    }

    // Cuerpo de la función (puede ser NULL si es prototipo)
    if (node->data.funcDecl.body != nullptr) {
        genBlock(node->data.funcDecl.body);
    }

    exitScope();

    emit(Instruction(INSTRUCTION_FUNC_END, name));

    // Limpiar contexto al salir (código global posterior no tiene función)
    inFuncDecl      = false;
    currentFunction = "";
    scopeStack.clear();
    varMapStack.clear();
}

// ─── MAIN (punto de entrada) ──────────────────────────────────────────────────
// Patron:
//   program_begin
//   declare f_main_param_... (ninguno, main no tiene parámetros)
//   [body]
//   program_end
void CodeGenerator::genMain(ASTNode* node) {
    mainDefined = true;

    currentFunction = "main";
    scopeCounter    = 0;
    scopeDepth      = 0;
    scopeStack.clear();
    varMapStack.clear();

    emit(Instruction(INSTRUCTION_PROGRAM_BEGIN));

    enterScope("loc");

    if (node->data.unaryOp.operand != nullptr) {
        genBlock(node->data.unaryOp.operand);
    }

    exitScope();

    emit(Instruction(INSTRUCTION_PROGRAM_END));

    currentFunction = "";
    scopeStack.clear();
    varMapStack.clear();
}

// ─── FUNC CALL ────────────────────────────────────────────────────────────────
// Patron:
//   param arg1
//   param arg2
//   ...
//   t0 = call f, N
// Los argumentos se pasan con INSTRUCTION_PARAM antes del call.
std::string CodeGenerator::genFuncCall(ASTNode* node) {
    std::string name = node->data.funcCall.name;

    // Emitir cada argumento como param
    int argCount = 0;
    ASTNode* arg = node->data.funcCall.args;
    while (arg != nullptr) {
        std::string argVal = genExpr(arg);
        emit(Instruction(INSTRUCTION_PARAM, argVal));
        argCount++;
        arg = arg->next;
    }

    // Llamar la función, resultado en un temporal
    std::string temp = newTemp();
    emit(Instruction(INSTRUCTION_CALL, temp, name, std::to_string(argCount)));
    return temp;
}

// ─── ARRAY ACCESS ─────────────────────────────────────────────────────────────
// Patron: t0 = a[i]
std::string CodeGenerator::genArrayAccess(ASTNode* node) {
    std::string arrName = resolveVar(node->data.arrayAccess.name);
    std::string index   = genExpr(node->data.arrayAccess.index);
    std::string temp    = newTemp();
    emit(Instruction(INSTRUCTION_ARRAY_LOAD, temp, arrName, index));
    return temp;
}

// ─── ARRAY ASSIGN ─────────────────────────────────────────────────────────────
// Patron: a[i] = val
// createArrayAssignNode guarda en arrayDecl: name=nombre, size=indice, init=valor
void CodeGenerator::genArrayAssign(ASTNode* node) {
    std::string arrName = resolveVar(node->data.arrayDecl.name);
    std::string index   = genExpr(node->data.arrayDecl.size);
    std::string val     = genExpr(node->data.arrayDecl.init);
    emit(Instruction(INSTRUCTION_ARRAY_STORE, val, arrName, index));
}