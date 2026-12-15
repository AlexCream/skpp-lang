/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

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

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_SRC_PARSER_TAB_H_INCLUDED
# define YY_YY_SRC_PARSER_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    TOKEN_IO_OUT = 258,            /* TOKEN_IO_OUT  */
    TOKEN_IO_OUT_JMPLN = 259,      /* TOKEN_IO_OUT_JMPLN  */
    TOKEN_IO_IN = 260,             /* TOKEN_IO_IN  */
    TOKEN_EXIT = 261,              /* TOKEN_EXIT  */
    TOKEN_MAIN = 262,              /* TOKEN_MAIN  */
    TOKEN_BREAK = 263,             /* TOKEN_BREAK  */
    TOKEN_END = 264,               /* TOKEN_END  */
    TOKEN_START = 265,             /* TOKEN_START  */
    TOKEN_COMMA = 266,             /* TOKEN_COMMA  */
    TOKEN_DOT = 267,               /* TOKEN_DOT  */
    TOKEN_VAR = 268,               /* TOKEN_VAR  */
    TOKEN_TYPE_BOOL = 269,         /* TOKEN_TYPE_BOOL  */
    TOKEN_TYPE_INT = 270,          /* TOKEN_TYPE_INT  */
    TOKEN_TYPE_REAL = 271,         /* TOKEN_TYPE_REAL  */
    TOKEN_TYPE_CHAR = 272,         /* TOKEN_TYPE_CHAR  */
    TOKEN_TYPE_STRING = 273,       /* TOKEN_TYPE_STRING  */
    TOKEN_FUNC = 274,              /* TOKEN_FUNC  */
    TOKEN_FUNC_VOID = 275,         /* TOKEN_FUNC_VOID  */
    TOKEN_FUNC_RETURN = 276,       /* TOKEN_FUNC_RETURN  */
    TOKEN_CMP_IF = 277,            /* TOKEN_CMP_IF  */
    TOKEN_CMP_ELSE = 278,          /* TOKEN_CMP_ELSE  */
    TOKEN_CMP_SWITCH = 279,        /* TOKEN_CMP_SWITCH  */
    TOKEN_CMP_CASE = 280,          /* TOKEN_CMP_CASE  */
    TOKEN_CMP_DEFAULT = 281,       /* TOKEN_CMP_DEFAULT  */
    TOKEN_REC_WHILE = 282,         /* TOKEN_REC_WHILE  */
    TOKEN_REC_FOR = 283,           /* TOKEN_REC_FOR  */
    TOKEN_REC_DO = 284,            /* TOKEN_REC_DO  */
    TOKEN_OP_TIMES = 285,          /* TOKEN_OP_TIMES  */
    TOKEN_OP_DIVIDE = 286,         /* TOKEN_OP_DIVIDE  */
    TOKEN_OP_RESIDUO = 287,        /* TOKEN_OP_RESIDUO  */
    TOKEN_OP_PLUS = 288,           /* TOKEN_OP_PLUS  */
    TOKEN_OP_MINUS = 289,          /* TOKEN_OP_MINUS  */
    TOKEN_OP_INCREMENT = 290,      /* TOKEN_OP_INCREMENT  */
    TOKEN_OP_DECREMENT = 291,      /* TOKEN_OP_DECREMENT  */
    TOKEN_OP_AND = 292,            /* TOKEN_OP_AND  */
    TOKEN_OP_OR = 293,             /* TOKEN_OP_OR  */
    TOKEN_OP_NOT = 294,            /* TOKEN_OP_NOT  */
    TOKEN_OP_NOT_EQUALS = 295,     /* TOKEN_OP_NOT_EQUALS  */
    TOKEN_OP_EQUALS = 296,         /* TOKEN_OP_EQUALS  */
    TOKEN_OP_GREATER_EQUALS = 297, /* TOKEN_OP_GREATER_EQUALS  */
    TOKEN_OP_LESS_EQUALS = 298,    /* TOKEN_OP_LESS_EQUALS  */
    TOKEN_OP_LESS = 299,           /* TOKEN_OP_LESS  */
    TOKEN_OP_GREATER = 300,        /* TOKEN_OP_GREATER  */
    TOKEN_ID = 301,                /* TOKEN_ID  */
    TOKEN_OP_ASIGN = 302,          /* TOKEN_OP_ASIGN  */
    TOKEN_TRUE = 303,              /* TOKEN_TRUE  */
    TOKEN_FALSE = 304,             /* TOKEN_FALSE  */
    TOKEN_REAL = 305,              /* TOKEN_REAL  */
    TOKEN_INT = 306,               /* TOKEN_INT  */
    TOKEN_STRING = 307,            /* TOKEN_STRING  */
    TOKEN_CHAR = 308,              /* TOKEN_CHAR  */
    TOKEN_CORCH_OPEN = 309,        /* TOKEN_CORCH_OPEN  */
    TOKEN_CORCH_CLOSE = 310,       /* TOKEN_CORCH_CLOSE  */
    TOKEN_PAREN_OPEN = 311,        /* TOKEN_PAREN_OPEN  */
    TOKEN_PAREN_CLOSE = 312,       /* TOKEN_PAREN_CLOSE  */
    TOKEN_LLAVE_OPEN = 313,        /* TOKEN_LLAVE_OPEN  */
    TOKEN_LLAVE_CLOSE = 314,       /* TOKEN_LLAVE_CLOSE  */
    UMINUS = 315                   /* UMINUS  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 52 "originFiles/parser.y"

    int valor_entero;
    bool valor_booleano;
    double valor_real;
    char valor_caracter;
    char *valor_cadena;
    struct ASTNode *nodo;        // ← AGREGADO
    DataType tipo_dato;          // ← AGREGADO

#line 134 "src/parser.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_SRC_PARSER_TAB_H_INCLUDED  */
