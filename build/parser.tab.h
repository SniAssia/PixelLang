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

#ifndef YY_YY_BUILD_PARSER_TAB_H_INCLUDED
# define YY_YY_BUILD_PARSER_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif
/* "%code requires" blocks.  */
#line 16 "src/parser.y"

#include <stdint.h>
#include "ast.h"

#line 54 "build/parser.tab.h"

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    CANVAS = 258,                  /* CANVAS  */
    BACKGROUND = 259,              /* BACKGROUND  */
    SAVE = 260,                    /* SAVE  */
    CIRCLE = 261,                  /* CIRCLE  */
    RECT = 262,                    /* RECT  */
    LINE = 263,                    /* LINE  */
    LET = 264,                     /* LET  */
    IF = 265,                      /* IF  */
    ELSE = 266,                    /* ELSE  */
    WHILE = 267,                   /* WHILE  */
    FN = 268,                      /* FN  */
    ROTATE = 269,                  /* ROTATE  */
    SCALE = 270,                   /* SCALE  */
    TRANSLATE = 271,               /* TRANSLATE  */
    RGB = 272,                     /* RGB  */
    TRUE = 273,                    /* TRUE  */
    FALSE = 274,                   /* FALSE  */
    IDENT = 275,                   /* IDENT  */
    STRING = 276,                  /* STRING  */
    INT_LITERAL = 277,             /* INT_LITERAL  */
    COLOR_LITERAL = 278,           /* COLOR_LITERAL  */
    FLOAT_LITERAL = 279,           /* FLOAT_LITERAL  */
    EQ = 280,                      /* EQ  */
    NE = 281,                      /* NE  */
    LE = 282,                      /* LE  */
    GE = 283,                      /* GE  */
    AND = 284,                     /* AND  */
    OR = 285,                      /* OR  */
    INVALID = 286,                 /* INVALID  */
    IF_WITHOUT_ELSE = 287,         /* IF_WITHOUT_ELSE  */
    UMINUS = 288,                  /* UMINUS  */
    UNOT = 289                     /* UNOT  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 24 "src/parser.y"

    int32_t integer;
    double floating;
    char *string;
    Expr *expr;
    ExprList *exprs;
    Stmt *stmt;
    Param *param;
    Program *program;

#line 116 "build/parser.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif

/* Location type.  */
#if ! defined YYLTYPE && ! defined YYLTYPE_IS_DECLARED
typedef struct YYLTYPE YYLTYPE;
struct YYLTYPE
{
  int first_line;
  int first_column;
  int last_line;
  int last_column;
};
# define YYLTYPE_IS_DECLARED 1
# define YYLTYPE_IS_TRIVIAL 1
#endif


extern YYSTYPE yylval;
extern YYLTYPE yylloc;

int yyparse (Program **out);


#endif /* !YY_YY_BUILD_PARSER_TAB_H_INCLUDED  */
