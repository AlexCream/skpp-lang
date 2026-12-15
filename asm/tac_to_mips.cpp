/*
 * tac_to_mips.cpp — Traductor TAC (.skptac) -> MIPS para MARS 4.5
 *
 * Compilar:  g++ -std=c++17 -O2 -o tac_to_mips tac_to_mips.cpp
 * Uso:       ./tac_to_mips entrada.skptac [salida.asm]
 *
 * Convenciones del código generado:
 *   - Todas las variables y temporales viven en .data (memoria estática)
 *   - Enteros / bool  → .word  / lw / sw / registros $t0-$t2
 *   - Reales          → .float / l.s / s.s / registros $f0-$f2
 *   - Parámetros: se pasan copiando al slot .data del callee
 *   - Retorno: enteros en $v0, reales en $f0
 *   - Funciones que llaman a otras guardan/restauran $ra en la pila
 *   - Concatenación de strings → cadena de syscalls de print
 */

#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <regex>
#include <set>
#include <sstream>
#include <string>
#include <vector>

// ─── Utilidades de cadena ─────────────────────────────────────────────────

static std::string trim(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == std::string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

static bool startsWith(const std::string& s, const std::string& p) {
    return s.size() >= p.size() && s.substr(0, p.size()) == p;
}

static bool isIntLiteral(const std::string& s) {
    if (s.empty()) return false;
    size_t i = (s[0] == '-') ? 1 : 0;
    if (i == s.size()) return false;
    for (; i < s.size(); ++i)
        if (!std::isdigit(s[i])) return false;
    return true;
}

static bool isFloatLiteral(const std::string& s) {
    if (s.empty()) return false;
    bool hasDot = false, hasDigit = false;
    size_t i = (s[0] == '-') ? 1 : 0;
    for (; i < s.size(); ++i) {
        if (s[i] == '.') { if (hasDot) return false; hasDot = true; }
        else if (std::isdigit(s[i])) hasDigit = true;
        else if (s[i] == 'e' || s[i] == 'E') break;
        else return false;
    }
    return hasDigit && hasDot;
}

static bool isStrLiteral(const std::string& s) {
    return s.size() >= 2 && s.front() == '"' && s.back() == '"';
}

// Devuelve: "int"|"real"|"bool"|"strlit"|"" (si no es literal)
static std::string literalType(const std::string& s) {
    if (s == "true" || s == "false") return "bool";
    if (isStrLiteral(s))             return "strlit";
    if (isFloatLiteral(s))           return "real";
    if (isIntLiteral(s))             return "int";
    return "";
}

// ─── Clase Traductora ─────────────────────────────────────────────────────

class Translator {
public:
    explicit Translator(const std::string& src);
    std::string translate();

private:
    // Líneas fuente (sin START/END/vacías)
    std::vector<std::string> lines;

    // Tipos de variables: nombre → "int"|"real"|"bool"|"strchain"
    std::map<std::string, std::string> types;

    // Parámetros por función en orden de declaración
    std::map<std::string, std::vector<std::string>> funcParams;

    // Tipo de retorno por función
    std::map<std::string, std::string> retTypes;

    // Funciones que llaman a otras (necesitan guardar $ra)
    std::set<std::string> callsSubfuncs;

    // Variables de scope global
    std::set<std::string> globals;

    // Constantes float: valor → label .data
    std::map<std::string, std::string> fConstMap;
    std::vector<std::pair<std::string, std::string>> fConsts; // (label, valor)
    int fConstIdx = 0;

    // Literales de cadena: contenido → label .data
    std::map<std::string, std::string> strMap;
    std::vector<std::pair<std::string, std::string>> strLabels; // (label, contenido)
    int strIdx = 0;

    // Cadenas de concatenación: temp → [pieza, ...]
    std::map<std::string, std::vector<std::string>> strChains;

    // Estado de generación
    std::string currentFunc;
    std::string currentExit;
    std::vector<std::string> paramQueue;
    int labelCounter = 0;

    // ── Análisis ─────────────────────────────────────────────────────────

    void analyze();
    void collectAllVars();   // registra toda variable referenciada en .data
    void propagateTypes();
    void inferReturnTypes();
    void inferCallResults();

    // ── Helpers de tipo ──────────────────────────────────────────────────

    std::string typeOf(const std::string& name) const;
    bool isReal(const std::string& name) const { return typeOf(name) == "real"; }
    bool isStrType(const std::string& name) const {
        auto t = typeOf(name);
        return t == "strlit" || t == "strchain";
    }

    // ── Helpers de código ────────────────────────────────────────────────

    std::string getFConst(const std::string& val);
    std::string getStrLabel(const std::string& content);
    int nextLbl() { return ++labelCounter; }

    // Carga `name` en ireg (int) o freg (float)
    // Retorna {instrucciones, reg_usado, es_float}
    struct LoadResult { std::vector<std::string> instrs; std::string reg; bool isFloat; };
    LoadResult load(const std::string& name,
                    const std::string& ireg = "$t0",
                    const std::string& freg = "$f1") const;

    // Carga como float (convirtiendo si es entero)
    // Retorna {instrucciones, freg_resultado}
    std::pair<std::vector<std::string>, std::string>
    toFloat(const std::string& name,
            const std::string& ireg = "$t0",
            const std::string& freg = "$f1");

    // ── Generación .data / .text ─────────────────────────────────────────

    std::string genData();
    std::string varDecl(const std::string& name, const std::string& typ) const;
    std::string genText();
    std::vector<std::string> genFunc(const std::string& func,
                                      const std::vector<std::string>& body);

    // ── Traducción de instrucciones ──────────────────────────────────────

    std::vector<std::string> translateLine(const std::string& line);
    std::vector<std::string> emitAssign(const std::string& lhs, const std::string& rhs);
    std::vector<std::string> emitBinop(const std::string& lhs, const std::string& a,
                                        const std::string& op, const std::string& b);
    std::vector<std::string> emitUnary(const std::string& lhs, const std::string& a);
    std::vector<std::string> emitCall(const std::string& result, const std::string& func);
    std::vector<std::string> emitPrint(const std::string& val);
    std::vector<std::string> emitScan(const std::string& var);

    // Añadir indentación a todas las líneas
    static std::vector<std::string> indent(const std::vector<std::string>& v);
};

// ─── Constructor / Análisis ───────────────────────────────────────────────

Translator::Translator(const std::string& src) {
    std::istringstream ss(src);
    std::string line;
    while (std::getline(ss, line)) {
        line = trim(line);
        if (line.empty() || line == "START" || line == "END") continue;
        lines.push_back(line);
    }
    analyze();
}

void Translator::analyze() {
    static const std::regex reDeclare(R"(declare\s+(\S+)\s*:\s*(\S+))");
    static const std::regex reBegin(R"(begin_func\s+(\S+))");
    static const std::regex reEnd(R"(end_func\s+(\S+))");
    static const std::regex reCall(R"(call\s+\S+\s*,\s*(\S+))");
    static const std::regex reAssign(R"((\S+)\s*=\s*(.+))");
    std::smatch m;
    std::string curFunc;

    for (const auto& ln : lines) {
        if (std::regex_match(ln, m, reDeclare)) {
            std::string name = m[1], typ = m[2];
            std::transform(typ.begin(), typ.end(), typ.begin(), ::tolower);
            types[name] = typ;
            if (!curFunc.empty() && ln.find("_param_") != std::string::npos) {
                std::string prefix = "f_" + curFunc + "_param_";
                if (startsWith(name, prefix))
                    funcParams[curFunc].push_back(name);
            }
            continue;
        }
        if (std::regex_match(ln, m, reBegin)) { curFunc = m[1]; continue; }
        if (std::regex_match(ln, m, reEnd))   { curFunc = "";   continue; }
        if (std::regex_match(ln, m, reCall)) {
            if (!curFunc.empty()) callsSubfuncs.insert(curFunc);
            continue;
        }
        if (curFunc.empty() && std::regex_match(ln, m, reAssign)) {
            std::string lhs = m[1], rhs = trim(m[2]);
            globals.insert(lhs);
            std::string t = literalType(rhs);
            if (!t.empty() && types.find(lhs) == types.end())
                types[lhs] = t;
        }
    }

    collectAllVars();    // garantiza slots .data para variables sin declare
    propagateTypes();
    inferReturnTypes();
    inferCallResults();
    propagateTypes();
    // Segunda ronda: funciones que retornan el resultado de otra función
    // (ej. TANGENTE retorna t48/t49 que son resultados de call SENO/COSENO)
    // necesitan que inferCallResults ya haya tipado t48/t49 antes de que
    // inferReturnTypes pueda determinar el retorno de TANGENTE.
    inferReturnTypes();
    inferCallResults();
    propagateTypes();
}

// Escanea todas las líneas y registra en globals cualquier variable que se
// use como operando o destino pero que no venga de un 'declare'.
// Esto garantiza que variables como X, Y, SELECT obtengan un slot en .data
// incluso cuando el TAC las usa sin declararlas explícitamente.
void Translator::collectAllVars() {
    static const std::regex reBegin(R"(begin_func\s+\S+)");
    static const std::regex reEnd(R"(end_func\s+\S+)");
    static const std::regex reBin(R"((\S+)\s*=\s*("[^"]*"|\S+)\s*(==|!=|<=|>=|<|>|\|\||&&|\+|-|\*|/)\s*(.+))");
    static const std::regex reUnary(R"((\S+)\s*=\s*-\s*(\S+))");
    static const std::regex reAssign(R"((\S+)\s*=\s*(\S+))");
    static const std::regex reScan(R"(scan\s+(\S+))");
    static const std::regex reReturn(R"(return\s+(\S+))");
    static const std::regex reIfAny(R"((?:if|ifFalse)\s+(\S+)\s+goto\s+\S+)");
    static const std::regex reTmp(R"(^t\d+$)");
    static const std::regex reLbl(R"(L\d+)");
    std::smatch m;

    // Añade 'name' a globals si parece una variable "libre"
    // (no literal, no temporal t\d+, no nombre calificado f_…, no etiqueta L\d+)
    auto reg = [&](const std::string& raw) {
        std::string name = trim(raw);
        if (name.empty()) return;
        if (!literalType(name).empty()) return;      // literal numérico / bool / string
        if (name == "true" || name == "false") return;
        if (std::regex_match(name, reTmp)) return;   // temporal t0, t1, …
        if (startsWith(name, "f_")) return;          // nombre calificado f_FUNC_…
        if (std::regex_match(name, reLbl)) return;   // etiqueta L42
        globals.insert(name);
    };

    for (const auto& ln : lines) {
        if (std::regex_match(ln, m, reBegin)) continue;
        if (std::regex_match(ln, m, reEnd))   continue;

        if (std::regex_match(ln, m, reBin)) {
            reg(m[1]); reg(m[2]); reg(trim(m[4])); continue;
        }
        if (std::regex_match(ln, m, reUnary)) {
            reg(m[1]); reg(m[2]); continue;
        }
        if (std::regex_match(ln, m, reScan))   { reg(m[1]); continue; }
        if (std::regex_match(ln, m, reReturn)) { reg(m[1]); continue; }
        if (std::regex_match(ln, m, reIfAny))  { reg(m[1]); continue; }
        if (std::regex_match(ln, m, reAssign)) {
            reg(m[1]); reg(m[2]); continue;
        }
    }
}

void Translator::propagateTypes() {
    static const std::set<std::string> CMP  = {"==","!=","<",">","<=",">="};
    static const std::set<std::string> BOOL = {"&&","||"};
    static const std::regex reBin(R"((\S+)\s*=\s*("[^"]*"|\S+)\s*(==|!=|<=|>=|<|>|\|\||&&|\+|-|\*|/)\s*(.+))");
    static const std::regex reUnary(R"((\S+)\s*=\s*-\s*(\S+))");
    static const std::regex reCopy(R"((\S+)\s*=\s*(\S+))");
    std::smatch m;

    bool changed = true;
    while (changed) {
        changed = false;
        for (const auto& ln : lines) {
            if (std::regex_match(ln, m, reBin)) {
                std::string lhs = m[1], a = m[2], op = m[3], b = trim(m[4]);

                // Propagación inversa: si la operación es aritmética real,
                // los operandos aún sin tipo también deben ser real.
                // Esto tipifica variables libres como Y cuando se usa en
                // expresiones donde el otro operando ya es real.
                bool useFloat = (isReal(a) || isReal(b)
                              || literalType(a) == "real"
                              || literalType(b) == "real");
                if (useFloat && !CMP.count(op) && !BOOL.count(op)) {
                    // Promover variables sin tipo o con tipo "int" a "real":
                    // una asignación global como "X = 0" tipifica X como int,
                    // pero si X participa en aritmética real debe ser real.
                    // No tocamos bool, strchain, strlit (tipos semánticos fijos).
                    auto upgrade = [&](const std::string& nm) {
                        if (literalType(nm).empty()) {
                            auto it = types.find(nm);
                            if (it == types.end() || it->second == "int") {
                                types[nm] = "real"; changed = true;
                            }
                        }
                    };
                    upgrade(a);
                    upgrade(b);
                }

                // Sólo saltar si lhs ya tiene un tipo definitivo (no "int",
                // que puede ser un placeholder asignado antes de conocer el contexto).
                if (types.count(lhs) && types[lhs] != "int") continue;
                std::string newT;
                if (CMP.count(op) || BOOL.count(op)) {
                    newT = "bool";
                } else if (op == "+" && (isStrType(a) || isStrType(b)
                                          || literalType(a) == "strlit"
                                          || literalType(b) == "strlit")) {
                    newT = "strchain";
                } else if (isReal(a) || isReal(b)
                            || literalType(a) == "real"
                            || literalType(b) == "real") {
                    newT = "real";
                } else {
                    std::string ta = typeOf(a);
                    if (ta == "int" || ta == "bool") newT = ta;
                }
                if (!newT.empty()) {
                    auto& cur = types[lhs];
                    if (cur != newT) { cur = newT; changed = true; }
                }
                continue;
            }
            if (std::regex_match(ln, m, reUnary)) {
                std::string lhs = m[1], a = m[2];
                if (!types.count(lhs)) {
                    std::string ta = typeOf(a);
                    types[lhs] = (ta == "int" || ta == "real") ? ta : "real";
                    changed = true;
                }
                continue;
            }
            if (std::regex_match(ln, m, reCopy)) {
                std::string lhs = m[1], rhs = m[2];
                std::string t = typeOf(rhs);
                if (!t.empty() && t != "strlit") {
                    auto& cur = types[lhs];
                    // Promueve "int" a "real" igual que en binops
                    if (cur != t && (cur.empty() || (t == "real" && cur == "int"))) {
                        cur = t; changed = true;
                    }
                }
            }
        }
    }
}

void Translator::inferReturnTypes() {
    static const std::regex reBegin(R"(begin_func\s+(\S+))");
    static const std::regex reEnd(R"(end_func\s+(\S+))");
    static const std::regex reReturn(R"(return(?:\s+(.+))?)");
    std::smatch m;
    std::string curFunc;

    for (const auto& ln : lines) {
        if (std::regex_match(ln, m, reBegin)) { curFunc = m[1]; continue; }
        if (std::regex_match(ln, m, reEnd))   { curFunc = "";   continue; }
        if (!curFunc.empty() && std::regex_match(ln, m, reReturn)) {
            std::string val = trim(m[1].str());
            if (!val.empty()) {
                std::string t = typeOf(val);
                if (!retTypes.count(curFunc) || t == "real")
                    retTypes[curFunc] = t;
            }
        }
    }
}

void Translator::inferCallResults() {
    static const std::regex reCall(R"(call\s+(\S+)\s*,\s*(\S+))");
    std::smatch m;
    for (const auto& ln : lines) {
        if (std::regex_match(ln, m, reCall)) {
            std::string result = m[1], func = m[2];
            auto it = retTypes.find(func);
            std::string rtype = (it != retTypes.end()) ? it->second : "int";
            // Promueve "int" a "real" si la función retorna real
            auto& cur = types[result];
            if (cur != rtype && (cur.empty() || (rtype == "real" && cur == "int"))) {
                cur = rtype;
            }
        }
    }
}

// ─── Helpers de tipo ─────────────────────────────────────────────────────

std::string Translator::typeOf(const std::string& name) const {
    std::string lt = literalType(name);
    if (!lt.empty()) return lt;
    auto it = types.find(name);
    return (it != types.end()) ? it->second : "int";
}

// ─── Helpers de código ───────────────────────────────────────────────────

std::string Translator::getFConst(const std::string& val) {
    auto it = fConstMap.find(val);
    if (it != fConstMap.end()) return it->second;
    std::string lbl = "__f" + std::to_string(fConstIdx++);
    fConstMap[val] = lbl;
    fConsts.push_back({lbl, val});
    return lbl;
}

std::string Translator::getStrLabel(const std::string& content) {
    auto it = strMap.find(content);
    if (it != strMap.end()) return it->second;
    std::string lbl = "__s" + std::to_string(strIdx++);
    strMap[content] = lbl;
    strLabels.push_back({lbl, content});
    return lbl;
}

Translator::LoadResult
Translator::load(const std::string& name,
                 const std::string& ireg,
                 const std::string& freg) const {
    std::string t = typeOf(name);
    if (t == "real") {
        std::string lbl;
        std::string lt = literalType(name);
        if (lt == "real") {
            // necesita fConst (mutable), usar cast-away
            lbl = const_cast<Translator*>(this)->getFConst(name);
            return {{"l.s " + freg + ", " + lbl}, freg, true};
        } else if (lt == "int") {
            std::string fval = std::to_string(static_cast<double>(std::stoi(name)));
            lbl = const_cast<Translator*>(this)->getFConst(fval);
            return {{"l.s " + freg + ", " + lbl}, freg, true};
        } else {
            return {{"l.s " + freg + ", " + name}, freg, true};
        }
    }
    // int / bool
    if (name == "true")  return {{"li " + ireg + ", 1"}, ireg, false};
    if (name == "false") return {{"li " + ireg + ", 0"}, ireg, false};
    std::string lt = literalType(name);
    if (lt == "int" || lt == "bool")
        return {{"li " + ireg + ", " + name}, ireg, false};
    return {{"lw " + ireg + ", " + name}, ireg, false};
}

std::pair<std::vector<std::string>, std::string>
Translator::toFloat(const std::string& name,
                    const std::string& ireg,
                    const std::string& freg) {
    std::string t  = typeOf(name);
    std::string lt = literalType(name);

    if (t == "real") {
        auto r = load(name, ireg, freg);
        return {r.instrs, freg};
    }
    if (lt == "int") {
        std::string fval = std::to_string(static_cast<double>(std::stoi(name)));
        std::string lbl = getFConst(fval);
        return {{"l.s " + freg + ", " + lbl}, freg};
    }
    // Variable entera → convertir
    return {{ "lw " + ireg + ", " + name,
              "mtc1 " + ireg + ", " + freg,
              "cvt.s.w " + freg + ", " + freg }, freg};
}

// ─── Generación .data ─────────────────────────────────────────────────────

std::string Translator::varDecl(const std::string& name, const std::string& typ) const {
    if (typ == "real") return "    " + name + ": .float 0.0";
    return "    " + name + ": .word 0";
}

std::string Translator::genData() {
    std::ostringstream o;
    o << ".data\n"
      << "    # --- Constantes del sistema ---\n"
      << "    __false: .word 0\n"
      << "    __true:  .word 1\n"
      << "    __nl:    .asciiz \"\\n\"\n\n";

    // Recopilar todas las variables que van al .data
    std::set<std::string> allVars;
    for (const auto& [n, t] : types)
        if (t != "strlit" && t != "strchain") allVars.insert(n);
    for (const auto& g : globals) allVars.insert(g);

    // Clasificar: global, por función, temporales
    std::map<std::string, std::vector<std::pair<std::string,std::string>>> funcVars;
    std::vector<std::pair<std::string,std::string>> globalVars, tempVars;

    for (const auto& name : allVars) {
        std::string typ = types.count(name) ? types.at(name) : "int";
        static const std::regex reTmp(R"(^t\d+$)");
        if (std::regex_match(name, reTmp)) {
            tempVars.push_back({name, typ});
        } else if (startsWith(name, "f_")) {
            // f_FUNC_... → extraer nombre de función
            std::string rest = name.substr(2);
            size_t us = rest.find('_');
            std::string func = (us != std::string::npos) ? rest.substr(0, us) : rest;
            funcVars[func].push_back({name, typ});
        } else {
            globalVars.push_back({name, typ});
        }
    }

    if (!globalVars.empty()) {
        o << "    # --- Variables globales ---\n";
        for (const auto& [n, t] : globalVars)
            o << varDecl(n, t) << "\n";
        o << "\n";
    }
    for (const auto& [func, vars] : funcVars) {
        o << "    # --- Función " << func << " ---\n";
        for (const auto& [n, t] : vars)
            o << varDecl(n, t) << "\n";
        o << "\n";
    }
    if (!tempVars.empty()) {
        // Ordenar temporales numéricamente
        std::sort(tempVars.begin(), tempVars.end(),
                  [](const auto& a, const auto& b) {
                      return std::stoi(a.first.substr(1)) < std::stoi(b.first.substr(1));
                  });
        o << "    # --- Temporales ---\n";
        for (const auto& [n, t] : tempVars)
            o << varDecl(n, t) << "\n";
        o << "\n";
    }
    if (!fConsts.empty()) {
        o << "    # --- Constantes flotantes ---\n";
        for (const auto& [lbl, val] : fConsts)
            o << "    " << lbl << ": .float " << val << "\n";
        o << "\n";
    }
    if (!strLabels.empty()) {
        o << "    # --- Literales de cadena ---\n";
        for (const auto& [lbl, content] : strLabels)
            o << "    " << lbl << ": .asciiz \"" << content << "\"\n";
        o << "\n";
    }
    return o.str();
}

// ─── Generación .text ─────────────────────────────────────────────────────

std::vector<std::string> Translator::indent(const std::vector<std::string>& v) {
    std::vector<std::string> out;
    for (const auto& l : v)
        out.push_back("    " + l);
    return out;
}

std::string Translator::genText() {
    std::ostringstream o;
    o << ".text\n.globl main\n\n";

    // Separar scope global de funciones
    std::vector<std::string> globalLines;
    std::map<std::string, std::vector<std::string>> funcSections;
    std::vector<std::string> funcOrder;
    std::string curFunc;

    for (const auto& ln : lines) {
        std::smatch m;
        static const std::regex reBegin(R"(begin_func\s+(\S+))");
        static const std::regex reEnd(R"(end_func\s+(\S+))");
        if (std::regex_match(ln, m, reBegin)) {
            curFunc = m[1]; funcOrder.push_back(curFunc); continue;
        }
        if (std::regex_match(ln, m, reEnd)) { curFunc = ""; continue; }
        if (!curFunc.empty()) funcSections[curFunc].push_back(ln);
        else globalLines.push_back(ln);
    }

    // main
    o << "main:\n";
    paramQueue.clear();
    for (const auto& ln : globalLines) {
        auto asm_ = translateLine(ln);
        for (const auto& l : indent(asm_)) o << l << "\n";
    }
    o << "\n";

    // Funciones (en orden de aparición)
    for (const auto& func : funcOrder) {
        auto body = genFunc(func, funcSections[func]);
        for (const auto& l : body) o << l << "\n";
        o << "\n";
    }
    return o.str();
}

std::vector<std::string>
Translator::genFunc(const std::string& func,
                    const std::vector<std::string>& body) {
    bool needsRA = callsSubfuncs.count(func);
    std::string exitLbl = "__exit_" + func;

    currentFunc = func;
    currentExit = exitLbl;
    paramQueue.clear();

    std::vector<std::string> out;
    out.push_back("FUNCTION_" + func + ":");
    if (needsRA) {
        out.push_back("    addi $sp, $sp, -4");
        out.push_back("    sw $ra, 0($sp)");
    }
    for (const auto& ln : body) {
        auto asm_ = translateLine(ln);
        for (const auto& l : indent(asm_)) out.push_back(l);
    }
    out.push_back("    " + exitLbl + ":");
    if (needsRA) {
        out.push_back("    lw $ra, 0($sp)");
        out.push_back("    addi $sp, $sp, 4");
    }
    out.push_back("    jr $ra");
    return out;
}

// ─── Traducción de instrucciones ─────────────────────────────────────────

std::vector<std::string> Translator::translateLine(const std::string& line) {
    if (line.empty()) return {};

    static const std::regex reLabel(R"((L\w+):)");
    static const std::regex reGoto(R"(goto\s+(\S+))");
    static const std::regex reIf(R"(if\s+(\S+)\s+goto\s+(\S+))");
    static const std::regex reIfFalse(R"(ifFalse\s+(\S+)\s+goto\s+(\S+))");
    static const std::regex reReturn(R"(return(?:\s+(.+))?)");
    static const std::regex reDeclare(R"(declare\s+.+)");
    static const std::regex reParam(R"(param\s+(\S+))");
    static const std::regex reCall(R"(call\s+(\S+)\s*,\s*(\S+))");
    static const std::regex rePrint(R"(print\s+(.+))");
    static const std::regex rePrintln(R"(println\s+(.+))");
    static const std::regex reScan(R"(scan\s+(\S+))");
    static const std::regex reUnary(R"((\S+)\s*=\s*-\s*(\S+))");
    static const std::regex reBin(R"((\S+)\s*=\s*("[^"]*"|\S+)\s*(==|!=|<=|>=|<|>|\|\||&&|\+|-|\*|/)\s*(.+))");
    static const std::regex reAssign(R"((\S+)\s*=\s*(.+))");

    std::smatch m;

    if (std::regex_match(line, m, reLabel))
        return {m[1].str() + ":"};

    if (line == "program_begin") return {"# --- inicio del programa ---"};
    if (line == "program_end")   return {"# --- fin del programa ---", "li $v0, 10", "syscall"};
    if (line == "exit")          return {"li $v0, 10", "syscall"};

    if (std::regex_match(line, m, reGoto))
        return {"j " + m[1].str()};

    if (std::regex_match(line, m, reIf)) {
        auto r = load(m[1]);
        std::vector<std::string> out = r.instrs;
        out.push_back("bnez " + r.reg + ", " + m[2].str());
        return out;
    }
    if (std::regex_match(line, m, reIfFalse)) {
        auto r = load(m[1]);
        std::vector<std::string> out = r.instrs;
        out.push_back("beqz " + r.reg + ", " + m[2].str());
        return out;
    }
    if (std::regex_match(line, m, reReturn)) {
        std::string val = trim(m[1].str());
        std::vector<std::string> out;
        if (!val.empty()) {
            if (isReal(val)) {
                auto [ins, fr] = toFloat(val, "$t0", "$f0");
                out.insert(out.end(), ins.begin(), ins.end());
                if (fr != "$f0") out.push_back("mov.s $f0, " + fr);
            } else {
                auto r = load(val, "$v0");
                out.insert(out.end(), r.instrs.begin(), r.instrs.end());
                if (r.reg != "$v0") out.push_back("move $v0, " + r.reg);
            }
        }
        if (!currentExit.empty())
            out.push_back("j " + currentExit);
        return out;
    }
    if (std::regex_match(line, m, reDeclare)) return {};
    if (line.rfind("begin_func", 0) == 0 || line.rfind("end_func", 0) == 0) return {};

    if (std::regex_match(line, m, reParam)) {
        paramQueue.push_back(m[1]);
        return {};
    }
    if (std::regex_match(line, m, reCall))
        return emitCall(m[1], m[2]);

    if (std::regex_match(line, m, rePrint))
        return emitPrint(trim(m[1]));

    if (std::regex_match(line, m, rePrintln)) {
        auto out = emitPrint(trim(m[1]));
        out.push_back("li $v0, 11");
        out.push_back("li $a0, 10");
        out.push_back("syscall");
        return out;
    }
    if (std::regex_match(line, m, reScan))
        return emitScan(m[1]);

    // Unario ANTES que binario (evitar que t = - x case en binario)
    if (std::regex_match(line, m, reUnary))
        return emitUnary(m[1], m[2]);

    if (std::regex_match(line, m, reBin))
        return emitBinop(m[1], m[2], m[3], trim(m[4]));

    if (std::regex_match(line, m, reAssign))
        return emitAssign(m[1], trim(m[2]));

    return {"# TODO: " + line};
}

// ─── Emisores ─────────────────────────────────────────────────────────────

std::vector<std::string>
Translator::emitAssign(const std::string& lhs, const std::string& rhs) {
    // Propagación de cadenas
    if (literalType(rhs) == "strlit") {
        strChains[lhs] = {rhs};
        types[lhs] = "strchain";
        return {};
    }
    if (types.count(rhs) && types[rhs] == "strchain") {
        strChains[lhs] = strChains.count(rhs) ? strChains[rhs] : std::vector<std::string>{rhs};
        types[lhs] = "strchain";
        return {};
    }
    std::vector<std::string> out;
    if (isReal(lhs) || isReal(rhs)) {
        types[lhs] = "real";
        auto [ins, fr] = toFloat(rhs, "$t0", "$f1");
        out.insert(out.end(), ins.begin(), ins.end());
        out.push_back("s.s " + fr + ", " + lhs);
    } else {
        if (!types.count(lhs)) types[lhs] = typeOf(rhs);
        auto r = load(rhs, "$t0");
        out.insert(out.end(), r.instrs.begin(), r.instrs.end());
        out.push_back("sw " + r.reg + ", " + lhs);
    }
    return out;
}

std::vector<std::string>
Translator::emitBinop(const std::string& lhs, const std::string& a,
                       const std::string& op,  const std::string& b) {
    static const std::set<std::string> CMP  = {"==","!=","<",">","<=",">="};
    static const std::set<std::string> BOOL = {"&&","||"};
    std::vector<std::string> out;

    // Concatenación de strings
    if (op == "+" && (isStrType(a) || isStrType(b)
                       || literalType(a) == "strlit"
                       || literalType(b) == "strlit")) {
        std::vector<std::string> chain;
        if (types.count(a) && types[a] == "strchain")
            chain.insert(chain.end(), strChains[a].begin(), strChains[a].end());
        else chain.push_back(a);
        if (types.count(b) && types[b] == "strchain")
            chain.insert(chain.end(), strChains[b].begin(), strChains[b].end());
        else chain.push_back(b);
        strChains[lhs] = chain;
        types[lhs] = "strchain";
        return {};
    }

    bool useFloat = isReal(a) || isReal(b)
                 || literalType(a) == "real" || literalType(b) == "real";

    // Booleanos
    if (BOOL.count(op)) {
        types[lhs] = "bool";
        auto ra = load(a, "$t1"); auto rb = load(b, "$t2");
        out.insert(out.end(), ra.instrs.begin(), ra.instrs.end());
        out.insert(out.end(), rb.instrs.begin(), rb.instrs.end());
        out.push_back((op == "&&" ? "and" : "or") + std::string(" $t0, ")
                      + ra.reg + ", " + rb.reg);
        out.push_back("sw $t0, " + lhs);
        return out;
    }

    // Comparaciones
    if (CMP.count(op)) {
        types[lhs] = "bool";
        if (useFloat) {
            auto [ai, af] = toFloat(a, "$t0", "$f1");
            auto [bi, bf] = toFloat(b, "$t1", "$f2");
            out.insert(out.end(), ai.begin(), ai.end());
            out.insert(out.end(), bi.begin(), bi.end());
            // Instrucción float: c.xx.s $f1, $f2 → CC=1 si true
            static const std::map<std::string, std::pair<std::string,bool>> cmpMap = {
                {"<",  {"c.lt.s", false}}, {">",  {"c.lt.s", true}},
                {"<=", {"c.le.s", false}}, {">=", {"c.le.s", true}},
                {"==", {"c.eq.s", false}}, {"!=", {"c.eq.s", true}},
            };
            auto [instr, swap] = cmpMap.at(op);
            out.push_back(instr + " " + (swap ? bf + ", " + af : af + ", " + bf));
            int idx = nextLbl();
            std::string lt = "__ct" + std::to_string(idx),
                        le = "__ce" + std::to_string(idx);
            if (op == "!=")
                out.insert(out.end(), {"bc1f " + lt, "li $t0, 0", "j " + le,
                                       lt + ":", "li $t0, 1", le + ":"});
            else
                out.insert(out.end(), {"bc1t " + lt, "li $t0, 0", "j " + le,
                                       lt + ":", "li $t0, 1", le + ":"});
            out.push_back("sw $t0, " + lhs);
        } else {
            auto ra = load(a, "$t1"); auto rb = load(b, "$t2");
            out.insert(out.end(), ra.instrs.begin(), ra.instrs.end());
            out.insert(out.end(), rb.instrs.begin(), rb.instrs.end());
            static const std::map<std::string,std::string> sop =
                {{"==","seq"},{"!=","sne"},{"<","slt"},{">","sgt"},{"<=","sle"},{">=","sge"}};
            out.push_back(sop.at(op) + " $t0, " + ra.reg + ", " + rb.reg);
            out.push_back("sw $t0, " + lhs);
        }
        return out;
    }

    // Aritmética — el tipo del LHS queda determinado aquí para que
    // instrucciones posteriores (return, print) usen el path correcto.
    if (useFloat) {
        types[lhs] = "real";
        auto [ai, af] = toFloat(a, "$t0", "$f1");
        auto [bi, bf] = toFloat(b, "$t1", "$f2");
        out.insert(out.end(), ai.begin(), ai.end());
        out.insert(out.end(), bi.begin(), bi.end());
        static const std::map<std::string,std::string> fop =
            {{"+","add.s"},{"-","sub.s"},{"*","mul.s"},{"/","div.s"}};
        out.push_back(fop.at(op) + " $f0, " + af + ", " + bf);
        out.push_back("s.s $f0, " + lhs);
    } else {
        types[lhs] = "int";   // fuerza int aunque propagateTypes dijera "real"
        auto ra = load(a, "$t1"); auto rb = load(b, "$t2");
        out.insert(out.end(), ra.instrs.begin(), ra.instrs.end());
        out.insert(out.end(), rb.instrs.begin(), rb.instrs.end());
        if (op == "/") {
            out.push_back("div " + ra.reg + ", " + rb.reg);
            out.push_back("mflo $t0");
        } else if (op == "*") {
            out.push_back("mul $t0, " + ra.reg + ", " + rb.reg);
        } else {
            out.push_back((op == "+" ? "add" : "sub")
                          + std::string(" $t0, ") + ra.reg + ", " + rb.reg);
        }
        out.push_back("sw $t0, " + lhs);
    }
    return out;
}

std::vector<std::string>
Translator::emitUnary(const std::string& lhs, const std::string& a) {
    if (isReal(a) || literalType(a) == "real") {
        types[lhs] = "real";
        auto [ins, fr] = toFloat(a, "$t0", "$f1");
        std::vector<std::string> out = ins;
        out.push_back("neg.s $f0, " + fr);
        out.push_back("s.s $f0, " + lhs);
        return out;
    }
    if (!types.count(lhs)) types[lhs] = typeOf(a);
    auto r = load(a, "$t1");
    std::vector<std::string> out = r.instrs;
    out.push_back("sub $t0, $zero, " + r.reg);
    out.push_back("sw $t0, " + lhs);
    return out;
}

std::vector<std::string>
Translator::emitCall(const std::string& result, const std::string& func) {
    std::vector<std::string> out;
    auto params = funcParams.count(func) ? funcParams[func] : std::vector<std::string>{};
    auto queue  = paramQueue;
    paramQueue.clear();

    for (size_t i = 0; i < queue.size() && i < params.size(); ++i) {
        const auto& pname = params[i];
        const auto& arg   = queue[i];
        std::string ptype = types.count(pname) ? types[pname] : "int";
        if (ptype == "real") {
            auto [ins, fr] = toFloat(arg, "$t0", "$f1");
            out.insert(out.end(), ins.begin(), ins.end());
            out.push_back("s.s " + fr + ", " + pname);
        } else {
            auto r = load(arg, "$t0");
            out.insert(out.end(), r.instrs.begin(), r.instrs.end());
            out.push_back("sw " + r.reg + ", " + pname);
        }
    }

    out.push_back("jal FUNCTION_" + func);

    if (!result.empty() && result != "_") {
        std::string rtype = retTypes.count(func) ? retTypes[func] : "int";
        if (rtype == "real") {
            out.push_back("s.s $f0, " + result);
            types[result] = "real";
        } else {
            out.push_back("sw $v0, " + result);
            if (!types.count(result)) types[result] = rtype.empty() ? "int" : rtype;
        }
    }
    return out;
}

std::vector<std::string> Translator::emitPrint(const std::string& val) {
    std::string t = typeOf(val);

    // Cadena de concatenación
    if (t == "strchain") {
        std::vector<std::string> out;
        auto chain = strChains.count(val) ? strChains[val] : std::vector<std::string>{val};
        for (const auto& piece : chain) {
            auto v = emitPrint(piece);
            out.insert(out.end(), v.begin(), v.end());
        }
        return out;
    }
    // Literal de cadena
    if (t == "strlit") {
        std::string content = val.substr(1, val.size() - 2);
        std::string lbl = getStrLabel(content);
        return {"li $v0, 4", "la $a0, " + lbl, "syscall"};
    }
    // Real
    if (t == "real") {
        auto [ins, fr] = toFloat(val, "$t0", "$f12");
        std::vector<std::string> out = ins;
        if (fr != "$f12") out.push_back("mov.s $f12, " + fr);
        out.push_back("li $v0, 2");
        out.push_back("syscall");
        return out;
    }
    // Int / bool
    auto r = load(val, "$a0");
    std::vector<std::string> out = r.instrs;
    if (r.reg != "$a0") out.push_back("move $a0, " + r.reg);
    out.push_back("li $v0, 1");
    out.push_back("syscall");
    return out;
}

std::vector<std::string> Translator::emitScan(const std::string& var) {
    if (isReal(var))
        return {"li $v0, 6", "syscall", "s.s $f0, " + var};
    return {"li $v0, 5", "syscall", "sw $v0, " + var};
}

// ─── translate() ─────────────────────────────────────────────────────────

std::string Translator::translate() {
    // genText() debe correr primero: actualiza types[] durante la generación
    // (emitBinop/emitAssign corrigen tipos que propagateTypes infirió mal).
    // genData() luego lee los tipos ya corregidos para el .data.
    std::string text = genText();
    return genData() + "\n" + text;
}

// ─── main ─────────────────────────────────────────────────────────────────

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Uso: tac_to_mips <entrada.skptac> [salida.asm]\n";
        return 1;
    }
    std::string inPath  = argv[1];
    std::string outPath = (argc >= 3) ? argv[2]
                        : inPath.substr(0, inPath.rfind('.')) + ".asm";

    std::ifstream fin(inPath);
    if (!fin) { std::cerr << "No se puede abrir: " << inPath << "\n"; return 1; }
    std::string src((std::istreambuf_iterator<char>(fin)),
                     std::istreambuf_iterator<char>());

    Translator tr(src);
    std::string mips = tr.translate();

    std::ofstream fout(outPath);
    if (!fout) { std::cerr << "No se puede escribir: " << outPath << "\n"; return 1; }
    fout << mips;

    std::cout << "[tac_to_mips] Generado: " << outPath << "\n";
    return 0;
}
