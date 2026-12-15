/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 1 "originFiles/parser.y"

#include <stdlib.h>
#include <stdio.h>
#include <iostream>
#include <string>
#include "ast.h"

using namespace std;

int yylex();
void yyerror(const char *s);

ASTNode* rootNode = NULL;

int identacion = 0;
extern int line_number;
extern int column_number;

/* Declaraciones de funciones AST */
extern ASTNode* createNode(NodeType type);
extern ASTNode* createIntNode(int value);
extern ASTNode* createRealNode(double value);
extern ASTNode* createBoolNode(bool value);
extern ASTNode* createCharNode(char value);
extern ASTNode* createStringNode(char* value);
extern ASTNode* createIdNode(char* value);
extern ASTNode* createBinaryNode(int op, ASTNode* left, ASTNode* right);
extern ASTNode* createUnaryNode(int op, ASTNode* operand);
extern ASTNode* createAssignNode(char* name, ASTNode* expr);
extern ASTNode* createVarDeclNode(DataType type, char* name, ASTNode* init);
extern ASTNode* createReturnNode(ASTNode* expr);
extern ASTNode* createReadNode(char* varName);
extern ASTNode* createWriteNode(ASTNode* expr);
extern ASTNode* createPrintlnNode(ASTNode* expr);
extern ASTNode* createExitNode();
extern ASTNode* createMainNode(ASTNode* body);
extern ASTNode* createIfNode(ASTNode* cond, ASTNode* thenB, ASTNode* elseB);
extern ASTNode* createWhileNode(ASTNode* cond, ASTNode* body);
extern ASTNode* createDoWhileNode(ASTNode* cond, ASTNode* body);
extern ASTNode* createForNode(ASTNode* init, ASTNode* cond, ASTNode* step, ASTNode* body);
extern ASTNode* createSwitchNode(ASTNode* expr, ASTNode* cases);
extern ASTNode* createCaseNode(ASTNode* value, ASTNode* body);
extern ASTNode* createArrayDeclNode(DataType elemType, char* name, ASTNode* size, ASTNode* init);
extern ASTNode* createArrayAccessNode(char* name, ASTNode* index);
extern ASTNode* createArrayAssignNode(char* name, ASTNode* index, ASTNode* expr);
extern ASTNode* createFuncDeclNode(DataType returnType, char* name, ASTNode* params, ASTNode* body);
extern ASTNode* createFuncCallNode(char* name, ASTNode* args);
extern ASTNode* createStructNode(char* name, ASTNode* fields);
extern void addSibling(ASTNode* node, ASTNode* sibling);

#line 122 "src/parser.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "parser.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_TOKEN_IO_OUT = 3,               /* TOKEN_IO_OUT  */
  YYSYMBOL_TOKEN_IO_OUT_JMPLN = 4,         /* TOKEN_IO_OUT_JMPLN  */
  YYSYMBOL_TOKEN_IO_IN = 5,                /* TOKEN_IO_IN  */
  YYSYMBOL_TOKEN_EXIT = 6,                 /* TOKEN_EXIT  */
  YYSYMBOL_TOKEN_MAIN = 7,                 /* TOKEN_MAIN  */
  YYSYMBOL_TOKEN_BREAK = 8,                /* TOKEN_BREAK  */
  YYSYMBOL_TOKEN_END = 9,                  /* TOKEN_END  */
  YYSYMBOL_TOKEN_START = 10,               /* TOKEN_START  */
  YYSYMBOL_TOKEN_COMMA = 11,               /* TOKEN_COMMA  */
  YYSYMBOL_TOKEN_DOT = 12,                 /* TOKEN_DOT  */
  YYSYMBOL_TOKEN_VAR = 13,                 /* TOKEN_VAR  */
  YYSYMBOL_TOKEN_TYPE_BOOL = 14,           /* TOKEN_TYPE_BOOL  */
  YYSYMBOL_TOKEN_TYPE_INT = 15,            /* TOKEN_TYPE_INT  */
  YYSYMBOL_TOKEN_TYPE_REAL = 16,           /* TOKEN_TYPE_REAL  */
  YYSYMBOL_TOKEN_TYPE_CHAR = 17,           /* TOKEN_TYPE_CHAR  */
  YYSYMBOL_TOKEN_TYPE_STRING = 18,         /* TOKEN_TYPE_STRING  */
  YYSYMBOL_TOKEN_FUNC = 19,                /* TOKEN_FUNC  */
  YYSYMBOL_TOKEN_FUNC_VOID = 20,           /* TOKEN_FUNC_VOID  */
  YYSYMBOL_TOKEN_FUNC_RETURN = 21,         /* TOKEN_FUNC_RETURN  */
  YYSYMBOL_TOKEN_CMP_IF = 22,              /* TOKEN_CMP_IF  */
  YYSYMBOL_TOKEN_CMP_ELSE = 23,            /* TOKEN_CMP_ELSE  */
  YYSYMBOL_TOKEN_CMP_SWITCH = 24,          /* TOKEN_CMP_SWITCH  */
  YYSYMBOL_TOKEN_CMP_CASE = 25,            /* TOKEN_CMP_CASE  */
  YYSYMBOL_TOKEN_CMP_DEFAULT = 26,         /* TOKEN_CMP_DEFAULT  */
  YYSYMBOL_TOKEN_REC_WHILE = 27,           /* TOKEN_REC_WHILE  */
  YYSYMBOL_TOKEN_REC_FOR = 28,             /* TOKEN_REC_FOR  */
  YYSYMBOL_TOKEN_REC_DO = 29,              /* TOKEN_REC_DO  */
  YYSYMBOL_TOKEN_OP_TIMES = 30,            /* TOKEN_OP_TIMES  */
  YYSYMBOL_TOKEN_OP_DIVIDE = 31,           /* TOKEN_OP_DIVIDE  */
  YYSYMBOL_TOKEN_OP_RESIDUO = 32,          /* TOKEN_OP_RESIDUO  */
  YYSYMBOL_TOKEN_OP_PLUS = 33,             /* TOKEN_OP_PLUS  */
  YYSYMBOL_TOKEN_OP_MINUS = 34,            /* TOKEN_OP_MINUS  */
  YYSYMBOL_TOKEN_OP_INCREMENT = 35,        /* TOKEN_OP_INCREMENT  */
  YYSYMBOL_TOKEN_OP_DECREMENT = 36,        /* TOKEN_OP_DECREMENT  */
  YYSYMBOL_TOKEN_OP_AND = 37,              /* TOKEN_OP_AND  */
  YYSYMBOL_TOKEN_OP_OR = 38,               /* TOKEN_OP_OR  */
  YYSYMBOL_TOKEN_OP_NOT = 39,              /* TOKEN_OP_NOT  */
  YYSYMBOL_TOKEN_OP_NOT_EQUALS = 40,       /* TOKEN_OP_NOT_EQUALS  */
  YYSYMBOL_TOKEN_OP_EQUALS = 41,           /* TOKEN_OP_EQUALS  */
  YYSYMBOL_TOKEN_OP_GREATER_EQUALS = 42,   /* TOKEN_OP_GREATER_EQUALS  */
  YYSYMBOL_TOKEN_OP_LESS_EQUALS = 43,      /* TOKEN_OP_LESS_EQUALS  */
  YYSYMBOL_TOKEN_OP_LESS = 44,             /* TOKEN_OP_LESS  */
  YYSYMBOL_TOKEN_OP_GREATER = 45,          /* TOKEN_OP_GREATER  */
  YYSYMBOL_TOKEN_ID = 46,                  /* TOKEN_ID  */
  YYSYMBOL_TOKEN_OP_ASIGN = 47,            /* TOKEN_OP_ASIGN  */
  YYSYMBOL_TOKEN_TRUE = 48,                /* TOKEN_TRUE  */
  YYSYMBOL_TOKEN_FALSE = 49,               /* TOKEN_FALSE  */
  YYSYMBOL_TOKEN_REAL = 50,                /* TOKEN_REAL  */
  YYSYMBOL_TOKEN_INT = 51,                 /* TOKEN_INT  */
  YYSYMBOL_TOKEN_STRING = 52,              /* TOKEN_STRING  */
  YYSYMBOL_TOKEN_CHAR = 53,                /* TOKEN_CHAR  */
  YYSYMBOL_TOKEN_CORCH_OPEN = 54,          /* TOKEN_CORCH_OPEN  */
  YYSYMBOL_TOKEN_CORCH_CLOSE = 55,         /* TOKEN_CORCH_CLOSE  */
  YYSYMBOL_TOKEN_PAREN_OPEN = 56,          /* TOKEN_PAREN_OPEN  */
  YYSYMBOL_TOKEN_PAREN_CLOSE = 57,         /* TOKEN_PAREN_CLOSE  */
  YYSYMBOL_TOKEN_LLAVE_OPEN = 58,          /* TOKEN_LLAVE_OPEN  */
  YYSYMBOL_TOKEN_LLAVE_CLOSE = 59,         /* TOKEN_LLAVE_CLOSE  */
  YYSYMBOL_UMINUS = 60,                    /* UMINUS  */
  YYSYMBOL_YYACCEPT = 61,                  /* $accept  */
  YYSYMBOL_programa = 62,                  /* programa  */
  YYSYMBOL_lista_estructuras = 63,         /* lista_estructuras  */
  YYSYMBOL_estructura = 64,                /* estructura  */
  YYSYMBOL_main_block = 65,                /* main_block  */
  YYSYMBOL_lista_instrucciones = 66,       /* lista_instrucciones  */
  YYSYMBOL_declaration_function = 67,      /* declaration_function  */
  YYSYMBOL_metodo = 68,                    /* metodo  */
  YYSYMBOL_funcion = 69,                   /* funcion  */
  YYSYMBOL_instruccion = 70,               /* instruccion  */
  YYSYMBOL_estructurasControl = 71,        /* estructurasControl  */
  YYSYMBOL_repetitiveStruc = 72,           /* repetitiveStruc  */
  YYSYMBOL_whileStruct = 73,               /* whileStruct  */
  YYSYMBOL_forStruct = 74,                 /* forStruct  */
  YYSYMBOL_doWhileStruct = 75,             /* doWhileStruct  */
  YYSYMBOL_compareStruct = 76,             /* compareStruct  */
  YYSYMBOL_switchStruct = 77,              /* switchStruct  */
  YYSYMBOL_trueSwitch = 78,                /* trueSwitch  */
  YYSYMBOL_protoSwitch = 79,               /* protoSwitch  */
  YYSYMBOL_cases = 80,                     /* cases  */
  YYSYMBOL_switchCase = 81,                /* switchCase  */
  YYSYMBOL_switchCaseB = 82,               /* switchCaseB  */
  YYSYMBOL_switchCaseA = 83,               /* switchCaseA  */
  YYSYMBOL_switchDefault = 84,             /* switchDefault  */
  YYSYMBOL_protoDefault = 85,              /* protoDefault  */
  YYSYMBOL_trueDefault = 86,               /* trueDefault  */
  YYSYMBOL_ifStruct = 87,                  /* ifStruct  */
  YYSYMBOL_elseStructs = 88,               /* elseStructs  */
  YYSYMBOL_retorno = 89,                   /* retorno  */
  YYSYMBOL_systemInOut = 90,               /* systemInOut  */
  YYSYMBOL_systemIn = 91,                  /* systemIn  */
  YYSYMBOL_systemOut = 92,                 /* systemOut  */
  YYSYMBOL_declaration_variable = 93,      /* declaration_variable  */
  YYSYMBOL_array_init = 94,                /* array_init  */
  YYSYMBOL_array_init_list = 95,           /* array_init_list  */
  YYSYMBOL_semiInstruction = 96,           /* semiInstruction  */
  YYSYMBOL_complex_var_group = 97,         /* complex_var_group  */
  YYSYMBOL_complex_var_list = 98,          /* complex_var_list  */
  YYSYMBOL_variable_simple = 99,           /* variable_simple  */
  YYSYMBOL_tipo = 100,                     /* tipo  */
  YYSYMBOL_parentesis_simple = 101,        /* parentesis_simple  */
  YYSYMBOL_bloque = 102,                   /* bloque  */
  YYSYMBOL_simple_key = 103,               /* simple_key  */
  YYSYMBOL_asignacion = 104,               /* asignacion  */
  YYSYMBOL_expresion = 105,                /* expresion  */
  YYSYMBOL_incremento = 106,               /* incremento  */
  YYSYMBOL_booleano = 107,                 /* booleano  */
  YYSYMBOL_logico = 108,                   /* logico  */
  YYSYMBOL_comparacion = 109,              /* comparacion  */
  YYSYMBOL_relacional = 110,               /* relacional  */
  YYSYMBOL_caracteres = 111,               /* caracteres  */
  YYSYMBOL_concatenacion = 112,            /* concatenacion  */
  YYSYMBOL_character = 113,                /* character  */
  YYSYMBOL_string = 114,                   /* string  */
  YYSYMBOL_number = 115,                   /* number  */
  YYSYMBOL_integer = 116,                  /* integer  */
  YYSYMBOL_real = 117,                     /* real  */
  YYSYMBOL_idCallVarFun = 118,             /* idCallVarFun  */
  YYSYMBOL_func_call = 119,                /* func_call  */
  YYSYMBOL_parentesis_group = 120,         /* parentesis_group  */
  YYSYMBOL_parentesis_list = 121,          /* parentesis_list  */
  YYSYMBOL_parSimple = 122                 /* parSimple  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_int16 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if 1

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* 1 */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  112
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   1076

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  61
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  62
/* YYNRULES -- Number of rules.  */
#define YYNRULES  205
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  372

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   315


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   140,   140,   148,   153,   160,   164,   168,   175,   178,
     184,   189,   196,   200,   207,   211,   218,   222,   229,   233,
     237,   241,   245,   249,   252,   260,   264,   271,   274,   277,
     283,   286,   292,   295,   298,   301,   307,   310,   316,   320,
     326,   329,   335,   341,   347,   350,   353,   359,   362,   365,
     368,   374,   380,   386,   389,   395,   401,   407,   411,   418,
     422,   426,   430,   434,   441,   445,   452,   456,   463,   469,
     472,   478,   482,   486,   489,   495,   501,   505,   511,   515,
     522,   526,   533,   538,   545,   552,   556,   560,   564,   568,
     575,   582,   589,   596,   600,   606,   610,   614,   618,   622,
     626,   633,   637,   641,   645,   652,   656,   660,   664,   668,
     672,   679,   683,   687,   691,   695,   699,   703,   707,   711,
     715,   722,   726,   730,   734,   738,   742,   746,   750,   754,
     758,   762,   766,   770,   774,   781,   785,   789,   793,   797,
     801,   805,   809,   813,   817,   821,   825,   829,   833,   837,
     841,   848,   852,   859,   863,   867,   871,   875,   879,   883,
     887,   891,   895,   899,   903,   907,   911,   915,   922,   929,
     936,   940,   944,   948,   952,   956,   960,   964,   968,   972,
     976,   980,   984,   988,   992,   996,  1000,  1004,  1008,  1012,
    1016,  1020,  1024,  1028,  1032,  1039,  1046,  1053,  1057,  1061,
    1067,  1071,  1078,  1085,  1090,  1097
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if 1
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "TOKEN_IO_OUT",
  "TOKEN_IO_OUT_JMPLN", "TOKEN_IO_IN", "TOKEN_EXIT", "TOKEN_MAIN",
  "TOKEN_BREAK", "TOKEN_END", "TOKEN_START", "TOKEN_COMMA", "TOKEN_DOT",
  "TOKEN_VAR", "TOKEN_TYPE_BOOL", "TOKEN_TYPE_INT", "TOKEN_TYPE_REAL",
  "TOKEN_TYPE_CHAR", "TOKEN_TYPE_STRING", "TOKEN_FUNC", "TOKEN_FUNC_VOID",
  "TOKEN_FUNC_RETURN", "TOKEN_CMP_IF", "TOKEN_CMP_ELSE",
  "TOKEN_CMP_SWITCH", "TOKEN_CMP_CASE", "TOKEN_CMP_DEFAULT",
  "TOKEN_REC_WHILE", "TOKEN_REC_FOR", "TOKEN_REC_DO", "TOKEN_OP_TIMES",
  "TOKEN_OP_DIVIDE", "TOKEN_OP_RESIDUO", "TOKEN_OP_PLUS", "TOKEN_OP_MINUS",
  "TOKEN_OP_INCREMENT", "TOKEN_OP_DECREMENT", "TOKEN_OP_AND",
  "TOKEN_OP_OR", "TOKEN_OP_NOT", "TOKEN_OP_NOT_EQUALS", "TOKEN_OP_EQUALS",
  "TOKEN_OP_GREATER_EQUALS", "TOKEN_OP_LESS_EQUALS", "TOKEN_OP_LESS",
  "TOKEN_OP_GREATER", "TOKEN_ID", "TOKEN_OP_ASIGN", "TOKEN_TRUE",
  "TOKEN_FALSE", "TOKEN_REAL", "TOKEN_INT", "TOKEN_STRING", "TOKEN_CHAR",
  "TOKEN_CORCH_OPEN", "TOKEN_CORCH_CLOSE", "TOKEN_PAREN_OPEN",
  "TOKEN_PAREN_CLOSE", "TOKEN_LLAVE_OPEN", "TOKEN_LLAVE_CLOSE", "UMINUS",
  "$accept", "programa", "lista_estructuras", "estructura", "main_block",
  "lista_instrucciones", "declaration_function", "metodo", "funcion",
  "instruccion", "estructurasControl", "repetitiveStruc", "whileStruct",
  "forStruct", "doWhileStruct", "compareStruct", "switchStruct",
  "trueSwitch", "protoSwitch", "cases", "switchCase", "switchCaseB",
  "switchCaseA", "switchDefault", "protoDefault", "trueDefault",
  "ifStruct", "elseStructs", "retorno", "systemInOut", "systemIn",
  "systemOut", "declaration_variable", "array_init", "array_init_list",
  "semiInstruction", "complex_var_group", "complex_var_list",
  "variable_simple", "tipo", "parentesis_simple", "bloque", "simple_key",
  "asignacion", "expresion", "incremento", "booleano", "logico",
  "comparacion", "relacional", "caracteres", "concatenacion", "character",
  "string", "number", "integer", "real", "idCallVarFun", "func_call",
  "parentesis_group", "parentesis_list", "parSimple", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-292)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-52)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     707,     5,   -20,   -17,   -11,    41,    -6,   354,     3,   908,
       7,    38,    56,    58,    40,   151,    76,   148,    81,   157,
    -292,  -292,  -292,  -292,  -292,  -292,    81,   144,   599,  -292,
    -292,   653,  -292,  -292,  -292,  -292,  -292,  -292,  -292,  -292,
    -292,  -292,  -292,  -292,  -292,  -292,   191,   194,  -292,  -292,
     199,  -292,   207,   243,  -292,   110,  -292,  -292,  -292,    29,
     223,  -292,  -292,   983,  -292,  -292,   935,  -292,  -292,   908,
     908,   212,  -292,   470,  -292,  -292,  -292,  -292,  -292,  -292,
    -292,   214,   209,   226,    82,  -292,    81,   228,    81,    -3,
     869,   242,    11,   151,  -292,  -292,  -292,  -292,   150,    51,
     999,   951,  -292,  -292,   908,   908,    54,  -292,  -292,    71,
     273,   951,  -292,  -292,  -292,  -292,  -292,  -292,  -292,  -292,
      81,    81,    81,    81,   -18,   -18,    81,   151,   151,   151,
      81,   151,   151,   151,   151,   151,   151,   151,   151,   151,
     151,    81,   151,    81,    81,    89,    89,   151,   151,   151,
     151,   234,   235,   236,  -292,   542,    -7,     9,    -6,  -292,
     209,   908,   152,   241,   158,    42,    17,   288,   289,   245,
      -1,   365,   151,   151,  -292,   257,  -292,  -292,    -4,  -292,
    -292,  -292,   110,    51,  -292,   983,   935,   150,   951,   150,
     951,   150,    51,  -292,   302,   967,  -292,  -292,  -292,  -292,
     150,    51,   302,   967,  -292,  -292,  -292,  -292,  -292,  -292,
      51,  -292,  1031,  1015,   119,   254,   370,   365,   370,   365,
     370,   365,   370,   365,   370,   365,   370,   365,  -292,  -292,
    -292,  -292,  -292,  -292,    51,  -292,  1031,  1015,   119,   254,
     150,   951,   150,   951,  -292,   370,   365,  -292,   370,   365,
     370,   365,   370,   365,   370,   365,   370,   365,  -292,  -292,
    -292,  -292,   908,   908,    -2,  -292,   274,  -292,  -292,    -6,
     266,    -6,   268,    40,    40,   908,    81,    81,    81,   119,
     254,   119,   254,   275,   908,  -292,  -292,   269,   354,  -292,
    -292,  -292,  -292,  -292,   305,   305,   -13,  -292,  -292,   276,
       0,     4,   230,   896,   908,  -292,   282,  -292,   -14,  -292,
    -292,   908,   327,  -292,   290,   197,  -292,  -292,  -292,  -292,
    -292,   275,    22,    22,   339,   342,  -292,   297,   300,  -292,
    -292,   355,   761,  -292,  -292,  -292,  -292,   163,   307,   309,
     316,   320,  -292,  -292,   908,  -292,    81,   869,  -292,   815,
      40,    40,    40,    40,    -5,  -292,   240,   411,  -292,  -292,
    -292,  -292,  -292,   908,  -292,    -6,  -292,  -292,   305,   305,
    -292,  -292
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       0,     0,     0,     0,     0,     0,     0,     0,     0,    65,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   197,
     106,   105,   196,   195,   169,   168,     0,     0,     0,     4,
       7,     0,     5,    12,    13,    11,    22,    26,    27,    28,
      29,    25,    39,    40,    41,    38,     0,     0,    66,    67,
       0,    18,     0,     0,    96,    97,   110,   109,   108,    98,
      99,   152,   151,    95,   171,   170,   100,   198,    24,     0,
       0,     0,    23,     0,     8,     9,    87,    85,    86,    89,
      88,     0,     0,     0,   197,    64,     0,     0,     0,     0,
       0,     0,   197,     0,   172,   173,   101,   102,   111,     0,
       0,   112,   103,   104,     0,     0,     0,   200,   201,     0,
       0,     0,     1,     3,    10,    21,    20,    19,    78,    79,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    92,     0,    72,     0,     0,    81,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    93,     0,    90,   205,     0,   204,
     107,   174,     0,   166,   162,     0,     0,   114,   118,   113,
     117,   158,   160,   164,   157,   159,   122,   124,   121,   123,
     154,   155,   153,   156,   177,   182,   178,   183,   179,   184,
     165,   161,   175,   180,   176,   181,   128,   132,   127,   131,
     138,   142,   137,   141,   136,   140,   135,   139,   187,   192,
     188,   193,   189,   194,   167,   163,   185,   190,   186,   191,
     116,   120,   115,   119,   126,   130,   134,   125,   129,   133,
     146,   150,   145,   149,   144,   148,   143,   147,    69,    70,
      68,    91,     0,     0,     0,    83,     0,    15,    14,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   175,
     180,   185,   190,   199,     0,   202,    71,     0,     0,    80,
      84,    17,    16,   199,    59,    59,     0,    30,    31,     0,
       0,     0,     0,     0,     0,   203,    73,    82,     0,    57,
      58,     0,     0,    43,     0,    45,    47,    49,    46,    53,
      54,     0,     0,     0,     0,     0,    94,     0,     0,    62,
      63,     0,     0,    42,    48,    50,    44,     0,     0,     0,
       0,     0,    36,    37,     0,    74,     0,     0,    55,     0,
       0,     0,     0,     0,     0,    77,     0,     0,    56,    33,
      32,    35,    34,     0,    75,     0,    52,    76,    59,    59,
      60,    61
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -292,  -292,  -292,   360,  -292,   -68,  -292,  -292,  -292,   -30,
    -292,  -292,  -292,  -292,  -292,  -292,  -292,  -292,  -292,  -292,
    -292,    74,    77,    78,  -292,  -292,  -292,  -291,  -292,  -292,
    -292,  -292,   317,  -292,  -292,  -292,   231,  -292,   121,   281,
     -79,   -12,   -57,   -73,    -9,   -42,   264,  -292,  -292,  -292,
     237,   153,  -292,  -292,    98,  -292,  -292,    33,  -292,  -292,
    -292,   126
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,   314,
     315,   316,   317,   318,   319,   320,    45,   309,    46,    47,
      48,    49,    50,   345,   354,    51,   158,   264,   265,   266,
     107,    74,    75,    52,    53,    54,    55,    56,    57,    58,
      59,    60,    61,    62,    63,    64,    65,    66,    67,   108,
     178,   179
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      85,   114,    91,   159,   310,   155,   363,   284,   328,   288,
       7,   322,   311,   312,    68,   323,   168,    76,    77,    78,
      79,    80,   155,    76,    77,    78,    79,    80,    92,   127,
     128,   129,   172,   131,    24,    25,    69,   121,   122,    70,
     262,   121,   122,   166,    73,    71,   313,   263,    95,    82,
      72,   101,    73,   285,   364,   289,   181,    16,    17,   111,
     151,   152,   123,    86,   104,   161,   176,   106,   337,   124,
     125,   275,   138,   139,   140,   173,   142,   370,   371,   143,
     144,   159,   145,   146,   147,   148,   149,   150,    15,    16,
      17,   124,   125,    18,    87,   174,   175,   177,    90,   274,
      84,   268,    20,    21,    22,    23,    24,    25,   121,   122,
      26,   176,    88,    94,    89,    15,   100,   102,   103,   111,
      18,   165,    96,    15,   110,   114,   171,    92,   180,    20,
      21,    22,    23,    24,    25,    92,   161,    26,   106,    22,
      23,    24,    25,   120,   112,    93,   267,   121,   122,   127,
     128,   129,   270,   186,   188,   190,   195,   197,   199,   203,
     205,   207,   209,   213,   215,   217,   219,   221,   223,   225,
     227,   229,   231,   233,   237,   239,   241,   243,   246,   249,
     251,   253,   255,   257,   100,    15,   100,   121,   122,   121,
     122,   170,   102,   103,    97,   121,   122,    92,   102,   103,
     115,    22,    23,   116,   104,   280,   282,    93,   117,   271,
     104,   105,   292,   106,   295,   273,   118,   275,   185,   100,
     100,   194,   311,   312,   202,   204,   206,   208,   212,   214,
     216,   218,   220,   222,   224,   226,   228,   230,   232,   236,
     238,   100,   100,   245,   248,   250,   252,   254,   256,   338,
     340,   330,   119,   286,   287,    99,   126,   291,   153,   294,
     156,   297,   298,    99,   349,   157,   299,   121,   122,   169,
     279,   281,   160,   184,   163,   177,   193,   121,   122,   357,
     339,   341,    98,   211,   138,   139,   140,   324,    81,    83,
     109,   258,   259,   260,   235,   326,   329,   365,   272,   276,
     277,   278,   331,   127,   128,   129,   172,   131,   369,   111,
     111,   303,   283,   132,   133,   134,   135,   136,   137,   114,
     290,   293,   304,    99,   306,    99,   296,   114,   308,   327,
     181,   321,   127,   128,   129,   355,   131,   332,   359,   360,
     361,   362,   132,   133,   134,   135,   136,   137,   342,   333,
     162,   343,   164,   368,   367,   344,   346,   183,    99,    99,
     192,   196,   198,   201,   350,   347,   351,   210,    76,    77,
      78,    79,    80,   352,   100,   100,   100,   353,   234,   111,
      99,    99,   244,   247,   182,   187,   189,   191,   113,   334,
     200,   269,   335,   336,   182,   138,   139,   140,   173,   142,
     127,   128,   129,   172,   131,   182,   167,   240,   242,   307,
     305,     0,     1,     0,     2,     3,     4,     5,     0,   366,
       0,     0,     0,     0,     7,     0,     0,     0,     0,     0,
       0,     0,     9,    10,     0,    11,   -51,   -51,    12,    13,
      14,     0,     0,     0,   100,    15,    16,    17,     0,     0,
      18,     0,     0,     0,     0,     0,     0,    19,     0,    20,
      21,    22,    23,    24,    25,     0,     0,    26,     0,     0,
     -51,     1,     0,     2,     3,     4,     5,     0,     0,     0,
       0,     0,     0,     7,     0,     0,     0,     0,     0,     0,
       0,     9,    10,     0,    11,     0,     0,    12,    13,    14,
       0,     0,     0,     0,    15,    16,    17,     0,     0,    18,
       0,     0,     0,    99,    99,    99,    19,     0,    20,    21,
      22,    23,    24,    25,     0,     0,    26,     0,     0,   154,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     300,   301,   302,     1,     0,     2,     3,     4,     5,     0,
       0,     0,     0,     0,     0,     7,     0,     0,     0,     0,
       0,     0,     0,     9,    10,     0,    11,     0,     0,    12,
      13,    14,     0,     0,     0,     0,    15,    16,    17,     0,
       0,    18,     0,    99,     0,     0,     0,     0,    19,     0,
      20,    21,    22,    23,    24,    25,     0,     0,    26,    -2,
       1,   261,     2,     3,     4,     5,     6,     0,     0,     0,
     356,     0,     7,     0,     0,     0,     0,     0,     8,     0,
       9,    10,     0,    11,     0,     0,    12,    13,    14,     0,
       0,     0,     0,    15,    16,    17,     0,     0,    18,     0,
       0,     0,     0,     0,     0,    19,     0,    20,    21,    22,
      23,    24,    25,    -6,     1,    26,     2,     3,     4,     5,
      -6,     0,     0,     0,     0,     0,     7,     0,     0,     0,
       0,     0,    -6,     0,     9,    10,     0,    11,     0,     0,
      12,    13,    14,     0,     0,     0,     0,    15,    16,    17,
       0,     0,    18,     0,     0,     0,     0,     0,     0,    19,
       0,    20,    21,    22,    23,    24,    25,     0,     1,    26,
       2,     3,     4,     5,     6,     0,     0,     0,     0,     0,
       7,     0,     0,     0,     0,     0,     8,     0,     9,    10,
       0,    11,     0,     0,    12,    13,    14,     0,     0,     0,
       0,    15,    16,    17,     0,     0,    18,     0,     0,     0,
       0,     0,     0,    19,     0,    20,    21,    22,    23,    24,
      25,     0,     1,    26,     2,     3,     4,     5,     0,   348,
       0,     0,     0,     0,     7,     0,     0,     0,     0,     0,
       0,     0,     9,    10,     0,    11,     0,     0,    12,    13,
      14,     0,     0,     0,     0,    15,    16,    17,     0,     0,
      18,     0,     0,     0,     0,     0,     0,    19,     0,    20,
      21,    22,    23,    24,    25,     0,     1,    26,     2,     3,
       4,     5,     0,   358,     0,     0,     0,     0,     7,     0,
       0,     0,     0,     0,     0,     0,     9,    10,     0,    11,
       0,     0,    12,    13,    14,     0,     0,     0,     0,    15,
      16,    17,     0,     0,    18,     0,     0,     0,     0,     0,
       0,    19,     0,    20,    21,    22,    23,    24,    25,     0,
       1,    26,     2,     3,     4,     5,     0,     0,     0,     0,
       0,     0,     7,     0,     0,     0,     0,     0,     0,     0,
       9,    10,     0,    11,     0,     0,    12,    13,    14,     0,
       0,     0,     0,    15,    16,    17,     0,     0,    18,     0,
       0,     0,     0,     0,     0,    19,     0,    20,    21,    22,
      23,    24,    25,     0,     0,    26,   138,   139,   140,   173,
     142,     0,     0,   143,   144,     0,   145,   146,   147,   148,
     149,   150,    15,    16,    17,     0,     0,    18,     0,     0,
       0,     0,     0,   325,    84,     0,    20,    21,    22,    23,
      24,    25,     0,     0,    26,   138,   139,   140,   141,   142,
       0,     0,   143,   144,     0,   145,   146,   147,   148,   149,
     150,   138,   139,   140,   173,   142,     0,     0,   143,   144,
       0,   145,   146,   147,   148,   149,   150,   138,   139,   140,
       0,   142,     0,     0,   143,   144,     0,   145,   146,   147,
     148,   149,   150,   127,   128,   129,   130,   131,     0,     0,
       0,     0,     0,   132,   133,   134,   135,   136,   137,   127,
     128,   129,   172,   131,     0,     0,     0,     0,     0,   132,
     133,   134,   135,   136,   137,   138,   139,   140,     0,     0,
       0,     0,   143,   144,     0,   145,   146,   147,   148,   149,
     150,   127,   128,   129,     0,     0,     0,     0,     0,     0,
       0,   132,   133,   134,   135,   136,   137
};

static const yytype_int16 yycheck[] =
{
       9,    31,    14,    82,   295,    73,    11,    11,    22,    11,
      13,    11,    25,    26,     9,    11,    89,    14,    15,    16,
      17,    18,    90,    14,    15,    16,    17,    18,    46,    30,
      31,    32,    33,    34,    52,    53,    56,    37,    38,    56,
      47,    37,    38,    46,    58,    56,    59,    54,    15,    46,
       9,    18,    58,    57,    59,    57,    57,    35,    36,    26,
      69,    70,    33,    56,    47,    54,    57,    56,    46,    40,
      41,    54,    30,    31,    32,    33,    34,   368,   369,    37,
      38,   160,    40,    41,    42,    43,    44,    45,    34,    35,
      36,    40,    41,    39,    56,   104,   105,   106,    58,    57,
      46,   158,    48,    49,    50,    51,    52,    53,    37,    38,
      56,    57,    56,    15,    56,    34,    18,    35,    36,    86,
      39,    88,    46,    34,    26,   155,    93,    46,    57,    48,
      49,    50,    51,    52,    53,    46,    54,    56,    56,    50,
      51,    52,    53,    33,     0,    56,   158,    37,    38,    30,
      31,    32,   161,   120,   121,   122,   123,   124,   125,   126,
     127,   128,   129,   130,   131,   132,   133,   134,   135,   136,
     137,   138,   139,   140,   141,   142,   143,   144,   145,   146,
     147,   148,   149,   150,    86,    34,    88,    37,    38,    37,
      38,    93,    35,    36,    46,    37,    38,    46,    35,    36,
       9,    50,    51,     9,    47,   172,   173,    56,     9,    57,
      47,    54,   269,    56,   271,    57,     9,    54,   120,   121,
     122,   123,    25,    26,   126,   127,   128,   129,   130,   131,
     132,   133,   134,   135,   136,   137,   138,   139,   140,   141,
     142,   143,   144,   145,   146,   147,   148,   149,   150,   322,
     323,   308,     9,   262,   263,    18,    33,   269,    46,   271,
      46,   273,   274,    26,   332,    56,   275,    37,    38,    27,
     172,   173,    46,   120,    46,   284,   123,    37,    38,   347,
     322,   323,    18,   130,    30,    31,    32,    57,     7,     8,
      26,    57,    57,    57,   141,   304,   308,    57,    57,    11,
      11,    56,   311,    30,    31,    32,    33,    34,   365,   276,
     277,   278,    55,    40,    41,    42,    43,    44,    45,   349,
      46,    55,    47,    86,    55,    88,    58,   357,    23,    47,
      57,    55,    30,    31,    32,   344,    34,    10,   350,   351,
     352,   353,    40,    41,    42,    43,    44,    45,     9,    59,
      86,     9,    88,   365,   363,    58,    56,   120,   121,   122,
     123,   124,   125,   126,    57,    10,    57,   130,    14,    15,
      16,    17,    18,    57,   276,   277,   278,    57,   141,   346,
     143,   144,   145,   146,   120,   121,   122,   123,    28,   315,
     126,   160,   315,   315,   130,    30,    31,    32,    33,    34,
      30,    31,    32,    33,    34,   141,    89,   143,   144,   288,
     284,    -1,     1,    -1,     3,     4,     5,     6,    -1,     8,
      -1,    -1,    -1,    -1,    13,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    21,    22,    -1,    24,    25,    26,    27,    28,
      29,    -1,    -1,    -1,   346,    34,    35,    36,    -1,    -1,
      39,    -1,    -1,    -1,    -1,    -1,    -1,    46,    -1,    48,
      49,    50,    51,    52,    53,    -1,    -1,    56,    -1,    -1,
      59,     1,    -1,     3,     4,     5,     6,    -1,    -1,    -1,
      -1,    -1,    -1,    13,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    21,    22,    -1,    24,    -1,    -1,    27,    28,    29,
      -1,    -1,    -1,    -1,    34,    35,    36,    -1,    -1,    39,
      -1,    -1,    -1,   276,   277,   278,    46,    -1,    48,    49,
      50,    51,    52,    53,    -1,    -1,    56,    -1,    -1,    59,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     276,   277,   278,     1,    -1,     3,     4,     5,     6,    -1,
      -1,    -1,    -1,    -1,    -1,    13,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    21,    22,    -1,    24,    -1,    -1,    27,
      28,    29,    -1,    -1,    -1,    -1,    34,    35,    36,    -1,
      -1,    39,    -1,   346,    -1,    -1,    -1,    -1,    46,    -1,
      48,    49,    50,    51,    52,    53,    -1,    -1,    56,     0,
       1,    59,     3,     4,     5,     6,     7,    -1,    -1,    -1,
     346,    -1,    13,    -1,    -1,    -1,    -1,    -1,    19,    -1,
      21,    22,    -1,    24,    -1,    -1,    27,    28,    29,    -1,
      -1,    -1,    -1,    34,    35,    36,    -1,    -1,    39,    -1,
      -1,    -1,    -1,    -1,    -1,    46,    -1,    48,    49,    50,
      51,    52,    53,     0,     1,    56,     3,     4,     5,     6,
       7,    -1,    -1,    -1,    -1,    -1,    13,    -1,    -1,    -1,
      -1,    -1,    19,    -1,    21,    22,    -1,    24,    -1,    -1,
      27,    28,    29,    -1,    -1,    -1,    -1,    34,    35,    36,
      -1,    -1,    39,    -1,    -1,    -1,    -1,    -1,    -1,    46,
      -1,    48,    49,    50,    51,    52,    53,    -1,     1,    56,
       3,     4,     5,     6,     7,    -1,    -1,    -1,    -1,    -1,
      13,    -1,    -1,    -1,    -1,    -1,    19,    -1,    21,    22,
      -1,    24,    -1,    -1,    27,    28,    29,    -1,    -1,    -1,
      -1,    34,    35,    36,    -1,    -1,    39,    -1,    -1,    -1,
      -1,    -1,    -1,    46,    -1,    48,    49,    50,    51,    52,
      53,    -1,     1,    56,     3,     4,     5,     6,    -1,     8,
      -1,    -1,    -1,    -1,    13,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    21,    22,    -1,    24,    -1,    -1,    27,    28,
      29,    -1,    -1,    -1,    -1,    34,    35,    36,    -1,    -1,
      39,    -1,    -1,    -1,    -1,    -1,    -1,    46,    -1,    48,
      49,    50,    51,    52,    53,    -1,     1,    56,     3,     4,
       5,     6,    -1,     8,    -1,    -1,    -1,    -1,    13,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    21,    22,    -1,    24,
      -1,    -1,    27,    28,    29,    -1,    -1,    -1,    -1,    34,
      35,    36,    -1,    -1,    39,    -1,    -1,    -1,    -1,    -1,
      -1,    46,    -1,    48,    49,    50,    51,    52,    53,    -1,
       1,    56,     3,     4,     5,     6,    -1,    -1,    -1,    -1,
      -1,    -1,    13,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      21,    22,    -1,    24,    -1,    -1,    27,    28,    29,    -1,
      -1,    -1,    -1,    34,    35,    36,    -1,    -1,    39,    -1,
      -1,    -1,    -1,    -1,    -1,    46,    -1,    48,    49,    50,
      51,    52,    53,    -1,    -1,    56,    30,    31,    32,    33,
      34,    -1,    -1,    37,    38,    -1,    40,    41,    42,    43,
      44,    45,    34,    35,    36,    -1,    -1,    39,    -1,    -1,
      -1,    -1,    -1,    57,    46,    -1,    48,    49,    50,    51,
      52,    53,    -1,    -1,    56,    30,    31,    32,    33,    34,
      -1,    -1,    37,    38,    -1,    40,    41,    42,    43,    44,
      45,    30,    31,    32,    33,    34,    -1,    -1,    37,    38,
      -1,    40,    41,    42,    43,    44,    45,    30,    31,    32,
      -1,    34,    -1,    -1,    37,    38,    -1,    40,    41,    42,
      43,    44,    45,    30,    31,    32,    33,    34,    -1,    -1,
      -1,    -1,    -1,    40,    41,    42,    43,    44,    45,    30,
      31,    32,    33,    34,    -1,    -1,    -1,    -1,    -1,    40,
      41,    42,    43,    44,    45,    30,    31,    32,    -1,    -1,
      -1,    -1,    37,    38,    -1,    40,    41,    42,    43,    44,
      45,    30,    31,    32,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    40,    41,    42,    43,    44,    45
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     1,     3,     4,     5,     6,     7,    13,    19,    21,
      22,    24,    27,    28,    29,    34,    35,    36,    39,    46,
      48,    49,    50,    51,    52,    53,    56,    62,    63,    64,
      65,    66,    67,    68,    69,    70,    71,    72,    73,    74,
      75,    76,    77,    78,    79,    87,    89,    90,    91,    92,
      93,    96,   104,   105,   106,   107,   108,   109,   110,   111,
     112,   113,   114,   115,   116,   117,   118,   119,     9,    56,
      56,    56,     9,    58,   102,   103,    14,    15,    16,    17,
      18,   100,    46,   100,    46,   105,    56,    56,    56,    56,
      58,   102,    46,    56,   115,   118,    46,    46,   107,   111,
     115,   118,    35,    36,    47,    54,    56,   101,   120,   107,
     115,   118,     0,    64,    70,     9,     9,     9,     9,     9,
      33,    37,    38,    33,    40,    41,    33,    30,    31,    32,
      33,    34,    40,    41,    42,    43,    44,    45,    30,    31,
      32,    33,    34,    37,    38,    40,    41,    42,    43,    44,
      45,   105,   105,    46,    59,    66,    46,    56,    97,   101,
      46,    54,   107,    46,   107,   118,    46,    93,   104,    27,
     115,   118,    33,    33,   105,   105,    57,   105,   121,   122,
      57,    57,   107,   111,   112,   115,   118,   107,   118,   107,
     118,   107,   111,   112,   115,   118,   111,   118,   111,   118,
     107,   111,   115,   118,   115,   118,   115,   118,   115,   118,
     111,   112,   115,   118,   115,   118,   115,   118,   115,   118,
     115,   118,   115,   118,   115,   118,   115,   118,   115,   118,
     115,   118,   115,   118,   111,   112,   115,   118,   115,   118,
     107,   118,   107,   118,   111,   115,   118,   111,   115,   118,
     115,   118,   115,   118,   115,   118,   115,   118,    57,    57,
      57,    59,    47,    54,    98,    99,   100,   102,   103,    97,
     105,    57,    57,    57,    57,    54,    11,    11,    56,   115,
     118,   115,   118,    55,    11,    57,   105,   105,    11,    57,
      46,   102,   103,    55,   102,   103,    58,   102,   102,   105,
     107,   107,   107,   118,    47,   122,    55,    99,    23,    88,
      88,    25,    26,    59,    80,    81,    82,    83,    84,    85,
      86,    55,    11,    11,    57,    57,   105,    47,    22,   102,
     103,   105,    10,    59,    82,    83,    84,    46,   104,   106,
     104,   106,     9,     9,    58,    94,    56,    10,     8,    66,
      57,    57,    57,    57,    95,   105,   107,    66,     8,   102,
     102,   102,   102,    11,    59,    57,     8,   105,   102,   103,
      88,    88
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    61,    62,    63,    63,    64,    64,    64,    65,    65,
      66,    66,    67,    67,    68,    68,    69,    69,    70,    70,
      70,    70,    70,    70,    70,    71,    71,    72,    72,    72,
      73,    73,    74,    74,    74,    74,    75,    75,    76,    76,
      77,    77,    78,    79,    80,    80,    80,    81,    81,    81,
      81,    82,    83,    84,    84,    85,    86,    87,    87,    88,
      88,    88,    88,    88,    89,    89,    90,    90,    91,    92,
      92,    93,    93,    93,    93,    94,    95,    95,    96,    96,
      97,    97,    98,    98,    99,   100,   100,   100,   100,   100,
     101,   102,   103,   104,   104,   105,   105,   105,   105,   105,
     105,   106,   106,   106,   106,   107,   107,   107,   107,   107,
     107,   108,   108,   108,   108,   108,   108,   108,   108,   108,
     108,   109,   109,   109,   109,   109,   109,   109,   109,   109,
     109,   109,   109,   109,   109,   110,   110,   110,   110,   110,
     110,   110,   110,   110,   110,   110,   110,   110,   110,   110,
     110,   111,   111,   112,   112,   112,   112,   112,   112,   112,
     112,   112,   112,   112,   112,   112,   112,   112,   113,   114,
     115,   115,   115,   115,   115,   115,   115,   115,   115,   115,
     115,   115,   115,   115,   115,   115,   115,   115,   115,   115,
     115,   115,   115,   115,   115,   116,   117,   118,   118,   118,
     119,   119,   120,   121,   121,   122
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     2,     1,     1,     1,     1,     2,     2,
       2,     1,     1,     1,     4,     4,     5,     5,     1,     2,
       2,     2,     1,     2,     2,     1,     1,     1,     1,     1,
       5,     5,     9,     9,     9,     9,     7,     7,     1,     1,
       1,     1,     7,     6,     2,     1,     1,     1,     2,     1,
       2,     4,     5,     1,     1,     3,     4,     6,     6,     0,
       7,     7,     2,     2,     2,     1,     1,     1,     4,     4,
       4,     5,     3,     6,     8,     3,     3,     1,     2,     2,
       3,     1,     3,     1,     2,     1,     1,     1,     1,     1,
       2,     3,     2,     3,     6,     1,     1,     1,     1,     1,
       1,     2,     2,     2,     2,     1,     1,     3,     1,     1,
       1,     2,     2,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     1,     1,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     1,     1,
       1,     1,     2,     2,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     1,     1,     1,     1,     4,
       2,     2,     3,     3,     1,     1
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif


/* Context of a parse error.  */
typedef struct
{
  yy_state_t *yyssp;
  yysymbol_kind_t yytoken;
} yypcontext_t;

/* Put in YYARG at most YYARGN of the expected tokens given the
   current YYCTX, and return the number of tokens stored in YYARG.  If
   YYARG is null, return the number of expected tokens (guaranteed to
   be less than YYNTOKENS).  Return YYENOMEM on memory exhaustion.
   Return 0 if there are more than YYARGN expected tokens, yet fill
   YYARG up to YYARGN. */
static int
yypcontext_expected_tokens (const yypcontext_t *yyctx,
                            yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  int yyn = yypact[+*yyctx->yyssp];
  if (!yypact_value_is_default (yyn))
    {
      /* Start YYX at -YYN if negative to avoid negative indexes in
         YYCHECK.  In other words, skip the first -YYN actions for
         this state because they are default actions.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;
      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yyx;
      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
        if (yycheck[yyx + yyn] == yyx && yyx != YYSYMBOL_YYerror
            && !yytable_value_is_error (yytable[yyx + yyn]))
          {
            if (!yyarg)
              ++yycount;
            else if (yycount == yyargn)
              return 0;
            else
              yyarg[yycount++] = YY_CAST (yysymbol_kind_t, yyx);
          }
    }
  if (yyarg && yycount == 0 && 0 < yyargn)
    yyarg[0] = YYSYMBOL_YYEMPTY;
  return yycount;
}




#ifndef yystrlen
# if defined __GLIBC__ && defined _STRING_H
#  define yystrlen(S) (YY_CAST (YYPTRDIFF_T, strlen (S)))
# else
/* Return the length of YYSTR.  */
static YYPTRDIFF_T
yystrlen (const char *yystr)
{
  YYPTRDIFF_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
# endif
#endif

#ifndef yystpcpy
# if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#  define yystpcpy stpcpy
# else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
static char *
yystpcpy (char *yydest, const char *yysrc)
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
# endif
#endif

#ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYPTRDIFF_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYPTRDIFF_T yyn = 0;
      char const *yyp = yystr;
      for (;;)
        switch (*++yyp)
          {
          case '\'':
          case ',':
            goto do_not_strip_quotes;

          case '\\':
            if (*++yyp != '\\')
              goto do_not_strip_quotes;
            else
              goto append;

          append:
          default:
            if (yyres)
              yyres[yyn] = *yyp;
            yyn++;
            break;

          case '"':
            if (yyres)
              yyres[yyn] = '\0';
            return yyn;
          }
    do_not_strip_quotes: ;
    }

  if (yyres)
    return yystpcpy (yyres, yystr) - yyres;
  else
    return yystrlen (yystr);
}
#endif


static int
yy_syntax_error_arguments (const yypcontext_t *yyctx,
                           yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  /* There are many possibilities here to consider:
     - If this state is a consistent state with a default action, then
       the only way this function was invoked is if the default action
       is an error action.  In that case, don't check for expected
       tokens because there are none.
     - The only way there can be no lookahead present (in yychar) is if
       this state is a consistent state with a default action.  Thus,
       detecting the absence of a lookahead is sufficient to determine
       that there is no unexpected or expected token to report.  In that
       case, just report a simple "syntax error".
     - Don't assume there isn't a lookahead just because this state is a
       consistent state with a default action.  There might have been a
       previous inconsistent state, consistent state with a non-default
       action, or user semantic action that manipulated yychar.
     - Of course, the expected token list depends on states to have
       correct lookahead information, and it depends on the parser not
       to perform extra reductions after fetching a lookahead from the
       scanner and before detecting a syntax error.  Thus, state merging
       (from LALR or IELR) and default reductions corrupt the expected
       token list.  However, the list is correct for canonical LR with
       one exception: it will still contain any token that will not be
       accepted due to an error action in a later state.
  */
  if (yyctx->yytoken != YYSYMBOL_YYEMPTY)
    {
      int yyn;
      if (yyarg)
        yyarg[yycount] = yyctx->yytoken;
      ++yycount;
      yyn = yypcontext_expected_tokens (yyctx,
                                        yyarg ? yyarg + 1 : yyarg, yyargn - 1);
      if (yyn == YYENOMEM)
        return YYENOMEM;
      else
        yycount += yyn;
    }
  return yycount;
}

/* Copy into *YYMSG, which is of size *YYMSG_ALLOC, an error message
   about the unexpected token YYTOKEN for the state stack whose top is
   YYSSP.

   Return 0 if *YYMSG was successfully written.  Return -1 if *YYMSG is
   not large enough to hold the message.  In that case, also set
   *YYMSG_ALLOC to the required number of bytes.  Return YYENOMEM if the
   required number of bytes is too large to store.  */
static int
yysyntax_error (YYPTRDIFF_T *yymsg_alloc, char **yymsg,
                const yypcontext_t *yyctx)
{
  enum { YYARGS_MAX = 5 };
  /* Internationalized format string. */
  const char *yyformat = YY_NULLPTR;
  /* Arguments of yyformat: reported tokens (one for the "unexpected",
     one per "expected"). */
  yysymbol_kind_t yyarg[YYARGS_MAX];
  /* Cumulated lengths of YYARG.  */
  YYPTRDIFF_T yysize = 0;

  /* Actual size of YYARG. */
  int yycount = yy_syntax_error_arguments (yyctx, yyarg, YYARGS_MAX);
  if (yycount == YYENOMEM)
    return YYENOMEM;

  switch (yycount)
    {
#define YYCASE_(N, S)                       \
      case N:                               \
        yyformat = S;                       \
        break
    default: /* Avoid compiler warnings. */
      YYCASE_(0, YY_("syntax error"));
      YYCASE_(1, YY_("syntax error, unexpected %s"));
      YYCASE_(2, YY_("syntax error, unexpected %s, expecting %s"));
      YYCASE_(3, YY_("syntax error, unexpected %s, expecting %s or %s"));
      YYCASE_(4, YY_("syntax error, unexpected %s, expecting %s or %s or %s"));
      YYCASE_(5, YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s"));
#undef YYCASE_
    }

  /* Compute error message size.  Don't count the "%s"s, but reserve
     room for the terminator.  */
  yysize = yystrlen (yyformat) - 2 * yycount + 1;
  {
    int yyi;
    for (yyi = 0; yyi < yycount; ++yyi)
      {
        YYPTRDIFF_T yysize1
          = yysize + yytnamerr (YY_NULLPTR, yytname[yyarg[yyi]]);
        if (yysize <= yysize1 && yysize1 <= YYSTACK_ALLOC_MAXIMUM)
          yysize = yysize1;
        else
          return YYENOMEM;
      }
  }

  if (*yymsg_alloc < yysize)
    {
      *yymsg_alloc = 2 * yysize;
      if (! (yysize <= *yymsg_alloc
             && *yymsg_alloc <= YYSTACK_ALLOC_MAXIMUM))
        *yymsg_alloc = YYSTACK_ALLOC_MAXIMUM;
      return -1;
    }

  /* Avoid sprintf, as that infringes on the user's name space.
     Don't have undefined behavior even if the translation
     produced a string with the wrong number of "%s"s.  */
  {
    char *yyp = *yymsg;
    int yyi = 0;
    while ((*yyp = *yyformat) != '\0')
      if (*yyp == '%' && yyformat[1] == 's' && yyi < yycount)
        {
          yyp += yytnamerr (yyp, yytname[yyarg[yyi++]]);
          yyformat += 2;
        }
      else
        {
          ++yyp;
          ++yyformat;
        }
  }
  return 0;
}


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;

  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYPTRDIFF_T yymsg_alloc = sizeof yymsgbuf;

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* programa: lista_estructuras  */
#line 140 "originFiles/parser.y"
                      {
        rootNode = (yyvsp[0].nodo);
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "programa" << endl;
    }
#line 1922 "src/parser.tab.c"
    break;

  case 3: /* lista_estructuras: lista_estructuras estructura  */
#line 148 "originFiles/parser.y"
                                 {
        addSibling((yyvsp[-1].nodo), (yyvsp[0].nodo));
        (yyval.nodo) = (yyvsp[-1].nodo);
        //cout << "Estructura nueva añadida a la inicial" << endl;
    }
#line 1932 "src/parser.tab.c"
    break;

  case 4: /* lista_estructuras: estructura  */
#line 153 "originFiles/parser.y"
                 {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "Estructura inicial" << endl;
    }
#line 1941 "src/parser.tab.c"
    break;

  case 5: /* estructura: declaration_function  */
#line 160 "originFiles/parser.y"
                         {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "Declaracion de funcion" << endl;
    }
#line 1950 "src/parser.tab.c"
    break;

  case 6: /* estructura: lista_instrucciones  */
#line 164 "originFiles/parser.y"
                          {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "Lista de instrucciones" << endl;
    }
#line 1959 "src/parser.tab.c"
    break;

  case 7: /* estructura: main_block  */
#line 168 "originFiles/parser.y"
                 {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "Bloque main" << endl;
    }
#line 1968 "src/parser.tab.c"
    break;

  case 8: /* main_block: TOKEN_MAIN bloque  */
#line 175 "originFiles/parser.y"
                      {
        (yyval.nodo) = createMainNode((yyvsp[0].nodo));
    }
#line 1976 "src/parser.tab.c"
    break;

  case 9: /* main_block: TOKEN_MAIN simple_key  */
#line 178 "originFiles/parser.y"
                            {
        (yyval.nodo) = createMainNode(NULL);
    }
#line 1984 "src/parser.tab.c"
    break;

  case 10: /* lista_instrucciones: lista_instrucciones instruccion  */
#line 184 "originFiles/parser.y"
                                    {
        addSibling((yyvsp[-1].nodo), (yyvsp[0].nodo));
        (yyval.nodo) = (yyvsp[-1].nodo);
        //cout << "Nueva instruccion añadida" << endl;
    }
#line 1994 "src/parser.tab.c"
    break;

  case 11: /* lista_instrucciones: instruccion  */
#line 189 "originFiles/parser.y"
                  {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "Instruccion" << endl;
    }
#line 2003 "src/parser.tab.c"
    break;

  case 12: /* declaration_function: metodo  */
#line 196 "originFiles/parser.y"
           {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "Metodo declaracion: " << endl;
    }
#line 2012 "src/parser.tab.c"
    break;

  case 13: /* declaration_function: funcion  */
#line 200 "originFiles/parser.y"
              {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "Funcion declaracion: " << endl;
    }
#line 2021 "src/parser.tab.c"
    break;

  case 14: /* metodo: TOKEN_FUNC TOKEN_ID complex_var_group simple_key  */
#line 207 "originFiles/parser.y"
                                                     {
        (yyval.nodo) = createFuncDeclNode(TYPE_VOID, (yyvsp[-2].valor_cadena), (yyvsp[-1].nodo), (yyvsp[0].nodo));
        //cout << "Proto metodo: " << $2 << endl;
    }
#line 2030 "src/parser.tab.c"
    break;

  case 15: /* metodo: TOKEN_FUNC TOKEN_ID complex_var_group bloque  */
#line 211 "originFiles/parser.y"
                                                   {
        (yyval.nodo) = createFuncDeclNode(TYPE_VOID, (yyvsp[-2].valor_cadena), (yyvsp[-1].nodo), (yyvsp[0].nodo));
        //cout << "Metodo completo: " << $2 << endl;
    }
#line 2039 "src/parser.tab.c"
    break;

  case 16: /* funcion: TOKEN_FUNC tipo TOKEN_ID complex_var_group simple_key  */
#line 218 "originFiles/parser.y"
                                                          {
        (yyval.nodo) = createFuncDeclNode((yyvsp[-3].tipo_dato), (yyvsp[-2].valor_cadena), (yyvsp[-1].nodo), (yyvsp[0].nodo));
        //cout << "Proto funcion: " << $3 << endl;
    }
#line 2048 "src/parser.tab.c"
    break;

  case 17: /* funcion: TOKEN_FUNC tipo TOKEN_ID complex_var_group bloque  */
#line 222 "originFiles/parser.y"
                                                        {
        (yyval.nodo) = createFuncDeclNode((yyvsp[-3].tipo_dato), (yyvsp[-2].valor_cadena), (yyvsp[-1].nodo), (yyvsp[0].nodo));
        //cout << "Funcion completa: " << $3 << endl;
    }
#line 2057 "src/parser.tab.c"
    break;

  case 18: /* instruccion: semiInstruction  */
#line 229 "originFiles/parser.y"
                    {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "Semiinstruccion" << endl;
    }
#line 2066 "src/parser.tab.c"
    break;

  case 19: /* instruccion: declaration_variable TOKEN_END  */
#line 233 "originFiles/parser.y"
                                     {
        (yyval.nodo) = (yyvsp[-1].nodo);
        //cout << "no inicializada" << endl;
    }
#line 2075 "src/parser.tab.c"
    break;

  case 20: /* instruccion: systemInOut TOKEN_END  */
#line 237 "originFiles/parser.y"
                            {
        (yyval.nodo) = (yyvsp[-1].nodo);
        //cout << "Acceso a consola" << endl;
    }
#line 2084 "src/parser.tab.c"
    break;

  case 21: /* instruccion: retorno TOKEN_END  */
#line 241 "originFiles/parser.y"
                        {
        (yyval.nodo) = (yyvsp[-1].nodo);
        //cout << "Retorno" << endl;
    }
#line 2093 "src/parser.tab.c"
    break;

  case 22: /* instruccion: estructurasControl  */
#line 245 "originFiles/parser.y"
                         {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "Estructura de control" << endl;
    }
#line 2102 "src/parser.tab.c"
    break;

  case 23: /* instruccion: TOKEN_EXIT TOKEN_END  */
#line 249 "originFiles/parser.y"
                           {
        (yyval.nodo) = createExitNode();
    }
#line 2110 "src/parser.tab.c"
    break;

  case 24: /* instruccion: error TOKEN_END  */
#line 252 "originFiles/parser.y"
                      {
        /* Se recupera consumiendo hasta el siguiente ';' */
        (yyval.nodo) = NULL;
        yyerrok;
    }
#line 2120 "src/parser.tab.c"
    break;

  case 25: /* estructurasControl: compareStruct  */
#line 260 "originFiles/parser.y"
                  {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "Estructura de comparacion" << endl;
    }
#line 2129 "src/parser.tab.c"
    break;

  case 26: /* estructurasControl: repetitiveStruc  */
#line 264 "originFiles/parser.y"
                      {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "Estructura de comparacion" << endl;
    }
#line 2138 "src/parser.tab.c"
    break;

  case 27: /* repetitiveStruc: whileStruct  */
#line 271 "originFiles/parser.y"
               {
        (yyval.nodo) = (yyvsp[0].nodo);
    }
#line 2146 "src/parser.tab.c"
    break;

  case 28: /* repetitiveStruc: forStruct  */
#line 274 "originFiles/parser.y"
               {
        (yyval.nodo) = (yyvsp[0].nodo);
    }
#line 2154 "src/parser.tab.c"
    break;

  case 29: /* repetitiveStruc: doWhileStruct  */
#line 277 "originFiles/parser.y"
                   {
        (yyval.nodo) = (yyvsp[0].nodo);
    }
#line 2162 "src/parser.tab.c"
    break;

  case 30: /* whileStruct: TOKEN_REC_WHILE TOKEN_PAREN_OPEN booleano TOKEN_PAREN_CLOSE bloque  */
#line 283 "originFiles/parser.y"
                                                                      {
        (yyval.nodo) = createWhileNode((yyvsp[-2].nodo), (yyvsp[0].nodo));
    }
#line 2170 "src/parser.tab.c"
    break;

  case 31: /* whileStruct: TOKEN_REC_WHILE TOKEN_PAREN_OPEN idCallVarFun TOKEN_PAREN_CLOSE bloque  */
#line 286 "originFiles/parser.y"
                                                                            {
        (yyval.nodo) = createWhileNode((yyvsp[-2].nodo), (yyvsp[0].nodo));
    }
#line 2178 "src/parser.tab.c"
    break;

  case 32: /* forStruct: TOKEN_REC_FOR TOKEN_PAREN_OPEN declaration_variable TOKEN_COMMA booleano TOKEN_COMMA incremento TOKEN_PAREN_CLOSE bloque  */
#line 292 "originFiles/parser.y"
                                                                                                                            {
        (yyval.nodo) = createForNode((yyvsp[-6].nodo), (yyvsp[-4].nodo), (yyvsp[-2].nodo), (yyvsp[0].nodo));
   }
#line 2186 "src/parser.tab.c"
    break;

  case 33: /* forStruct: TOKEN_REC_FOR TOKEN_PAREN_OPEN declaration_variable TOKEN_COMMA booleano TOKEN_COMMA asignacion TOKEN_PAREN_CLOSE bloque  */
#line 295 "originFiles/parser.y"
                                                                                                                              {
        (yyval.nodo) = createForNode((yyvsp[-6].nodo), (yyvsp[-4].nodo), (yyvsp[-2].nodo), (yyvsp[0].nodo));
   }
#line 2194 "src/parser.tab.c"
    break;

  case 34: /* forStruct: TOKEN_REC_FOR TOKEN_PAREN_OPEN asignacion TOKEN_COMMA booleano TOKEN_COMMA incremento TOKEN_PAREN_CLOSE bloque  */
#line 298 "originFiles/parser.y"
                                                                                                                    {
        (yyval.nodo) = createForNode((yyvsp[-6].nodo), (yyvsp[-4].nodo), (yyvsp[-2].nodo), (yyvsp[0].nodo));
   }
#line 2202 "src/parser.tab.c"
    break;

  case 35: /* forStruct: TOKEN_REC_FOR TOKEN_PAREN_OPEN asignacion TOKEN_COMMA booleano TOKEN_COMMA asignacion TOKEN_PAREN_CLOSE bloque  */
#line 301 "originFiles/parser.y"
                                                                                                                    {
        (yyval.nodo) = createForNode((yyvsp[-6].nodo), (yyvsp[-4].nodo), (yyvsp[-2].nodo), (yyvsp[0].nodo));
   }
#line 2210 "src/parser.tab.c"
    break;

  case 36: /* doWhileStruct: TOKEN_REC_DO bloque TOKEN_REC_WHILE TOKEN_PAREN_OPEN booleano TOKEN_PAREN_CLOSE TOKEN_END  */
#line 307 "originFiles/parser.y"
                                                                                             {
        (yyval.nodo) = createDoWhileNode((yyvsp[-2].nodo), (yyvsp[-5].nodo));
    }
#line 2218 "src/parser.tab.c"
    break;

  case 37: /* doWhileStruct: TOKEN_REC_DO bloque TOKEN_REC_WHILE TOKEN_PAREN_OPEN idCallVarFun TOKEN_PAREN_CLOSE TOKEN_END  */
#line 310 "originFiles/parser.y"
                                                                                                   {
        (yyval.nodo) = createDoWhileNode((yyvsp[-2].nodo),(yyvsp[-5].nodo));
    }
#line 2226 "src/parser.tab.c"
    break;

  case 38: /* compareStruct: ifStruct  */
#line 316 "originFiles/parser.y"
             {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "If" << endl;
    }
#line 2235 "src/parser.tab.c"
    break;

  case 39: /* compareStruct: switchStruct  */
#line 320 "originFiles/parser.y"
                  {
        (yyval.nodo) = (yyvsp[0].nodo);
    }
#line 2243 "src/parser.tab.c"
    break;

  case 40: /* switchStruct: trueSwitch  */
#line 326 "originFiles/parser.y"
              {
        (yyval.nodo) = (yyvsp[0].nodo);
    }
#line 2251 "src/parser.tab.c"
    break;

  case 41: /* switchStruct: protoSwitch  */
#line 329 "originFiles/parser.y"
                 {
        (yyval.nodo) = (yyvsp[0].nodo);
    }
#line 2259 "src/parser.tab.c"
    break;

  case 42: /* trueSwitch: TOKEN_CMP_SWITCH TOKEN_PAREN_OPEN TOKEN_ID TOKEN_PAREN_CLOSE TOKEN_LLAVE_OPEN cases TOKEN_LLAVE_CLOSE  */
#line 335 "originFiles/parser.y"
                                                                                                         {
        (yyval.nodo) = createSwitchNode(createIdNode((yyvsp[-4].valor_cadena)),(yyvsp[-1].nodo));        
    }
#line 2267 "src/parser.tab.c"
    break;

  case 43: /* protoSwitch: TOKEN_CMP_SWITCH TOKEN_PAREN_OPEN TOKEN_ID TOKEN_PAREN_CLOSE TOKEN_LLAVE_OPEN TOKEN_LLAVE_CLOSE  */
#line 341 "originFiles/parser.y"
                                                                                                   {
        (yyval.nodo) = createSwitchNode(createIdNode((yyvsp[-3].valor_cadena)),NULL);
    }
#line 2275 "src/parser.tab.c"
    break;

  case 44: /* cases: switchCase switchDefault  */
#line 347 "originFiles/parser.y"
                            {
        addSibling((yyvsp[-1].nodo),(yyvsp[0].nodo)); (yyval.nodo) = (yyvsp[-1].nodo);
    }
#line 2283 "src/parser.tab.c"
    break;

  case 45: /* cases: switchCase  */
#line 350 "originFiles/parser.y"
                {
        (yyval.nodo) = (yyvsp[0].nodo);
    }
#line 2291 "src/parser.tab.c"
    break;

  case 46: /* cases: switchDefault  */
#line 353 "originFiles/parser.y"
                   {
        (yyval.nodo) = (yyvsp[0].nodo);
    }
#line 2299 "src/parser.tab.c"
    break;

  case 47: /* switchCase: switchCaseB  */
#line 359 "originFiles/parser.y"
               {
        (yyval.nodo) = (yyvsp[0].nodo);
    }
#line 2307 "src/parser.tab.c"
    break;

  case 48: /* switchCase: switchCase switchCaseB  */
#line 362 "originFiles/parser.y"
                            {
        addSibling((yyvsp[-1].nodo),(yyvsp[0].nodo)); (yyval.nodo) = (yyvsp[-1].nodo);
    }
#line 2315 "src/parser.tab.c"
    break;

  case 49: /* switchCase: switchCaseA  */
#line 365 "originFiles/parser.y"
                 {
        (yyval.nodo) = (yyvsp[0].nodo);
    }
#line 2323 "src/parser.tab.c"
    break;

  case 50: /* switchCase: switchCase switchCaseA  */
#line 368 "originFiles/parser.y"
                            {
        addSibling((yyvsp[-1].nodo),(yyvsp[0].nodo)); (yyval.nodo) = (yyvsp[-1].nodo);
    }
#line 2331 "src/parser.tab.c"
    break;

  case 51: /* switchCaseB: TOKEN_CMP_CASE expresion TOKEN_START lista_instrucciones  */
#line 374 "originFiles/parser.y"
                                                            {
        (yyval.nodo) = createCaseNode((yyvsp[-2].nodo), (yyvsp[0].nodo));
    }
#line 2339 "src/parser.tab.c"
    break;

  case 52: /* switchCaseA: TOKEN_CMP_CASE expresion TOKEN_START lista_instrucciones TOKEN_BREAK  */
#line 380 "originFiles/parser.y"
                                                                        {
        (yyval.nodo) = createCaseNode((yyvsp[-3].nodo), (yyvsp[-1].nodo));
    }
#line 2347 "src/parser.tab.c"
    break;

  case 53: /* switchDefault: protoDefault  */
#line 386 "originFiles/parser.y"
                {
        (yyval.nodo) = (yyvsp[0].nodo);
    }
#line 2355 "src/parser.tab.c"
    break;

  case 54: /* switchDefault: trueDefault  */
#line 389 "originFiles/parser.y"
                 {
        (yyval.nodo) = (yyvsp[0].nodo);
    }
#line 2363 "src/parser.tab.c"
    break;

  case 55: /* protoDefault: TOKEN_CMP_DEFAULT TOKEN_START TOKEN_BREAK  */
#line 395 "originFiles/parser.y"
                                             {
        (yyval.nodo) = createCaseNode(NULL, NULL);
    }
#line 2371 "src/parser.tab.c"
    break;

  case 56: /* trueDefault: TOKEN_CMP_DEFAULT TOKEN_START lista_instrucciones TOKEN_BREAK  */
#line 401 "originFiles/parser.y"
                                                                 {
        (yyval.nodo) = createCaseNode(NULL, (yyvsp[-1].nodo));
    }
#line 2379 "src/parser.tab.c"
    break;

  case 57: /* ifStruct: TOKEN_CMP_IF TOKEN_PAREN_OPEN booleano TOKEN_PAREN_CLOSE bloque elseStructs  */
#line 407 "originFiles/parser.y"
                                                                                {
        (yyval.nodo) = createIfNode((yyvsp[-3].nodo), (yyvsp[-1].nodo), (yyvsp[0].nodo));
        //cout << "IF con bloque" << endl;
    }
#line 2388 "src/parser.tab.c"
    break;

  case 58: /* ifStruct: TOKEN_CMP_IF TOKEN_PAREN_OPEN booleano TOKEN_PAREN_CLOSE simple_key elseStructs  */
#line 411 "originFiles/parser.y"
                                                                                      {
        (yyval.nodo) = createIfNode((yyvsp[-3].nodo), (yyvsp[-1].nodo), (yyvsp[0].nodo));
        //cout << "IF con bloque vacío" << endl;
    }
#line 2397 "src/parser.tab.c"
    break;

  case 59: /* elseStructs: %empty  */
#line 418 "originFiles/parser.y"
                {
        (yyval.nodo) = NULL;
        //cout << "IF sin ELSE" << endl;
    }
#line 2406 "src/parser.tab.c"
    break;

  case 60: /* elseStructs: TOKEN_CMP_ELSE TOKEN_CMP_IF TOKEN_PAREN_OPEN booleano TOKEN_PAREN_CLOSE bloque elseStructs  */
#line 422 "originFiles/parser.y"
                                                                                                 {
        (yyval.nodo) = createIfNode((yyvsp[-3].nodo), (yyvsp[-1].nodo), (yyvsp[0].nodo));
        //cout << "ELSE IF con bloque" << endl;
    }
#line 2415 "src/parser.tab.c"
    break;

  case 61: /* elseStructs: TOKEN_CMP_ELSE TOKEN_CMP_IF TOKEN_PAREN_OPEN booleano TOKEN_PAREN_CLOSE simple_key elseStructs  */
#line 426 "originFiles/parser.y"
                                                                                                     {
        (yyval.nodo) = createIfNode((yyvsp[-3].nodo), (yyvsp[-1].nodo), (yyvsp[0].nodo));
        //cout << "ELSE IF con bloque vacío" << endl;
    }
#line 2424 "src/parser.tab.c"
    break;

  case 62: /* elseStructs: TOKEN_CMP_ELSE bloque  */
#line 430 "originFiles/parser.y"
                            {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "ELSE con contenido" << endl;
    }
#line 2433 "src/parser.tab.c"
    break;

  case 63: /* elseStructs: TOKEN_CMP_ELSE simple_key  */
#line 434 "originFiles/parser.y"
                                {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "ELSE vacío" << endl;
    }
#line 2442 "src/parser.tab.c"
    break;

  case 64: /* retorno: TOKEN_FUNC_RETURN expresion  */
#line 441 "originFiles/parser.y"
                                {
        (yyval.nodo) = createReturnNode((yyvsp[0].nodo));
        //cout << "Retorno de una expresion" << endl;
    }
#line 2451 "src/parser.tab.c"
    break;

  case 65: /* retorno: TOKEN_FUNC_RETURN  */
#line 445 "originFiles/parser.y"
                        {
        (yyval.nodo) = createReturnNode(nullptr);
        //cout << "Retorno vacio" << endl;
    }
#line 2460 "src/parser.tab.c"
    break;

  case 66: /* systemInOut: systemIn  */
#line 452 "originFiles/parser.y"
             {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "Entrada desde consola" << endl;
    }
#line 2469 "src/parser.tab.c"
    break;

  case 67: /* systemInOut: systemOut  */
#line 456 "originFiles/parser.y"
                {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "Salida a consola" << endl;
    }
#line 2478 "src/parser.tab.c"
    break;

  case 68: /* systemIn: TOKEN_IO_IN TOKEN_PAREN_OPEN TOKEN_ID TOKEN_PAREN_CLOSE  */
#line 463 "originFiles/parser.y"
                                                            {
        (yyval.nodo) = createReadNode((yyvsp[-1].valor_cadena));
    }
#line 2486 "src/parser.tab.c"
    break;

  case 69: /* systemOut: TOKEN_IO_OUT TOKEN_PAREN_OPEN expresion TOKEN_PAREN_CLOSE  */
#line 469 "originFiles/parser.y"
                                                              {
        (yyval.nodo) = createWriteNode((yyvsp[-1].nodo));
    }
#line 2494 "src/parser.tab.c"
    break;

  case 70: /* systemOut: TOKEN_IO_OUT_JMPLN TOKEN_PAREN_OPEN expresion TOKEN_PAREN_CLOSE  */
#line 472 "originFiles/parser.y"
                                                                      {
        (yyval.nodo) = createPrintlnNode((yyvsp[-1].nodo));
    }
#line 2502 "src/parser.tab.c"
    break;

  case 71: /* declaration_variable: TOKEN_VAR tipo TOKEN_ID TOKEN_OP_ASIGN expresion  */
#line 478 "originFiles/parser.y"
                                                     {
        (yyval.nodo) = createVarDeclNode((yyvsp[-3].tipo_dato), (yyvsp[-2].valor_cadena), (yyvsp[0].nodo));
        //cout << "inicializada" << endl;
    }
#line 2511 "src/parser.tab.c"
    break;

  case 72: /* declaration_variable: TOKEN_VAR tipo TOKEN_ID  */
#line 482 "originFiles/parser.y"
                              {
        (yyval.nodo) = createVarDeclNode((yyvsp[-1].tipo_dato), (yyvsp[0].valor_cadena), nullptr);
        //cout << "no inicializada" << endl;
    }
#line 2520 "src/parser.tab.c"
    break;

  case 73: /* declaration_variable: TOKEN_VAR tipo TOKEN_ID TOKEN_CORCH_OPEN expresion TOKEN_CORCH_CLOSE  */
#line 486 "originFiles/parser.y"
                                                                           {
        (yyval.nodo) = createArrayDeclNode((yyvsp[-4].tipo_dato), (yyvsp[-3].valor_cadena), (yyvsp[-1].nodo), NULL);
    }
#line 2528 "src/parser.tab.c"
    break;

  case 74: /* declaration_variable: TOKEN_VAR tipo TOKEN_ID TOKEN_CORCH_OPEN expresion TOKEN_CORCH_CLOSE TOKEN_OP_ASIGN array_init  */
#line 489 "originFiles/parser.y"
                                                                                                     {
        (yyval.nodo) = createArrayDeclNode((yyvsp[-6].tipo_dato), (yyvsp[-5].valor_cadena), (yyvsp[-3].nodo), (yyvsp[0].nodo));
    }
#line 2536 "src/parser.tab.c"
    break;

  case 75: /* array_init: TOKEN_LLAVE_OPEN array_init_list TOKEN_LLAVE_CLOSE  */
#line 495 "originFiles/parser.y"
                                                       {
        (yyval.nodo) = (yyvsp[-1].nodo);
    }
#line 2544 "src/parser.tab.c"
    break;

  case 76: /* array_init_list: array_init_list TOKEN_COMMA expresion  */
#line 501 "originFiles/parser.y"
                                          {
        addSibling((yyvsp[-2].nodo), (yyvsp[0].nodo));
        (yyval.nodo) = (yyvsp[-2].nodo);
    }
#line 2553 "src/parser.tab.c"
    break;

  case 77: /* array_init_list: expresion  */
#line 505 "originFiles/parser.y"
                {
        (yyval.nodo) = (yyvsp[0].nodo);
    }
#line 2561 "src/parser.tab.c"
    break;

  case 78: /* semiInstruction: asignacion TOKEN_END  */
#line 511 "originFiles/parser.y"
                         {
        (yyval.nodo) = (yyvsp[-1].nodo);
        //cout << "instruccion de asignacion" << endl;
    }
#line 2570 "src/parser.tab.c"
    break;

  case 79: /* semiInstruction: expresion TOKEN_END  */
#line 515 "originFiles/parser.y"
                          {
        (yyval.nodo) = (yyvsp[-1].nodo);
        //cout << "expresion" << endl;
    }
#line 2579 "src/parser.tab.c"
    break;

  case 80: /* complex_var_group: TOKEN_PAREN_OPEN complex_var_list TOKEN_PAREN_CLOSE  */
#line 522 "originFiles/parser.y"
                                                        {
        (yyval.nodo) = (yyvsp[-1].nodo);
        //cout << "Grupo de variables" << endl;
    }
#line 2588 "src/parser.tab.c"
    break;

  case 81: /* complex_var_group: parentesis_simple  */
#line 526 "originFiles/parser.y"
                        {
        (yyval.nodo) = NULL;
        //cout << "Parentesis vacio" << endl;
    }
#line 2597 "src/parser.tab.c"
    break;

  case 82: /* complex_var_list: complex_var_list TOKEN_COMMA variable_simple  */
#line 533 "originFiles/parser.y"
                                                 {
        addSibling((yyvsp[-2].nodo), (yyvsp[0].nodo));
        (yyval.nodo) = (yyvsp[-2].nodo);
        //cout << "Nueva variable añadida" << endl;     
    }
#line 2607 "src/parser.tab.c"
    break;

  case 83: /* complex_var_list: variable_simple  */
#line 538 "originFiles/parser.y"
                      {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "Nueva variable simple" << endl;     
    }
#line 2616 "src/parser.tab.c"
    break;

  case 84: /* variable_simple: tipo TOKEN_ID  */
#line 545 "originFiles/parser.y"
                  {
        (yyval.nodo) = createVarDeclNode((yyvsp[-1].tipo_dato), (yyvsp[0].valor_cadena), NULL);
        //cout << "Parametro: " << $2 << endl;        
    }
#line 2625 "src/parser.tab.c"
    break;

  case 85: /* tipo: TOKEN_TYPE_INT  */
#line 552 "originFiles/parser.y"
                   {
        (yyval.tipo_dato) = TYPE_INT;
        //cout << "Tipo entero" << endl;
    }
#line 2634 "src/parser.tab.c"
    break;

  case 86: /* tipo: TOKEN_TYPE_REAL  */
#line 556 "originFiles/parser.y"
                      {
        (yyval.tipo_dato) = TYPE_REAL;
        //cout << "Tipo real" << endl;
    }
#line 2643 "src/parser.tab.c"
    break;

  case 87: /* tipo: TOKEN_TYPE_BOOL  */
#line 560 "originFiles/parser.y"
                      {
        (yyval.tipo_dato) = TYPE_BOOL;
        //cout << "Tipo booleano" << endl;
    }
#line 2652 "src/parser.tab.c"
    break;

  case 88: /* tipo: TOKEN_TYPE_STRING  */
#line 564 "originFiles/parser.y"
                        {
        (yyval.tipo_dato) = TYPE_STRING;
        //cout << "Tipo string" << endl;
    }
#line 2661 "src/parser.tab.c"
    break;

  case 89: /* tipo: TOKEN_TYPE_CHAR  */
#line 568 "originFiles/parser.y"
                      {
        (yyval.tipo_dato) = TYPE_CHAR;
        //cout << "Tipo caracter" << endl;
    }
#line 2670 "src/parser.tab.c"
    break;

  case 90: /* parentesis_simple: TOKEN_PAREN_OPEN TOKEN_PAREN_CLOSE  */
#line 575 "originFiles/parser.y"
                                       {
        (yyval.nodo) = NULL;
        //cout << "parentesis_simple" << endl;
    }
#line 2679 "src/parser.tab.c"
    break;

  case 91: /* bloque: TOKEN_LLAVE_OPEN lista_instrucciones TOKEN_LLAVE_CLOSE  */
#line 582 "originFiles/parser.y"
                                                           {
        (yyval.nodo) = (yyvsp[-1].nodo);
        //cout << "bloque" << endl;
    }
#line 2688 "src/parser.tab.c"
    break;

  case 92: /* simple_key: TOKEN_LLAVE_OPEN TOKEN_LLAVE_CLOSE  */
#line 589 "originFiles/parser.y"
                                       {
        (yyval.nodo) = NULL;
        //cout << "bloque vacio" << endl;
    }
#line 2697 "src/parser.tab.c"
    break;

  case 93: /* asignacion: TOKEN_ID TOKEN_OP_ASIGN expresion  */
#line 596 "originFiles/parser.y"
                                      {
        (yyval.nodo) = createAssignNode((yyvsp[-2].valor_cadena), (yyvsp[0].nodo));
        //cout << "Asignacion: " << $1 << " = expresion" << endl;
    }
#line 2706 "src/parser.tab.c"
    break;

  case 94: /* asignacion: TOKEN_ID TOKEN_CORCH_OPEN expresion TOKEN_CORCH_CLOSE TOKEN_OP_ASIGN expresion  */
#line 600 "originFiles/parser.y"
                                                                                     {
        (yyval.nodo) = createArrayAssignNode((yyvsp[-5].valor_cadena), (yyvsp[-3].nodo), (yyvsp[0].nodo));
    }
#line 2714 "src/parser.tab.c"
    break;

  case 95: /* expresion: number  */
#line 606 "originFiles/parser.y"
           {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "expresion numerica" << endl;
    }
#line 2723 "src/parser.tab.c"
    break;

  case 96: /* expresion: incremento  */
#line 610 "originFiles/parser.y"
                 {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "expresion incremento" << endl;
    }
#line 2732 "src/parser.tab.c"
    break;

  case 97: /* expresion: booleano  */
#line 614 "originFiles/parser.y"
               {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "expresion booleana" << endl;
    }
#line 2741 "src/parser.tab.c"
    break;

  case 98: /* expresion: caracteres  */
#line 618 "originFiles/parser.y"
                 {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "expresion de caracteres" << endl;
    }
#line 2750 "src/parser.tab.c"
    break;

  case 99: /* expresion: concatenacion  */
#line 622 "originFiles/parser.y"
                   {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "expresion de concatenacion" << endl;
    }
#line 2759 "src/parser.tab.c"
    break;

  case 100: /* expresion: idCallVarFun  */
#line 626 "originFiles/parser.y"
                   {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "expresion identificador" << endl;
    }
#line 2768 "src/parser.tab.c"
    break;

  case 101: /* incremento: TOKEN_OP_INCREMENT TOKEN_ID  */
#line 633 "originFiles/parser.y"
                                {
        (yyval.nodo) = createUnaryNode(TOKEN_OP_INCREMENT, createIdNode((yyvsp[0].valor_cadena)));
        //cout << "pre-incremento: ++" << $2 << endl;
    }
#line 2777 "src/parser.tab.c"
    break;

  case 102: /* incremento: TOKEN_OP_DECREMENT TOKEN_ID  */
#line 637 "originFiles/parser.y"
                                  {
        (yyval.nodo) = createUnaryNode(TOKEN_OP_DECREMENT, createIdNode((yyvsp[0].valor_cadena)));
        //cout << "pre-decremento: --" << $2 << endl;
    }
#line 2786 "src/parser.tab.c"
    break;

  case 103: /* incremento: TOKEN_ID TOKEN_OP_INCREMENT  */
#line 641 "originFiles/parser.y"
                                  {
        (yyval.nodo) = createUnaryNode(TOKEN_OP_INCREMENT, createIdNode((yyvsp[-1].valor_cadena)));
        //cout << "post-incremento: " << $1 << "++" << endl;
    }
#line 2795 "src/parser.tab.c"
    break;

  case 104: /* incremento: TOKEN_ID TOKEN_OP_DECREMENT  */
#line 645 "originFiles/parser.y"
                                  {
        (yyval.nodo) = createUnaryNode(TOKEN_OP_DECREMENT, createIdNode((yyvsp[-1].valor_cadena)));
        //cout << "post-decremento: " << $1 << "--" << endl;
    }
#line 2804 "src/parser.tab.c"
    break;

  case 105: /* booleano: TOKEN_FALSE  */
#line 652 "originFiles/parser.y"
                {
        (yyval.nodo) = createBoolNode(false);
        //cout << "booleano: " << $1 << endl; 
    }
#line 2813 "src/parser.tab.c"
    break;

  case 106: /* booleano: TOKEN_TRUE  */
#line 656 "originFiles/parser.y"
                 {
        (yyval.nodo) = createBoolNode(true);
        //cout << "booleano: " << $1 << endl; 
    }
#line 2822 "src/parser.tab.c"
    break;

  case 107: /* booleano: TOKEN_PAREN_OPEN booleano TOKEN_PAREN_CLOSE  */
#line 660 "originFiles/parser.y"
                                                  {
        (yyval.nodo) = (yyvsp[-1].nodo);
        //cout << "booleano entre parentesis" << endl;  
    }
#line 2831 "src/parser.tab.c"
    break;

  case 108: /* booleano: relacional  */
#line 664 "originFiles/parser.y"
                 {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "expresion relacional" << endl;
    }
#line 2840 "src/parser.tab.c"
    break;

  case 109: /* booleano: comparacion  */
#line 668 "originFiles/parser.y"
                  {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "expresion de comparacion" << endl;
    }
#line 2849 "src/parser.tab.c"
    break;

  case 110: /* booleano: logico  */
#line 672 "originFiles/parser.y"
             {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "expresion logica" << endl;
    }
#line 2858 "src/parser.tab.c"
    break;

  case 111: /* logico: TOKEN_OP_NOT booleano  */
#line 679 "originFiles/parser.y"
                          {
        (yyval.nodo) = createUnaryNode(TOKEN_OP_NOT, (yyvsp[0].nodo));
        //cout << "negacion logica (!booleano)" << endl;
    }
#line 2867 "src/parser.tab.c"
    break;

  case 112: /* logico: TOKEN_OP_NOT idCallVarFun  */
#line 683 "originFiles/parser.y"
                                {
        (yyval.nodo) = createUnaryNode(TOKEN_OP_NOT, (yyvsp[0].nodo));
        //cout << "negacion logica (!id)" << endl;
    }
#line 2876 "src/parser.tab.c"
    break;

  case 113: /* logico: booleano TOKEN_OP_OR booleano  */
#line 687 "originFiles/parser.y"
                                    {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_OR, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "OR logico (bool || bool)" << endl;
    }
#line 2885 "src/parser.tab.c"
    break;

  case 114: /* logico: booleano TOKEN_OP_AND booleano  */
#line 691 "originFiles/parser.y"
                                     {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_AND, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "AND logico (bool && bool)" << endl;
    }
#line 2894 "src/parser.tab.c"
    break;

  case 115: /* logico: idCallVarFun TOKEN_OP_OR booleano  */
#line 695 "originFiles/parser.y"
                                        {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_OR, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "OR logico (id || bool)" << endl;
    }
#line 2903 "src/parser.tab.c"
    break;

  case 116: /* logico: idCallVarFun TOKEN_OP_AND booleano  */
#line 699 "originFiles/parser.y"
                                         {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_AND, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "AND logico (id && bool)" << endl;
    }
#line 2912 "src/parser.tab.c"
    break;

  case 117: /* logico: booleano TOKEN_OP_OR idCallVarFun  */
#line 703 "originFiles/parser.y"
                                        {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_OR, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "OR logico (bool || id)" << endl;
    }
#line 2921 "src/parser.tab.c"
    break;

  case 118: /* logico: booleano TOKEN_OP_AND idCallVarFun  */
#line 707 "originFiles/parser.y"
                                         {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_AND, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "AND logico (bool && id)" << endl;
    }
#line 2930 "src/parser.tab.c"
    break;

  case 119: /* logico: idCallVarFun TOKEN_OP_OR idCallVarFun  */
#line 711 "originFiles/parser.y"
                                            {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_OR, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "OR logico (id || id)" << endl;
    }
#line 2939 "src/parser.tab.c"
    break;

  case 120: /* logico: idCallVarFun TOKEN_OP_AND idCallVarFun  */
#line 715 "originFiles/parser.y"
                                             {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_AND, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "AND logico (id && id)" << endl;
    }
#line 2948 "src/parser.tab.c"
    break;

  case 121: /* comparacion: caracteres TOKEN_OP_EQUALS caracteres  */
#line 722 "originFiles/parser.y"
                                          {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_EQUALS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "comparacion: char == char" << endl;
    }
#line 2957 "src/parser.tab.c"
    break;

  case 122: /* comparacion: caracteres TOKEN_OP_NOT_EQUALS caracteres  */
#line 726 "originFiles/parser.y"
                                                {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_NOT_EQUALS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "comparacion: char != char" << endl;
    }
#line 2966 "src/parser.tab.c"
    break;

  case 123: /* comparacion: caracteres TOKEN_OP_EQUALS idCallVarFun  */
#line 730 "originFiles/parser.y"
                                              {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_EQUALS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "comparacion: char == id" << endl;
    }
#line 2975 "src/parser.tab.c"
    break;

  case 124: /* comparacion: caracteres TOKEN_OP_NOT_EQUALS idCallVarFun  */
#line 734 "originFiles/parser.y"
                                                  {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_NOT_EQUALS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "comparacion: char != id" << endl;
    }
#line 2984 "src/parser.tab.c"
    break;

  case 125: /* comparacion: idCallVarFun TOKEN_OP_EQUALS caracteres  */
#line 738 "originFiles/parser.y"
                                              {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_EQUALS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "comparacion: id == char" << endl;
    }
#line 2993 "src/parser.tab.c"
    break;

  case 126: /* comparacion: idCallVarFun TOKEN_OP_NOT_EQUALS caracteres  */
#line 742 "originFiles/parser.y"
                                                  {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_NOT_EQUALS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "comparacion: id != char" << endl;
    }
#line 3002 "src/parser.tab.c"
    break;

  case 127: /* comparacion: number TOKEN_OP_EQUALS number  */
#line 746 "originFiles/parser.y"
                                    {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_EQUALS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "comparacion: num == num" << endl;
    }
#line 3011 "src/parser.tab.c"
    break;

  case 128: /* comparacion: number TOKEN_OP_NOT_EQUALS number  */
#line 750 "originFiles/parser.y"
                                        {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_NOT_EQUALS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "comparacion: num != num" << endl;
    }
#line 3020 "src/parser.tab.c"
    break;

  case 129: /* comparacion: idCallVarFun TOKEN_OP_EQUALS number  */
#line 754 "originFiles/parser.y"
                                          {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_EQUALS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "comparacion: id == num" << endl;
    }
#line 3029 "src/parser.tab.c"
    break;

  case 130: /* comparacion: idCallVarFun TOKEN_OP_NOT_EQUALS number  */
#line 758 "originFiles/parser.y"
                                              {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_NOT_EQUALS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "comparacion: id != num" << endl;
    }
#line 3038 "src/parser.tab.c"
    break;

  case 131: /* comparacion: number TOKEN_OP_EQUALS idCallVarFun  */
#line 762 "originFiles/parser.y"
                                          {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_EQUALS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "comparacion: num == id" << endl;
    }
#line 3047 "src/parser.tab.c"
    break;

  case 132: /* comparacion: number TOKEN_OP_NOT_EQUALS idCallVarFun  */
#line 766 "originFiles/parser.y"
                                              {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_NOT_EQUALS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "comparacion: num != id" << endl;
    }
#line 3056 "src/parser.tab.c"
    break;

  case 133: /* comparacion: idCallVarFun TOKEN_OP_EQUALS idCallVarFun  */
#line 770 "originFiles/parser.y"
                                                {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_EQUALS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "comparacion: id == id" << endl;
    }
#line 3065 "src/parser.tab.c"
    break;

  case 134: /* comparacion: idCallVarFun TOKEN_OP_NOT_EQUALS idCallVarFun  */
#line 774 "originFiles/parser.y"
                                                    {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_NOT_EQUALS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "comparacion: id != id" << endl;
    }
#line 3074 "src/parser.tab.c"
    break;

  case 135: /* relacional: number TOKEN_OP_GREATER number  */
#line 781 "originFiles/parser.y"
                                   {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_GREATER, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "mayor que" << endl;
    }
#line 3083 "src/parser.tab.c"
    break;

  case 136: /* relacional: number TOKEN_OP_LESS number  */
#line 785 "originFiles/parser.y"
                                  {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_LESS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "menor que" << endl;
    }
#line 3092 "src/parser.tab.c"
    break;

  case 137: /* relacional: number TOKEN_OP_LESS_EQUALS number  */
#line 789 "originFiles/parser.y"
                                         {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_LESS_EQUALS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "menor o igual" << endl;
    }
#line 3101 "src/parser.tab.c"
    break;

  case 138: /* relacional: number TOKEN_OP_GREATER_EQUALS number  */
#line 793 "originFiles/parser.y"
                                            {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_GREATER_EQUALS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "mayor o igual" << endl;
    }
#line 3110 "src/parser.tab.c"
    break;

  case 139: /* relacional: number TOKEN_OP_GREATER idCallVarFun  */
#line 797 "originFiles/parser.y"
                                           {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_GREATER, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "mayor que (num > id)" << endl;
    }
#line 3119 "src/parser.tab.c"
    break;

  case 140: /* relacional: number TOKEN_OP_LESS idCallVarFun  */
#line 801 "originFiles/parser.y"
                                        {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_LESS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "menor que (num < id)" << endl;
    }
#line 3128 "src/parser.tab.c"
    break;

  case 141: /* relacional: number TOKEN_OP_LESS_EQUALS idCallVarFun  */
#line 805 "originFiles/parser.y"
                                               {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_LESS_EQUALS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "menor o igual (num <= id)" << endl;
    }
#line 3137 "src/parser.tab.c"
    break;

  case 142: /* relacional: number TOKEN_OP_GREATER_EQUALS idCallVarFun  */
#line 809 "originFiles/parser.y"
                                                  {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_GREATER_EQUALS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "mayor o igual (num >= id)" << endl;
    }
#line 3146 "src/parser.tab.c"
    break;

  case 143: /* relacional: idCallVarFun TOKEN_OP_GREATER number  */
#line 813 "originFiles/parser.y"
                                           {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_GREATER, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "mayor que (id > num)" << endl;
    }
#line 3155 "src/parser.tab.c"
    break;

  case 144: /* relacional: idCallVarFun TOKEN_OP_LESS number  */
#line 817 "originFiles/parser.y"
                                        {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_LESS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "menor que (id < num)" << endl;
    }
#line 3164 "src/parser.tab.c"
    break;

  case 145: /* relacional: idCallVarFun TOKEN_OP_LESS_EQUALS number  */
#line 821 "originFiles/parser.y"
                                               {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_LESS_EQUALS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "menor o igual (id <= num)" << endl;
    }
#line 3173 "src/parser.tab.c"
    break;

  case 146: /* relacional: idCallVarFun TOKEN_OP_GREATER_EQUALS number  */
#line 825 "originFiles/parser.y"
                                                  {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_GREATER_EQUALS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "mayor o igual (id >= num)" << endl;
    }
#line 3182 "src/parser.tab.c"
    break;

  case 147: /* relacional: idCallVarFun TOKEN_OP_GREATER idCallVarFun  */
#line 829 "originFiles/parser.y"
                                                 {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_GREATER, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "mayor que (id > id)" << endl;
    }
#line 3191 "src/parser.tab.c"
    break;

  case 148: /* relacional: idCallVarFun TOKEN_OP_LESS idCallVarFun  */
#line 833 "originFiles/parser.y"
                                              {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_LESS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "menor que (id < id)" << endl;
    }
#line 3200 "src/parser.tab.c"
    break;

  case 149: /* relacional: idCallVarFun TOKEN_OP_LESS_EQUALS idCallVarFun  */
#line 837 "originFiles/parser.y"
                                                     {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_LESS_EQUALS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "menor o igual (id <= id)" << endl;
    }
#line 3209 "src/parser.tab.c"
    break;

  case 150: /* relacional: idCallVarFun TOKEN_OP_GREATER_EQUALS idCallVarFun  */
#line 841 "originFiles/parser.y"
                                                        {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_GREATER_EQUALS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "mayor o igual (id >= id)" << endl;
    }
#line 3218 "src/parser.tab.c"
    break;

  case 151: /* caracteres: string  */
#line 848 "originFiles/parser.y"
           {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "constante string" << endl;
    }
#line 3227 "src/parser.tab.c"
    break;

  case 152: /* caracteres: character  */
#line 852 "originFiles/parser.y"
                {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "constante caracter" << endl;
    }
#line 3236 "src/parser.tab.c"
    break;

  case 153: /* concatenacion: concatenacion TOKEN_OP_PLUS number  */
#line 859 "originFiles/parser.y"
                                      {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_PLUS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "concatenacion: concat + elem" << endl;
    }
#line 3245 "src/parser.tab.c"
    break;

  case 154: /* concatenacion: concatenacion TOKEN_OP_PLUS booleano  */
#line 863 "originFiles/parser.y"
                                          {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_PLUS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "concatenacion: concat + elem" << endl;
    }
#line 3254 "src/parser.tab.c"
    break;

  case 155: /* concatenacion: concatenacion TOKEN_OP_PLUS caracteres  */
#line 867 "originFiles/parser.y"
                                            {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_PLUS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "concatenacion: concat + elem" << endl;
    }
#line 3263 "src/parser.tab.c"
    break;

  case 156: /* concatenacion: concatenacion TOKEN_OP_PLUS idCallVarFun  */
#line 871 "originFiles/parser.y"
                                              {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_PLUS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "concatenacion: concat + elem" << endl;
    }
#line 3272 "src/parser.tab.c"
    break;

  case 157: /* concatenacion: caracteres TOKEN_OP_PLUS number  */
#line 875 "originFiles/parser.y"
                                     {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_PLUS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "concatenacion: concat + elem" << endl;
    }
#line 3281 "src/parser.tab.c"
    break;

  case 158: /* concatenacion: caracteres TOKEN_OP_PLUS booleano  */
#line 879 "originFiles/parser.y"
                                       {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_PLUS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "concatenacion: concat + elem" << endl;
    }
#line 3290 "src/parser.tab.c"
    break;

  case 159: /* concatenacion: caracteres TOKEN_OP_PLUS idCallVarFun  */
#line 883 "originFiles/parser.y"
                                           {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_PLUS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "concatenacion: concat + elem" << endl;
    }
#line 3299 "src/parser.tab.c"
    break;

  case 160: /* concatenacion: caracteres TOKEN_OP_PLUS caracteres  */
#line 887 "originFiles/parser.y"
                                         {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_PLUS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "concatenacion: concat + elem" << endl;
    }
#line 3308 "src/parser.tab.c"
    break;

  case 161: /* concatenacion: number TOKEN_OP_PLUS concatenacion  */
#line 891 "originFiles/parser.y"
                                        {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_PLUS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "concatenacion: concat + elem" << endl;
    }
#line 3317 "src/parser.tab.c"
    break;

  case 162: /* concatenacion: booleano TOKEN_OP_PLUS concatenacion  */
#line 895 "originFiles/parser.y"
                                          {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_PLUS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "concatenacion: concat + elem" << endl;
    }
#line 3326 "src/parser.tab.c"
    break;

  case 163: /* concatenacion: idCallVarFun TOKEN_OP_PLUS concatenacion  */
#line 899 "originFiles/parser.y"
                                              {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_PLUS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "concatenacion: concat + elem" << endl;
    }
#line 3335 "src/parser.tab.c"
    break;

  case 164: /* concatenacion: caracteres TOKEN_OP_PLUS concatenacion  */
#line 903 "originFiles/parser.y"
                                            {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_PLUS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "concatenacion: concat + elem" << endl;
    }
#line 3344 "src/parser.tab.c"
    break;

  case 165: /* concatenacion: number TOKEN_OP_PLUS caracteres  */
#line 907 "originFiles/parser.y"
                                     {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_PLUS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "concatenacion: concat + elem" << endl;
    }
#line 3353 "src/parser.tab.c"
    break;

  case 166: /* concatenacion: booleano TOKEN_OP_PLUS caracteres  */
#line 911 "originFiles/parser.y"
                                       {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_PLUS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "concatenacion: concat + elem" << endl;
    }
#line 3362 "src/parser.tab.c"
    break;

  case 167: /* concatenacion: idCallVarFun TOKEN_OP_PLUS caracteres  */
#line 915 "originFiles/parser.y"
                                           {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_PLUS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "concatenacion: concat + elem" << endl;
    }
#line 3371 "src/parser.tab.c"
    break;

  case 168: /* character: TOKEN_CHAR  */
#line 922 "originFiles/parser.y"
               {
        (yyval.nodo) = createCharNode((yyvsp[0].valor_caracter));
        //cout << "caracter: " << $1 << endl;
    }
#line 3380 "src/parser.tab.c"
    break;

  case 169: /* string: TOKEN_STRING  */
#line 929 "originFiles/parser.y"
                 {
        (yyval.nodo) = createStringNode((yyvsp[0].valor_cadena));
        //cout << "string: " << $1 << endl; 
    }
#line 3389 "src/parser.tab.c"
    break;

  case 170: /* number: real  */
#line 936 "originFiles/parser.y"
         {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "constante real" << endl;
    }
#line 3398 "src/parser.tab.c"
    break;

  case 171: /* number: integer  */
#line 940 "originFiles/parser.y"
              {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "constante entera" << endl;
    }
#line 3407 "src/parser.tab.c"
    break;

  case 172: /* number: TOKEN_OP_MINUS number  */
#line 944 "originFiles/parser.y"
                                         {
        (yyval.nodo) = createUnaryNode(TOKEN_OP_MINUS, (yyvsp[0].nodo));
        //cout << "cambio de signo a un numero" << endl;
    }
#line 3416 "src/parser.tab.c"
    break;

  case 173: /* number: TOKEN_OP_MINUS idCallVarFun  */
#line 948 "originFiles/parser.y"
                                               {
        (yyval.nodo) = createUnaryNode(TOKEN_OP_MINUS, (yyvsp[0].nodo));
        //cout << "cambio de signo a un identificador" << endl;  
    }
#line 3425 "src/parser.tab.c"
    break;

  case 174: /* number: TOKEN_PAREN_OPEN number TOKEN_PAREN_CLOSE  */
#line 952 "originFiles/parser.y"
                                                {
        (yyval.nodo) = (yyvsp[-1].nodo);
        //cout << "numero entre parentesis" << endl;  
    }
#line 3434 "src/parser.tab.c"
    break;

  case 175: /* number: number TOKEN_OP_PLUS number  */
#line 956 "originFiles/parser.y"
                                  {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_PLUS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "suma entre numeros" << endl;  
    }
#line 3443 "src/parser.tab.c"
    break;

  case 176: /* number: number TOKEN_OP_MINUS number  */
#line 960 "originFiles/parser.y"
                                   {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_MINUS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "resta entre numeros" << endl;  
    }
#line 3452 "src/parser.tab.c"
    break;

  case 177: /* number: number TOKEN_OP_TIMES number  */
#line 964 "originFiles/parser.y"
                                   {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_TIMES, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "multiplicacion entre numeros" << endl;  
    }
#line 3461 "src/parser.tab.c"
    break;

  case 178: /* number: number TOKEN_OP_DIVIDE number  */
#line 968 "originFiles/parser.y"
                                    {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_DIVIDE, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "division entre numeros" << endl;  
    }
#line 3470 "src/parser.tab.c"
    break;

  case 179: /* number: number TOKEN_OP_RESIDUO number  */
#line 972 "originFiles/parser.y"
                                     {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_RESIDUO, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "modulo entre numeros" << endl;  
    }
#line 3479 "src/parser.tab.c"
    break;

  case 180: /* number: number TOKEN_OP_PLUS idCallVarFun  */
#line 976 "originFiles/parser.y"
                                        {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_PLUS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "suma numero + identificador" << endl;  
    }
#line 3488 "src/parser.tab.c"
    break;

  case 181: /* number: number TOKEN_OP_MINUS idCallVarFun  */
#line 980 "originFiles/parser.y"
                                         {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_MINUS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "resta numero - identificador" << endl;  
    }
#line 3497 "src/parser.tab.c"
    break;

  case 182: /* number: number TOKEN_OP_TIMES idCallVarFun  */
#line 984 "originFiles/parser.y"
                                         {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_TIMES, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "multiplicacion numero * identificador" << endl;  
    }
#line 3506 "src/parser.tab.c"
    break;

  case 183: /* number: number TOKEN_OP_DIVIDE idCallVarFun  */
#line 988 "originFiles/parser.y"
                                          {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_DIVIDE, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "division numero / identificador" << endl;  
    }
#line 3515 "src/parser.tab.c"
    break;

  case 184: /* number: number TOKEN_OP_RESIDUO idCallVarFun  */
#line 992 "originFiles/parser.y"
                                           {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_RESIDUO, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "modulo numero % identificador" << endl;  
    }
#line 3524 "src/parser.tab.c"
    break;

  case 185: /* number: idCallVarFun TOKEN_OP_PLUS number  */
#line 996 "originFiles/parser.y"
                                        {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_PLUS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "suma identificador + numero" << endl;  
    }
#line 3533 "src/parser.tab.c"
    break;

  case 186: /* number: idCallVarFun TOKEN_OP_MINUS number  */
#line 1000 "originFiles/parser.y"
                                         {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_MINUS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "resta identificador - numero" << endl;  
    }
#line 3542 "src/parser.tab.c"
    break;

  case 187: /* number: idCallVarFun TOKEN_OP_TIMES number  */
#line 1004 "originFiles/parser.y"
                                         {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_TIMES, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "multiplicacion identificador * numero" << endl;  
    }
#line 3551 "src/parser.tab.c"
    break;

  case 188: /* number: idCallVarFun TOKEN_OP_DIVIDE number  */
#line 1008 "originFiles/parser.y"
                                          {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_DIVIDE, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "division identificador / numero" << endl;  
    }
#line 3560 "src/parser.tab.c"
    break;

  case 189: /* number: idCallVarFun TOKEN_OP_RESIDUO number  */
#line 1012 "originFiles/parser.y"
                                           {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_RESIDUO, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "modulo identificador % numero" << endl;  
    }
#line 3569 "src/parser.tab.c"
    break;

  case 190: /* number: idCallVarFun TOKEN_OP_PLUS idCallVarFun  */
#line 1016 "originFiles/parser.y"
                                              {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_PLUS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "suma entre identificadores" << endl;  
    }
#line 3578 "src/parser.tab.c"
    break;

  case 191: /* number: idCallVarFun TOKEN_OP_MINUS idCallVarFun  */
#line 1020 "originFiles/parser.y"
                                               {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_MINUS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "resta entre identificadores" << endl;  
    }
#line 3587 "src/parser.tab.c"
    break;

  case 192: /* number: idCallVarFun TOKEN_OP_TIMES idCallVarFun  */
#line 1024 "originFiles/parser.y"
                                               {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_TIMES, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "multiplicacion entre identificadores" << endl;  
    }
#line 3596 "src/parser.tab.c"
    break;

  case 193: /* number: idCallVarFun TOKEN_OP_DIVIDE idCallVarFun  */
#line 1028 "originFiles/parser.y"
                                                {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_DIVIDE, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "division entre identificadores" << endl;  
    }
#line 3605 "src/parser.tab.c"
    break;

  case 194: /* number: idCallVarFun TOKEN_OP_RESIDUO idCallVarFun  */
#line 1032 "originFiles/parser.y"
                                                 {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_RESIDUO, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        //cout << "modulo entre identificadores" << endl;  
    }
#line 3614 "src/parser.tab.c"
    break;

  case 195: /* integer: TOKEN_INT  */
#line 1039 "originFiles/parser.y"
              {
        (yyval.nodo) = createIntNode((yyvsp[0].valor_entero));
        //cout << "entero: " << $1 << endl;         
    }
#line 3623 "src/parser.tab.c"
    break;

  case 196: /* real: TOKEN_REAL  */
#line 1046 "originFiles/parser.y"
               {
        (yyval.nodo) = createRealNode((yyvsp[0].valor_real));
        //cout << "real: " << $1 << endl;         
    }
#line 3632 "src/parser.tab.c"
    break;

  case 197: /* idCallVarFun: TOKEN_ID  */
#line 1053 "originFiles/parser.y"
             {
        (yyval.nodo) = createIdNode((yyvsp[0].valor_cadena));
        //cout << "identificador: " << $1 << endl;
    }
#line 3641 "src/parser.tab.c"
    break;

  case 198: /* idCallVarFun: func_call  */
#line 1057 "originFiles/parser.y"
                {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "llamada a funcion" << endl;
    }
#line 3650 "src/parser.tab.c"
    break;

  case 199: /* idCallVarFun: TOKEN_ID TOKEN_CORCH_OPEN expresion TOKEN_CORCH_CLOSE  */
#line 1061 "originFiles/parser.y"
                                                            {
        (yyval.nodo) = createArrayAccessNode((yyvsp[-3].valor_cadena), (yyvsp[-1].nodo));
    }
#line 3658 "src/parser.tab.c"
    break;

  case 200: /* func_call: TOKEN_ID parentesis_simple  */
#line 1067 "originFiles/parser.y"
                               {
        (yyval.nodo) = createFuncCallNode((yyvsp[-1].valor_cadena), NULL);
        //cout << "funcion sin parametros: " << $1 << endl; 
    }
#line 3667 "src/parser.tab.c"
    break;

  case 201: /* func_call: TOKEN_ID parentesis_group  */
#line 1071 "originFiles/parser.y"
                                {
        (yyval.nodo) = createFuncCallNode((yyvsp[-1].valor_cadena), (yyvsp[0].nodo));
        //cout << "funcion con parametros: " << $1 << endl; 
    }
#line 3676 "src/parser.tab.c"
    break;

  case 202: /* parentesis_group: TOKEN_PAREN_OPEN parentesis_list TOKEN_PAREN_CLOSE  */
#line 1078 "originFiles/parser.y"
                                                       {
        (yyval.nodo) = (yyvsp[-1].nodo);
        //cout << "grupo de parametros" << endl; 
    }
#line 3685 "src/parser.tab.c"
    break;

  case 203: /* parentesis_list: parentesis_list TOKEN_COMMA parSimple  */
#line 1085 "originFiles/parser.y"
                                          {
        addSibling((yyvsp[-2].nodo), (yyvsp[0].nodo));
        (yyval.nodo) = (yyvsp[-2].nodo);
        //cout << "nuevo parametro añadido" << endl; 
    }
#line 3695 "src/parser.tab.c"
    break;

  case 204: /* parentesis_list: parSimple  */
#line 1090 "originFiles/parser.y"
                {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "primer parametro" << endl; 
    }
#line 3704 "src/parser.tab.c"
    break;

  case 205: /* parSimple: expresion  */
#line 1097 "originFiles/parser.y"
              {
        (yyval.nodo) = (yyvsp[0].nodo);
        //cout << "parametro: identificador" << endl; 
    }
#line 3713 "src/parser.tab.c"
    break;


#line 3717 "src/parser.tab.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      {
        yypcontext_t yyctx
          = {yyssp, yytoken};
        char const *yymsgp = YY_("syntax error");
        int yysyntax_error_status;
        yysyntax_error_status = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
        if (yysyntax_error_status == 0)
          yymsgp = yymsg;
        else if (yysyntax_error_status == -1)
          {
            if (yymsg != yymsgbuf)
              YYSTACK_FREE (yymsg);
            yymsg = YY_CAST (char *,
                             YYSTACK_ALLOC (YY_CAST (YYSIZE_T, yymsg_alloc)));
            if (yymsg)
              {
                yysyntax_error_status
                  = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
                yymsgp = yymsg;
              }
            else
              {
                yymsg = yymsgbuf;
                yymsg_alloc = sizeof yymsgbuf;
                yysyntax_error_status = YYENOMEM;
              }
          }
        yyerror (yymsgp);
        if (yysyntax_error_status == YYENOMEM)
          YYNOMEM;
      }
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
  return yyresult;
}

#line 1103 "originFiles/parser.y"

int error_count = 0;
void yyerror(const char *s){
    error_count++;

    cerr << "Error linea " << line_number 
        << ", columna " << column_number 
        << ": " << s << endl;

    if (error_count >= 10) {
        cerr << "Demasiados errores, abortando analisis." << endl;
        exit(1);
    }
}
