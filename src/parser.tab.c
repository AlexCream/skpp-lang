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
#line 1 "parser.y"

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
extern ASTNode* createIfNode(ASTNode* cond, ASTNode* thenB, ASTNode* elseB);
extern ASTNode* createWhileNode(ASTNode* cond, ASTNode* body);
extern ASTNode* createDoWhileNode(ASTNode* cond, ASTNode* body);
extern ASTNode* createForNode(ASTNode* init, ASTNode* cond, ASTNode* step, ASTNode* body);
extern ASTNode* createFuncDeclNode(DataType returnType, char* name, ASTNode* params, ASTNode* body);
extern ASTNode* createFuncCallNode(char* name, ASTNode* args);
extern ASTNode* createStructNode(char* name, ASTNode* fields);
extern void addSibling(ASTNode* node, ASTNode* sibling);

#line 113 "parser.tab.c"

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
  YYSYMBOL_TOKEN_IO_IN = 4,                /* TOKEN_IO_IN  */
  YYSYMBOL_TOKEN_BREAK = 5,                /* TOKEN_BREAK  */
  YYSYMBOL_TOKEN_END = 6,                  /* TOKEN_END  */
  YYSYMBOL_TOKEN_START = 7,                /* TOKEN_START  */
  YYSYMBOL_TOKEN_COMMA = 8,                /* TOKEN_COMMA  */
  YYSYMBOL_TOKEN_DOT = 9,                  /* TOKEN_DOT  */
  YYSYMBOL_TOKEN_VAR = 10,                 /* TOKEN_VAR  */
  YYSYMBOL_TOKEN_TYPE_BOOL = 11,           /* TOKEN_TYPE_BOOL  */
  YYSYMBOL_TOKEN_TYPE_INT = 12,            /* TOKEN_TYPE_INT  */
  YYSYMBOL_TOKEN_TYPE_REAL = 13,           /* TOKEN_TYPE_REAL  */
  YYSYMBOL_TOKEN_TYPE_CHAR = 14,           /* TOKEN_TYPE_CHAR  */
  YYSYMBOL_TOKEN_TYPE_STRING = 15,         /* TOKEN_TYPE_STRING  */
  YYSYMBOL_TOKEN_STRUCT = 16,              /* TOKEN_STRUCT  */
  YYSYMBOL_TOKEN_FUNC = 17,                /* TOKEN_FUNC  */
  YYSYMBOL_TOKEN_FUNC_VOID = 18,           /* TOKEN_FUNC_VOID  */
  YYSYMBOL_TOKEN_FUNC_RETURN = 19,         /* TOKEN_FUNC_RETURN  */
  YYSYMBOL_TOKEN_CMP_IF = 20,              /* TOKEN_CMP_IF  */
  YYSYMBOL_TOKEN_CMP_ELSE = 21,            /* TOKEN_CMP_ELSE  */
  YYSYMBOL_TOKEN_CMP_SWITCH = 22,          /* TOKEN_CMP_SWITCH  */
  YYSYMBOL_TOKEN_CMP_CASE = 23,            /* TOKEN_CMP_CASE  */
  YYSYMBOL_TOKEN_CMP_DEFAULT = 24,         /* TOKEN_CMP_DEFAULT  */
  YYSYMBOL_TOKEN_REC_WHILE = 25,           /* TOKEN_REC_WHILE  */
  YYSYMBOL_TOKEN_REC_FOR = 26,             /* TOKEN_REC_FOR  */
  YYSYMBOL_TOKEN_REC_DO = 27,              /* TOKEN_REC_DO  */
  YYSYMBOL_TOKEN_PAREN_CLOSE = 28,         /* TOKEN_PAREN_CLOSE  */
  YYSYMBOL_TOKEN_PAREN_OPEN = 29,          /* TOKEN_PAREN_OPEN  */
  YYSYMBOL_TOKEN_CORCH_CLOSE = 30,         /* TOKEN_CORCH_CLOSE  */
  YYSYMBOL_TOKEN_CORCH_OPEN = 31,          /* TOKEN_CORCH_OPEN  */
  YYSYMBOL_TOKEN_LLAVE_CLOSE = 32,         /* TOKEN_LLAVE_CLOSE  */
  YYSYMBOL_TOKEN_LLAVE_OPEN = 33,          /* TOKEN_LLAVE_OPEN  */
  YYSYMBOL_TOKEN_TRUE = 34,                /* TOKEN_TRUE  */
  YYSYMBOL_TOKEN_FALSE = 35,               /* TOKEN_FALSE  */
  YYSYMBOL_TOKEN_REAL = 36,                /* TOKEN_REAL  */
  YYSYMBOL_TOKEN_INT = 37,                 /* TOKEN_INT  */
  YYSYMBOL_TOKEN_CHAR = 38,                /* TOKEN_CHAR  */
  YYSYMBOL_TOKEN_STRING = 39,              /* TOKEN_STRING  */
  YYSYMBOL_TOKEN_ID = 40,                  /* TOKEN_ID  */
  YYSYMBOL_TOKEN_OP_ASIGN = 41,            /* TOKEN_OP_ASIGN  */
  YYSYMBOL_TOKEN_OP_OR = 42,               /* TOKEN_OP_OR  */
  YYSYMBOL_TOKEN_OP_AND = 43,              /* TOKEN_OP_AND  */
  YYSYMBOL_TOKEN_OP_EQUALS = 44,           /* TOKEN_OP_EQUALS  */
  YYSYMBOL_TOKEN_OP_NOT_EQUALS = 45,       /* TOKEN_OP_NOT_EQUALS  */
  YYSYMBOL_TOKEN_OP_LESS_EQUALS = 46,      /* TOKEN_OP_LESS_EQUALS  */
  YYSYMBOL_TOKEN_OP_GREATER_EQUALS = 47,   /* TOKEN_OP_GREATER_EQUALS  */
  YYSYMBOL_TOKEN_OP_LESS = 48,             /* TOKEN_OP_LESS  */
  YYSYMBOL_TOKEN_OP_GREATER = 49,          /* TOKEN_OP_GREATER  */
  YYSYMBOL_TOKEN_OP_PLUS = 50,             /* TOKEN_OP_PLUS  */
  YYSYMBOL_TOKEN_OP_MINUS = 51,            /* TOKEN_OP_MINUS  */
  YYSYMBOL_TOKEN_OP_TIMES = 52,            /* TOKEN_OP_TIMES  */
  YYSYMBOL_TOKEN_OP_DIVIDE = 53,           /* TOKEN_OP_DIVIDE  */
  YYSYMBOL_TOKEN_OP_RESIDUO = 54,          /* TOKEN_OP_RESIDUO  */
  YYSYMBOL_TOKEN_OP_NOT = 55,              /* TOKEN_OP_NOT  */
  YYSYMBOL_UMINUS = 56,                    /* UMINUS  */
  YYSYMBOL_YYACCEPT = 57,                  /* $accept  */
  YYSYMBOL_programa = 58,                  /* programa  */
  YYSYMBOL_lista_declaraciones = 59,       /* lista_declaraciones  */
  YYSYMBOL_declaracion = 60,               /* declaracion  */
  YYSYMBOL_funcion_decl = 61,              /* funcion_decl  */
  YYSYMBOL_tipo = 62,                      /* tipo  */
  YYSYMBOL_lista_params = 63,              /* lista_params  */
  YYSYMBOL_var_decl = 64,                  /* var_decl  */
  YYSYMBOL_bloque = 65,                    /* bloque  */
  YYSYMBOL_lista_instrucciones = 66,       /* lista_instrucciones  */
  YYSYMBOL_instruccion = 67,               /* instruccion  */
  YYSYMBOL_sentencia_control = 68,         /* sentencia_control  */
  YYSYMBOL_cases = 69,                     /* cases  */
  YYSYMBOL_expresion = 70,                 /* expresion  */
  YYSYMBOL_lista_argumentos = 71           /* lista_argumentos  */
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
typedef yytype_uint8 yy_state_t;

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

#if !defined yyoverflow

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
#endif /* !defined yyoverflow */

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
#define YYFINAL  19
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   426

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  57
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  15
/* YYNRULES -- Number of rules.  */
#define YYNRULES  66
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  161

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   311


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
      55,    56
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   105,   105,   111,   115,   121,   125,   129,   137,   141,
     148,   149,   150,   151,   152,   153,   157,   163,   167,   171,
     175,   182,   188,   192,   196,   200,   204,   208,   213,   218,
     222,   230,   234,   240,   246,   252,   258,   264,   265,   268,
     272,   276,   280,   284,   288,   292,   296,   300,   304,   308,
     312,   316,   320,   324,   328,   332,   336,   340,   344,   348,
     352,   356,   360,   364,   371,   372,   373
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "TOKEN_IO_OUT",
  "TOKEN_IO_IN", "TOKEN_BREAK", "TOKEN_END", "TOKEN_START", "TOKEN_COMMA",
  "TOKEN_DOT", "TOKEN_VAR", "TOKEN_TYPE_BOOL", "TOKEN_TYPE_INT",
  "TOKEN_TYPE_REAL", "TOKEN_TYPE_CHAR", "TOKEN_TYPE_STRING",
  "TOKEN_STRUCT", "TOKEN_FUNC", "TOKEN_FUNC_VOID", "TOKEN_FUNC_RETURN",
  "TOKEN_CMP_IF", "TOKEN_CMP_ELSE", "TOKEN_CMP_SWITCH", "TOKEN_CMP_CASE",
  "TOKEN_CMP_DEFAULT", "TOKEN_REC_WHILE", "TOKEN_REC_FOR", "TOKEN_REC_DO",
  "TOKEN_PAREN_CLOSE", "TOKEN_PAREN_OPEN", "TOKEN_CORCH_CLOSE",
  "TOKEN_CORCH_OPEN", "TOKEN_LLAVE_CLOSE", "TOKEN_LLAVE_OPEN",
  "TOKEN_TRUE", "TOKEN_FALSE", "TOKEN_REAL", "TOKEN_INT", "TOKEN_CHAR",
  "TOKEN_STRING", "TOKEN_ID", "TOKEN_OP_ASIGN", "TOKEN_OP_OR",
  "TOKEN_OP_AND", "TOKEN_OP_EQUALS", "TOKEN_OP_NOT_EQUALS",
  "TOKEN_OP_LESS_EQUALS", "TOKEN_OP_GREATER_EQUALS", "TOKEN_OP_LESS",
  "TOKEN_OP_GREATER", "TOKEN_OP_PLUS", "TOKEN_OP_MINUS", "TOKEN_OP_TIMES",
  "TOKEN_OP_DIVIDE", "TOKEN_OP_RESIDUO", "TOKEN_OP_NOT", "UMINUS",
  "$accept", "programa", "lista_declaraciones", "declaracion",
  "funcion_decl", "tipo", "lista_params", "var_decl", "bloque",
  "lista_instrucciones", "instruccion", "sentencia_control", "cases",
  "expresion", "lista_argumentos", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-141)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-39)

#define yytable_value_is_error(Yyn) \
  ((Yyn) == YYTABLE_NINF)

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
      46,    63,   -37,   195,    18,    46,  -141,  -141,    19,  -141,
    -141,  -141,  -141,  -141,  -141,   -20,     9,    28,    25,  -141,
    -141,  -141,    31,    46,    63,    30,   358,    50,    39,    -7,
      63,   358,  -141,  -141,  -141,  -141,  -141,  -141,   -25,   358,
     358,   372,    77,  -141,    63,    51,    11,   239,   358,   358,
    -141,  -141,   358,   358,   358,   358,   358,   358,   358,   358,
     358,   358,   358,   358,   358,  -141,    49,  -141,  -141,    51,
    -141,   372,    33,   372,   225,   264,   304,   304,   353,   353,
     353,   353,    43,    43,  -141,  -141,  -141,  -141,    88,  -141,
     358,  -141,    57,    61,    93,   358,    71,    72,    73,    75,
      51,  -141,   103,  -141,  -141,     1,   372,   358,    76,  -141,
     179,   358,    79,   358,   358,    86,  -141,  -141,   252,    84,
    -141,   279,   104,   292,   199,    92,   127,   128,    51,   102,
      51,   358,   358,  -141,  -141,   116,   -13,  -141,   212,   319,
      51,    98,   133,   109,   358,   136,  -141,   137,  -141,  -141,
     332,  -141,  -141,   126,    51,   164,   141,  -141,   143,   118,
     122
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,     0,     0,     0,     2,     4,     5,     0,    12,
      10,    11,    13,    14,    15,     0,     0,    15,     0,     1,
       3,     6,    20,     0,    18,     0,     0,     0,     0,     0,
      18,     0,    39,    40,    42,    41,    43,    44,    45,     0,
       0,    19,     0,    17,     0,     0,     0,     0,    66,     0,
      61,    60,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     7,     0,    23,     9,     0,
      62,    65,     0,    59,    58,    57,    51,    52,    53,    54,
      55,    56,    46,    47,    48,    49,    50,    16,     0,     8,
       0,    63,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    21,     0,    22,    26,     0,    64,     0,     0,    30,
       0,     0,     0,     0,     0,     0,    25,    24,     0,     0,
      29,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    27,    28,    31,     0,    33,     0,     0,
       0,     0,     0,     0,     0,     0,    32,     0,    23,    36,
       0,    34,    23,     0,     0,     0,     0,    35,     0,    30,
      30
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -141,  -141,   134,    -3,  -141,    14,   129,   -82,   -60,  -140,
    -141,  -141,  -141,   -26,  -141
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     4,     5,     6,     7,    28,    29,     8,    68,    88,
     103,   104,   143,   105,    72
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      41,    44,    20,    16,    48,    47,   102,   117,   153,    89,
     141,   142,   155,    50,    51,    15,    49,    18,    19,    44,
      22,    45,    71,    73,    20,    21,    74,    75,    76,    77,
      78,    79,    80,    81,    82,    83,    84,    85,    86,    69,
     115,    90,    23,    52,    53,    54,    55,    56,    57,    58,
      59,    60,    61,    62,    63,    64,     1,    24,    66,    30,
       1,    91,     2,     3,   106,    25,     2,     3,   135,   110,
     137,   102,    26,   102,     9,    10,    11,    12,    13,    43,
     146,   118,    42,    65,    67,   121,   107,   123,   124,    87,
     108,    92,    93,    94,   157,    62,    63,    64,     1,   109,
     111,   112,   113,    14,   114,   138,   139,    95,    96,   116,
      97,   125,   127,    98,    99,   100,   119,    31,   150,   122,
     101,   132,    32,    33,    34,    35,    36,    37,    38,    92,
      93,   156,   129,   133,   134,   136,     1,   140,   147,    39,
     148,   149,   151,    40,   152,    95,    96,   159,    97,   160,
     -38,    98,    99,   100,   -37,    31,     0,    27,     0,    46,
      32,    33,    34,    35,    36,    37,    38,    92,    93,   158,
       0,     0,     0,     0,     1,     0,     0,    39,     0,     0,
       0,    40,     0,    95,    96,   120,    97,     0,     0,    98,
      99,   100,     0,    31,     0,     0,     0,     0,    32,    33,
      34,    35,    36,    37,    38,   131,     9,    10,    11,    12,
      13,     0,     0,     0,     0,    39,     0,     0,   144,    40,
       0,    52,    53,    54,    55,    56,    57,    58,    59,    60,
      61,    62,    63,    64,     0,    17,     0,     0,     0,     0,
       0,    52,    53,    54,    55,    56,    57,    58,    59,    60,
      61,    62,    63,    64,    52,    53,    54,    55,    56,    57,
      58,    59,    60,    61,    62,    63,    64,    70,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
     126,    52,    53,    54,    55,    56,    57,    58,    59,    60,
      61,    62,    63,    64,    52,    53,    54,    55,    56,    57,
      58,    59,    60,    61,    62,    63,    64,   128,    54,    55,
      56,    57,    58,    59,    60,    61,    62,    63,    64,     0,
     130,    52,    53,    54,    55,    56,    57,    58,    59,    60,
      61,    62,    63,    64,    52,    53,    54,    55,    56,    57,
      58,    59,    60,    61,    62,    63,    64,   145,   -39,   -39,
      56,    57,    58,    59,    60,    61,    62,    63,    64,     0,
     154,    52,    53,    54,    55,    56,    57,    58,    59,    60,
      61,    62,    63,    64,    52,    53,    54,    55,    56,    57,
      58,    59,    60,    61,    62,    63,    64,    31,     0,     0,
       0,     0,    32,    33,    34,    35,    36,    37,    38,   -39,
     -39,   -39,   -39,    60,    61,    62,    63,    64,     0,    39,
       0,     0,     0,    40,    52,    53,    54,    55,    56,    57,
      58,    59,    60,    61,    62,    63,    64
};

static const yytype_int16 yycheck[] =
{
      26,     8,     5,    40,    29,    31,    88,     6,   148,    69,
      23,    24,   152,    39,    40,     1,    41,     3,     0,     8,
      40,    28,    48,    49,    27,     6,    52,    53,    54,    55,
      56,    57,    58,    59,    60,    61,    62,    63,    64,    28,
     100,     8,    33,    42,    43,    44,    45,    46,    47,    48,
      49,    50,    51,    52,    53,    54,    10,    29,    44,    29,
      10,    28,    16,    17,    90,    40,    16,    17,   128,    95,
     130,   153,    41,   155,    11,    12,    13,    14,    15,    40,
     140,   107,    32,     6,    33,   111,    29,   113,   114,    40,
      29,     3,     4,     5,   154,    52,    53,    54,    10,     6,
      29,    29,    29,    40,    29,   131,   132,    19,    20,     6,
      22,    25,    28,    25,    26,    27,    40,    29,   144,    40,
      32,    29,    34,    35,    36,    37,    38,    39,    40,     3,
       4,     5,    28,     6,     6,    33,    10,    21,    40,    51,
       7,    32,     6,    55,     7,    19,    20,     6,    22,     6,
      32,    25,    26,    27,    32,    29,    -1,    23,    -1,    30,
      34,    35,    36,    37,    38,    39,    40,     3,     4,     5,
      -1,    -1,    -1,    -1,    10,    -1,    -1,    51,    -1,    -1,
      -1,    55,    -1,    19,    20,     6,    22,    -1,    -1,    25,
      26,    27,    -1,    29,    -1,    -1,    -1,    -1,    34,    35,
      36,    37,    38,    39,    40,     6,    11,    12,    13,    14,
      15,    -1,    -1,    -1,    -1,    51,    -1,    -1,     6,    55,
      -1,    42,    43,    44,    45,    46,    47,    48,    49,    50,
      51,    52,    53,    54,    -1,    40,    -1,    -1,    -1,    -1,
      -1,    42,    43,    44,    45,    46,    47,    48,    49,    50,
      51,    52,    53,    54,    42,    43,    44,    45,    46,    47,
      48,    49,    50,    51,    52,    53,    54,    28,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      28,    42,    43,    44,    45,    46,    47,    48,    49,    50,
      51,    52,    53,    54,    42,    43,    44,    45,    46,    47,
      48,    49,    50,    51,    52,    53,    54,    28,    44,    45,
      46,    47,    48,    49,    50,    51,    52,    53,    54,    -1,
      28,    42,    43,    44,    45,    46,    47,    48,    49,    50,
      51,    52,    53,    54,    42,    43,    44,    45,    46,    47,
      48,    49,    50,    51,    52,    53,    54,    28,    44,    45,
      46,    47,    48,    49,    50,    51,    52,    53,    54,    -1,
      28,    42,    43,    44,    45,    46,    47,    48,    49,    50,
      51,    52,    53,    54,    42,    43,    44,    45,    46,    47,
      48,    49,    50,    51,    52,    53,    54,    29,    -1,    -1,
      -1,    -1,    34,    35,    36,    37,    38,    39,    40,    46,
      47,    48,    49,    50,    51,    52,    53,    54,    -1,    51,
      -1,    -1,    -1,    55,    42,    43,    44,    45,    46,    47,
      48,    49,    50,    51,    52,    53,    54
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    10,    16,    17,    58,    59,    60,    61,    64,    11,
      12,    13,    14,    15,    40,    62,    40,    40,    62,     0,
      60,     6,    40,    33,    29,    40,    41,    59,    62,    63,
      29,    29,    34,    35,    36,    37,    38,    39,    40,    51,
      55,    70,    32,    40,     8,    28,    63,    70,    29,    41,
      70,    70,    42,    43,    44,    45,    46,    47,    48,    49,
      50,    51,    52,    53,    54,     6,    62,    33,    65,    28,
      28,    70,    71,    70,    70,    70,    70,    70,    70,    70,
      70,    70,    70,    70,    70,    70,    70,    40,    66,    65,
       8,    28,     3,     4,     5,    19,    20,    22,    25,    26,
      27,    32,    64,    67,    68,    70,    70,    29,    29,     6,
      70,    29,    29,    29,    29,    65,     6,     6,    70,    40,
       6,    70,    40,    70,    70,    25,    28,    28,    28,    28,
      28,     6,    29,     6,     6,    65,    33,    65,    70,    70,
      21,    23,    24,    69,     6,    28,    65,    40,     7,    32,
      70,     6,     7,    66,    28,    66,     5,    65,     5,     6,
       6
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    57,    58,    59,    59,    60,    60,    60,    61,    61,
      62,    62,    62,    62,    62,    62,    63,    63,    63,    64,
      64,    65,    66,    66,    67,    67,    67,    67,    67,    67,
      67,    68,    68,    68,    68,    68,    68,    69,    69,    70,
      70,    70,    70,    70,    70,    70,    70,    70,    70,    70,
      70,    70,    70,    70,    70,    70,    70,    70,    70,    70,
      70,    70,    70,    70,    71,    71,    71
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     2,     1,     1,     2,     6,     7,     6,
       1,     1,     1,     1,     1,     1,     4,     2,     0,     5,
       3,     3,     2,     0,     2,     2,     1,     5,     5,     3,
       2,     5,     7,     5,     7,     9,     7,     6,     5,     1,
       1,     1,     1,     1,     1,     1,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       2,     2,     3,     4,     3,     1,     0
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
  case 2: /* programa: lista_declaraciones  */
#line 105 "parser.y"
                        { 
        std::cout << "Programa" << std::endl; 
    }
#line 1334 "parser.tab.c"
    break;

  case 3: /* lista_declaraciones: lista_declaraciones declaracion  */
#line 111 "parser.y"
                                    { 
        addSibling((yyvsp[-1].nodo), (yyvsp[0].nodo)); 
        (yyval.nodo) = (yyvsp[-1].nodo);
    }
#line 1343 "parser.tab.c"
    break;

  case 4: /* lista_declaraciones: declaracion  */
#line 115 "parser.y"
                  { 
        (yyval.nodo) = (yyvsp[0].nodo); 
    }
#line 1351 "parser.tab.c"
    break;

  case 5: /* declaracion: funcion_decl  */
#line 121 "parser.y"
                 {
        (yyval.nodo) = (yyvsp[0].nodo);
        std::cout << "declaracion funcion"<< std::endl;
    }
#line 1360 "parser.tab.c"
    break;

  case 6: /* declaracion: var_decl TOKEN_END  */
#line 125 "parser.y"
                         {
        (yyval.nodo) = (yyvsp[-1].nodo); 
        std::cout << "declaracion variable"<< std::endl;
    }
#line 1369 "parser.tab.c"
    break;

  case 7: /* declaracion: TOKEN_STRUCT TOKEN_ID TOKEN_LLAVE_OPEN lista_declaraciones TOKEN_LLAVE_CLOSE TOKEN_END  */
#line 129 "parser.y"
                                                                                             {
        (yyval.nodo) = createStructNode((yyvsp[-4].valor_cadena), (yyvsp[-2].nodo));
        std::cout << "declaracion struct"<< std::endl;
    }
#line 1378 "parser.tab.c"
    break;

  case 8: /* funcion_decl: TOKEN_FUNC tipo TOKEN_ID TOKEN_PAREN_OPEN lista_params TOKEN_PAREN_CLOSE bloque  */
#line 137 "parser.y"
                                                                                    {
        (yyval.nodo) = createFuncDeclNode((yyvsp[-5].tipo_dato), (yyvsp[-4].valor_cadena), (yyvsp[-2].nodo), (yyvsp[0].nodo));
        std::cout << "funcion " << (yyvsp[-4].valor_cadena) << " con retorno " << (yyvsp[-5].tipo_dato) << std::endl;
    }
#line 1387 "parser.tab.c"
    break;

  case 9: /* funcion_decl: TOKEN_FUNC TOKEN_ID TOKEN_PAREN_OPEN lista_params TOKEN_PAREN_CLOSE bloque  */
#line 141 "parser.y"
                                                                                {
        (yyval.nodo) = createFuncDeclNode(TYPE_VOID, (yyvsp[-4].valor_cadena), (yyvsp[-2].nodo), (yyvsp[0].nodo));
        std::cout << "funcion sin retorno " << (yyvsp[-4].valor_cadena) << std::endl;
    }
#line 1396 "parser.tab.c"
    break;

  case 10: /* tipo: TOKEN_TYPE_INT  */
#line 148 "parser.y"
                      { (yyval.tipo_dato) = TYPE_INT; std::cout << "tipo entero " << std::endl;}
#line 1402 "parser.tab.c"
    break;

  case 11: /* tipo: TOKEN_TYPE_REAL  */
#line 149 "parser.y"
                        { (yyval.tipo_dato) = TYPE_REAL; std::cout << "tipo real " << std::endl;}
#line 1408 "parser.tab.c"
    break;

  case 12: /* tipo: TOKEN_TYPE_BOOL  */
#line 150 "parser.y"
                        { (yyval.tipo_dato) = TYPE_BOOL; std::cout << "tipo booleano " << std::endl;}
#line 1414 "parser.tab.c"
    break;

  case 13: /* tipo: TOKEN_TYPE_CHAR  */
#line 151 "parser.y"
                        { (yyval.tipo_dato) = TYPE_CHAR; std::cout << "tipo caracter " << std::endl;}
#line 1420 "parser.tab.c"
    break;

  case 14: /* tipo: TOKEN_TYPE_STRING  */
#line 152 "parser.y"
                        { (yyval.tipo_dato) = TYPE_STRING; std::cout << "tipo string " << std::endl;}
#line 1426 "parser.tab.c"
    break;

  case 15: /* tipo: TOKEN_ID  */
#line 153 "parser.y"
                        { (yyval.tipo_dato) = TYPE_CUSTOM; std::cout << "tipo custom " << (yyvsp[0].valor_cadena) << std::endl;}
#line 1432 "parser.tab.c"
    break;

  case 16: /* lista_params: lista_params TOKEN_COMMA tipo TOKEN_ID  */
#line 157 "parser.y"
                                           {
        ASTNode* nuevoParam = createVarDeclNode((yyvsp[-1].tipo_dato), (yyvsp[0].valor_cadena), NULL);
        addSibling((yyvsp[-3].nodo), nuevoParam);
        (yyval.nodo) = (yyvsp[-3].nodo);
        std::cout << ",parametro " << (yyvsp[0].valor_cadena);
    }
#line 1443 "parser.tab.c"
    break;

  case 17: /* lista_params: tipo TOKEN_ID  */
#line 163 "parser.y"
                    {
        (yyval.nodo) = createVarDeclNode((yyvsp[-1].tipo_dato), (yyvsp[0].valor_cadena), NULL);
        std::cout << "parametro " << (yyvsp[0].valor_cadena);
    }
#line 1452 "parser.tab.c"
    break;

  case 18: /* lista_params: %empty  */
#line 167 "parser.y"
                  { (yyval.nodo) = NULL; }
#line 1458 "parser.tab.c"
    break;

  case 19: /* var_decl: TOKEN_VAR tipo TOKEN_ID TOKEN_OP_ASIGN expresion  */
#line 171 "parser.y"
                                                     {
        (yyval.nodo) = createVarDeclNode((yyvsp[-3].tipo_dato), (yyvsp[-2].valor_cadena), (yyvsp[0].nodo));
        std::cout << "variable " << (yyvsp[-2].valor_cadena) << " inicializada con valor ";
    }
#line 1467 "parser.tab.c"
    break;

  case 20: /* var_decl: TOKEN_VAR tipo TOKEN_ID  */
#line 175 "parser.y"
                              {
        (yyval.nodo) = createVarDeclNode((yyvsp[-1].tipo_dato), (yyvsp[0].valor_cadena), NULL);
        std::cout << "variable " << (yyvsp[0].valor_cadena) << " sin inicializar " << std::endl;
    }
#line 1476 "parser.tab.c"
    break;

  case 21: /* bloque: TOKEN_LLAVE_OPEN lista_instrucciones TOKEN_LLAVE_CLOSE  */
#line 182 "parser.y"
                                                           {
        (yyval.nodo) = (yyvsp[-1].nodo);
    }
#line 1484 "parser.tab.c"
    break;

  case 22: /* lista_instrucciones: lista_instrucciones instruccion  */
#line 188 "parser.y"
                                    {
        addSibling((yyvsp[-1].nodo), (yyvsp[0].nodo));
        (yyval.nodo) = (yyvsp[-1].nodo);
    }
#line 1493 "parser.tab.c"
    break;

  case 23: /* lista_instrucciones: %empty  */
#line 192 "parser.y"
                  { (yyval.nodo) = NULL; }
#line 1499 "parser.tab.c"
    break;

  case 24: /* instruccion: expresion TOKEN_END  */
#line 196 "parser.y"
                        { 
        /* Asignación o llamada a función: x = 5; */
        (yyval.nodo) = (yyvsp[-1].nodo); 
    }
#line 1508 "parser.tab.c"
    break;

  case 25: /* instruccion: var_decl TOKEN_END  */
#line 200 "parser.y"
                         { 
        /* Declaración local: var int x; */
        (yyval.nodo) = (yyvsp[-1].nodo); 
    }
#line 1517 "parser.tab.c"
    break;

  case 26: /* instruccion: sentencia_control  */
#line 204 "parser.y"
                        { 
        /* If, While, For: ya vienen creados como nodo */
        (yyval.nodo) = (yyvsp[0].nodo); 
    }
#line 1526 "parser.tab.c"
    break;

  case 27: /* instruccion: TOKEN_IO_OUT TOKEN_PAREN_OPEN expresion TOKEN_PAREN_CLOSE TOKEN_END  */
#line 208 "parser.y"
                                                                          {
        /* Salida: print(expresion); */
        /* Usamos un nodo unario porque tiene 1 hijo (la expresión) */
        (yyval.nodo) = createUnaryNode(NODE_IO_OUT, (yyvsp[-2].nodo)); 
    }
#line 1536 "parser.tab.c"
    break;

  case 28: /* instruccion: TOKEN_IO_IN TOKEN_PAREN_OPEN TOKEN_ID TOKEN_PAREN_CLOSE TOKEN_END  */
#line 213 "parser.y"
                                                                        {
        /* Entrada: read(variable); */
        /* Usamos una función específica para guardar el nombre de la variable */
        (yyval.nodo) = createReadNode((yyvsp[-2].valor_cadena)); 
    }
#line 1546 "parser.tab.c"
    break;

  case 29: /* instruccion: TOKEN_FUNC_RETURN expresion TOKEN_END  */
#line 218 "parser.y"
                                            {
        /* Retorno con valor: return x + 1; */
        (yyval.nodo) = createReturnNode((yyvsp[-1].nodo)); 
    }
#line 1555 "parser.tab.c"
    break;

  case 30: /* instruccion: TOKEN_BREAK TOKEN_END  */
#line 222 "parser.y"
                            {
        /* Break; no tiene hijos */
        (yyval.nodo) = createNode(NODE_BREAK);
    }
#line 1564 "parser.tab.c"
    break;

  case 31: /* sentencia_control: TOKEN_CMP_IF TOKEN_PAREN_OPEN expresion TOKEN_PAREN_CLOSE bloque  */
#line 230 "parser.y"
                                                                     {
        (yyval.nodo) = createIfNode((yyvsp[-2].nodo), (yyvsp[0].nodo), NULL);
        std::cout << "if " <<  std::endl;
    }
#line 1573 "parser.tab.c"
    break;

  case 32: /* sentencia_control: TOKEN_CMP_IF TOKEN_PAREN_OPEN expresion TOKEN_PAREN_CLOSE bloque TOKEN_CMP_ELSE bloque  */
#line 234 "parser.y"
                                                                                             {
        (yyval.nodo) = createIfNode((yyvsp[-4].nodo), (yyvsp[-2].nodo), (yyvsp[0].nodo));
        std::cout << "if else " <<  std::endl;
    }
#line 1582 "parser.tab.c"
    break;

  case 33: /* sentencia_control: TOKEN_REC_WHILE TOKEN_PAREN_OPEN expresion TOKEN_PAREN_CLOSE bloque  */
#line 240 "parser.y"
                                                                          {
        (yyval.nodo) = createWhileNode((yyvsp[-2].nodo), (yyvsp[0].nodo));
        std::cout << "while " <<  std::endl;
    }
#line 1591 "parser.tab.c"
    break;

  case 34: /* sentencia_control: TOKEN_REC_DO bloque TOKEN_REC_WHILE TOKEN_PAREN_OPEN expresion TOKEN_PAREN_CLOSE TOKEN_END  */
#line 246 "parser.y"
                                                                                                {
        (yyval.nodo) = createDoWhileNode((yyvsp[-2].nodo), (yyvsp[-5].nodo));
        std::cout << "do while " <<  std::endl;
    }
#line 1600 "parser.tab.c"
    break;

  case 35: /* sentencia_control: TOKEN_REC_FOR TOKEN_PAREN_OPEN expresion TOKEN_END expresion TOKEN_END expresion TOKEN_PAREN_CLOSE bloque  */
#line 252 "parser.y"
                                                                                                                {
        (yyval.nodo) = createForNode((yyvsp[-6].nodo), (yyvsp[-4].nodo), (yyvsp[-2].nodo), (yyvsp[0].nodo));
        std::cout << "for " <<  std::endl;
    }
#line 1609 "parser.tab.c"
    break;

  case 36: /* sentencia_control: TOKEN_CMP_SWITCH TOKEN_PAREN_OPEN TOKEN_ID TOKEN_PAREN_CLOSE TOKEN_LLAVE_OPEN cases TOKEN_LLAVE_CLOSE  */
#line 258 "parser.y"
                                                                                                            {
        std::cout << "switch " <<  std::endl;
    }
#line 1617 "parser.tab.c"
    break;

  case 37: /* cases: TOKEN_CMP_CASE TOKEN_ID TOKEN_START lista_instrucciones TOKEN_BREAK TOKEN_END  */
#line 264 "parser.y"
                                                                                  {;}
#line 1623 "parser.tab.c"
    break;

  case 38: /* cases: TOKEN_CMP_DEFAULT TOKEN_START lista_instrucciones TOKEN_BREAK TOKEN_END  */
#line 265 "parser.y"
                                                                              {;}
#line 1629 "parser.tab.c"
    break;

  case 39: /* expresion: TOKEN_TRUE  */
#line 268 "parser.y"
               { 
        (yyval.nodo) = createBoolNode(true);
        std::cout << "true ";
    }
#line 1638 "parser.tab.c"
    break;

  case 40: /* expresion: TOKEN_FALSE  */
#line 272 "parser.y"
                  { 
        (yyval.nodo) = createBoolNode(false); 
        std::cout << "false ";
    }
#line 1647 "parser.tab.c"
    break;

  case 41: /* expresion: TOKEN_INT  */
#line 276 "parser.y"
                { 
        (yyval.nodo) = createIntNode((yyvsp[0].valor_entero));
        std::cout << (yyvsp[0].valor_entero) << " ";
    }
#line 1656 "parser.tab.c"
    break;

  case 42: /* expresion: TOKEN_REAL  */
#line 280 "parser.y"
                 {
        (yyval.nodo) = createRealNode((yyvsp[0].valor_real));
        std::cout << (yyvsp[0].valor_real) << " ";
    }
#line 1665 "parser.tab.c"
    break;

  case 43: /* expresion: TOKEN_CHAR  */
#line 284 "parser.y"
                 { 
        (yyval.nodo) = createCharNode((yyvsp[0].valor_caracter)); 
        std::cout << (yyvsp[0].valor_caracter) << " ";
    }
#line 1674 "parser.tab.c"
    break;

  case 44: /* expresion: TOKEN_STRING  */
#line 288 "parser.y"
                   { 
        (yyval.nodo) = createStringNode((yyvsp[0].valor_cadena)); 
        std::cout << (yyvsp[0].valor_cadena) << " ";
    }
#line 1683 "parser.tab.c"
    break;

  case 45: /* expresion: TOKEN_ID  */
#line 292 "parser.y"
               { 
        (yyval.nodo) = createIdNode((yyvsp[0].valor_cadena)); 
        std::cout << (yyvsp[0].valor_cadena) << " ";
    }
#line 1692 "parser.tab.c"
    break;

  case 46: /* expresion: expresion TOKEN_OP_PLUS expresion  */
#line 296 "parser.y"
                                        {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_PLUS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        std::cout << "suma ";
    }
#line 1701 "parser.tab.c"
    break;

  case 47: /* expresion: expresion TOKEN_OP_MINUS expresion  */
#line 300 "parser.y"
                                         {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_MINUS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        std::cout << "resta ";
    }
#line 1710 "parser.tab.c"
    break;

  case 48: /* expresion: expresion TOKEN_OP_TIMES expresion  */
#line 304 "parser.y"
                                         {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_TIMES, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        std::cout << "multiplicacion ";
    }
#line 1719 "parser.tab.c"
    break;

  case 49: /* expresion: expresion TOKEN_OP_DIVIDE expresion  */
#line 308 "parser.y"
                                          {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_DIVIDE, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        std::cout << "division ";
    }
#line 1728 "parser.tab.c"
    break;

  case 50: /* expresion: expresion TOKEN_OP_RESIDUO expresion  */
#line 312 "parser.y"
                                           {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_RESIDUO, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        std::cout << "modulo ";
    }
#line 1737 "parser.tab.c"
    break;

  case 51: /* expresion: expresion TOKEN_OP_EQUALS expresion  */
#line 316 "parser.y"
                                          {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_EQUALS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        std::cout << "igual a ";
    }
#line 1746 "parser.tab.c"
    break;

  case 52: /* expresion: expresion TOKEN_OP_NOT_EQUALS expresion  */
#line 320 "parser.y"
                                              {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_NOT_EQUALS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        std::cout << "diferente de ";
    }
#line 1755 "parser.tab.c"
    break;

  case 53: /* expresion: expresion TOKEN_OP_LESS_EQUALS expresion  */
#line 324 "parser.y"
                                               {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_LESS_EQUALS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        std::cout << "menor o igual a ";
    }
#line 1764 "parser.tab.c"
    break;

  case 54: /* expresion: expresion TOKEN_OP_GREATER_EQUALS expresion  */
#line 328 "parser.y"
                                                  {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_GREATER_EQUALS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        std::cout << "mayor o igual a ";
    }
#line 1773 "parser.tab.c"
    break;

  case 55: /* expresion: expresion TOKEN_OP_LESS expresion  */
#line 332 "parser.y"
                                        {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_LESS, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        std::cout << "menor que ";
    }
#line 1782 "parser.tab.c"
    break;

  case 56: /* expresion: expresion TOKEN_OP_GREATER expresion  */
#line 336 "parser.y"
                                           {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_GREATER, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        std::cout << "mayor que ";
    }
#line 1791 "parser.tab.c"
    break;

  case 57: /* expresion: expresion TOKEN_OP_AND expresion  */
#line 340 "parser.y"
                                       {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_AND, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        std::cout << "y ";
    }
#line 1800 "parser.tab.c"
    break;

  case 58: /* expresion: expresion TOKEN_OP_OR expresion  */
#line 344 "parser.y"
                                      {
        (yyval.nodo) = createBinaryNode(TOKEN_OP_OR, (yyvsp[-2].nodo), (yyvsp[0].nodo));
        std::cout << "o ";
    }
#line 1809 "parser.tab.c"
    break;

  case 59: /* expresion: TOKEN_ID TOKEN_OP_ASIGN expresion  */
#line 348 "parser.y"
                                        {
        (yyval.nodo) = createAssignNode((yyvsp[-2].valor_cadena), (yyvsp[0].nodo));
        std::cout << (yyvsp[-2].valor_cadena) << " asignacion ";
    }
#line 1818 "parser.tab.c"
    break;

  case 60: /* expresion: TOKEN_OP_NOT expresion  */
#line 352 "parser.y"
                             {
        (yyval.nodo) = createUnaryNode(TOKEN_OP_NOT, (yyvsp[0].nodo));
        std::cout << "negacion ";
    }
#line 1827 "parser.tab.c"
    break;

  case 61: /* expresion: TOKEN_OP_MINUS expresion  */
#line 356 "parser.y"
                                            {
        (yyval.nodo) = createUnaryNode(TOKEN_OP_MINUS, (yyvsp[0].nodo));
        std::cout << "negativo ";
    }
#line 1836 "parser.tab.c"
    break;

  case 62: /* expresion: TOKEN_PAREN_OPEN expresion TOKEN_PAREN_CLOSE  */
#line 360 "parser.y"
                                                   {
        (yyval.nodo) = (yyvsp[-1].nodo);
        std::cout << "parentesis ";
    }
#line 1845 "parser.tab.c"
    break;

  case 63: /* expresion: TOKEN_ID TOKEN_PAREN_OPEN lista_argumentos TOKEN_PAREN_CLOSE  */
#line 364 "parser.y"
                                                                   {
        (yyval.nodo) = createFuncCallNode((yyvsp[-3].valor_cadena), (yyvsp[-1].nodo)); 
        std::cout << "llamada a funcion " << (yyvsp[-3].valor_cadena);
    }
#line 1854 "parser.tab.c"
    break;

  case 66: /* lista_argumentos: %empty  */
#line 373 "parser.y"
                  { (yyval.nodo) = NULL; }
#line 1860 "parser.tab.c"
    break;


#line 1864 "parser.tab.c"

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
      yyerror (YY_("syntax error"));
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

  return yyresult;
}

#line 376 "parser.y"


void yyerror(const char *s){
    cerr << "Error de sintaxis en linea " << line_number << ", columna " << column_number << ": " << s << endl;
    exit(1);
}
