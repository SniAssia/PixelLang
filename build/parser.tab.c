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
#line 1 "src/parser.y"

#include <stdio.h>
#include <stdlib.h>
#include "parser_api.h"

int yylex(void);
void yyerror(Program **out, const char *message);
extern FILE *yyin;
void yyrestart(FILE *input_file);
void lexer_reset(void);
int lexer_has_error(void);
static const char *current_filename = "<input>";
#define LOC(position) ((Location){(position).first_line, (position).first_column})

#line 86 "build/parser.tab.c"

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
  YYSYMBOL_CANVAS = 3,                     /* CANVAS  */
  YYSYMBOL_BACKGROUND = 4,                 /* BACKGROUND  */
  YYSYMBOL_SAVE = 5,                       /* SAVE  */
  YYSYMBOL_CIRCLE = 6,                     /* CIRCLE  */
  YYSYMBOL_RECT = 7,                       /* RECT  */
  YYSYMBOL_LINE = 8,                       /* LINE  */
  YYSYMBOL_LET = 9,                        /* LET  */
  YYSYMBOL_IF = 10,                        /* IF  */
  YYSYMBOL_ELSE = 11,                      /* ELSE  */
  YYSYMBOL_WHILE = 12,                     /* WHILE  */
  YYSYMBOL_FN = 13,                        /* FN  */
  YYSYMBOL_ROTATE = 14,                    /* ROTATE  */
  YYSYMBOL_SCALE = 15,                     /* SCALE  */
  YYSYMBOL_TRANSLATE = 16,                 /* TRANSLATE  */
  YYSYMBOL_RGB = 17,                       /* RGB  */
  YYSYMBOL_TRUE = 18,                      /* TRUE  */
  YYSYMBOL_FALSE = 19,                     /* FALSE  */
  YYSYMBOL_IDENT = 20,                     /* IDENT  */
  YYSYMBOL_STRING = 21,                    /* STRING  */
  YYSYMBOL_INT_LITERAL = 22,               /* INT_LITERAL  */
  YYSYMBOL_COLOR_LITERAL = 23,             /* COLOR_LITERAL  */
  YYSYMBOL_FLOAT_LITERAL = 24,             /* FLOAT_LITERAL  */
  YYSYMBOL_EQ = 25,                        /* EQ  */
  YYSYMBOL_NE = 26,                        /* NE  */
  YYSYMBOL_LE = 27,                        /* LE  */
  YYSYMBOL_GE = 28,                        /* GE  */
  YYSYMBOL_AND = 29,                       /* AND  */
  YYSYMBOL_OR = 30,                        /* OR  */
  YYSYMBOL_INVALID = 31,                   /* INVALID  */
  YYSYMBOL_32_ = 32,                       /* '<'  */
  YYSYMBOL_33_ = 33,                       /* '>'  */
  YYSYMBOL_34_ = 34,                       /* '+'  */
  YYSYMBOL_35_ = 35,                       /* '-'  */
  YYSYMBOL_36_ = 36,                       /* '*'  */
  YYSYMBOL_37_ = 37,                       /* '/'  */
  YYSYMBOL_38_ = 38,                       /* '%'  */
  YYSYMBOL_IF_WITHOUT_ELSE = 39,           /* IF_WITHOUT_ELSE  */
  YYSYMBOL_UMINUS = 40,                    /* UMINUS  */
  YYSYMBOL_UNOT = 41,                      /* UNOT  */
  YYSYMBOL_42_ = 42,                       /* '('  */
  YYSYMBOL_43_ = 43,                       /* ','  */
  YYSYMBOL_44_ = 44,                       /* ')'  */
  YYSYMBOL_45_ = 45,                       /* ';'  */
  YYSYMBOL_46_ = 46,                       /* ':'  */
  YYSYMBOL_47_ = 47,                       /* '{'  */
  YYSYMBOL_48_ = 48,                       /* '}'  */
  YYSYMBOL_49_ = 49,                       /* '='  */
  YYSYMBOL_50_ = 50,                       /* '!'  */
  YYSYMBOL_YYACCEPT = 51,                  /* $accept  */
  YYSYMBOL_program = 52,                   /* program  */
  YYSYMBOL_opt_background = 53,            /* opt_background  */
  YYSYMBOL_top_items = 54,                 /* top_items  */
  YYSYMBOL_top_item = 55,                  /* top_item  */
  YYSYMBOL_function = 56,                  /* function  */
  YYSYMBOL_opt_params = 57,                /* opt_params  */
  YYSYMBOL_params = 58,                    /* params  */
  YYSYMBOL_parameter = 59,                 /* parameter  */
  YYSYMBOL_block = 60,                     /* block  */
  YYSYMBOL_statements = 61,                /* statements  */
  YYSYMBOL_statement = 62,                 /* statement  */
  YYSYMBOL_opt_args = 63,                  /* opt_args  */
  YYSYMBOL_args = 64,                      /* args  */
  YYSYMBOL_expr = 65                       /* expr  */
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
         || (defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL \
             && defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
  YYLTYPE yyls_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE) \
             + YYSIZEOF (YYLTYPE)) \
      + 2 * YYSTACK_GAP_MAXIMUM)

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
#define YYFINAL  4
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   304

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  51
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  15
/* YYNRULES -- Number of rules.  */
#define YYNRULES  57
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  145

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   289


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
       2,     2,     2,    50,     2,     2,     2,    38,     2,     2,
      42,    44,    36,    34,    43,    35,     2,    37,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,    46,    45,
      32,    49,    33,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    47,     2,    48,     2,     2,     2,     2,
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
      25,    26,    27,    28,    29,    30,    31,    39,    40,    41
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_uint8 yyrline[] =
{
       0,    64,    64,    69,    70,    74,    75,    78,    79,    82,
      86,    87,    90,    91,    94,    97,   100,   101,   104,   106,
     108,   110,   112,   114,   116,   118,   120,   122,   124,   126,
     128,   132,   133,   136,   137,   140,   141,   142,   143,   144,
     145,   146,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   156,   157,   158,   159,   160,   161,   162
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if 1
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  static const char *const yy_sname[] =
  {
  "end of file", "error", "invalid token", "CANVAS", "BACKGROUND", "SAVE",
  "CIRCLE", "RECT", "LINE", "LET", "IF", "ELSE", "WHILE", "FN", "ROTATE",
  "SCALE", "TRANSLATE", "RGB", "TRUE", "FALSE", "IDENT", "STRING",
  "INT_LITERAL", "COLOR_LITERAL", "FLOAT_LITERAL", "EQ", "NE", "LE", "GE",
  "AND", "OR", "INVALID", "'<'", "'>'", "'+'", "'-'", "'*'", "'/'", "'%'",
  "IF_WITHOUT_ELSE", "UMINUS", "UNOT", "'('", "','", "')'", "';'", "':'",
  "'{'", "'}'", "'='", "'!'", "$accept", "program", "opt_background",
  "top_items", "top_item", "function", "opt_params", "params", "parameter",
  "block", "statements", "statement", "opt_args", "args", "expr", YY_NULLPTR
  };
  return yy_sname[yysymbol];
}
#endif

#define YYPACT_NINF (-77)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
      13,    -5,    43,    52,   -77,     2,   -77,   -77,   -77,   -77,
     -77,   -77,    52,    52,    52,   207,    52,   -77,   107,   -77,
      52,    52,    52,    52,    52,    52,    52,    52,    52,    52,
      52,    52,    52,    52,     1,     4,   226,   -77,   266,   266,
     112,   112,   254,   240,   112,   112,   -34,   -34,   -77,   -77,
     -77,   127,   -77,    52,     3,   226,    54,     7,   -77,    52,
      26,   147,    20,    21,    22,    24,    47,    35,    38,    48,
      39,    46,    49,   -41,   -77,   -77,   -77,   -77,   -77,    50,
      69,    52,    52,    52,    51,    52,    52,    56,    52,    52,
      52,    52,    52,    45,   -77,    55,    57,    66,   114,    52,
     167,   187,   146,   123,   124,   125,   126,    79,   -77,   -77,
     133,   141,   142,   143,    93,   151,   151,   144,   145,   163,
     -77,   151,   151,   151,   162,   -77,   -77,   -77,   -77,   -77,
     -77,   197,   -77,   189,   151,   146,   -77,   -77,   -77,   -77,
     151,   -77,   -77,   -77,   -77
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,     0,     0,     1,     0,    38,    39,    40,    35,
      37,    36,     0,     0,     0,     0,    31,    43,     0,    44,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    32,    33,    42,    50,    51,
      53,    55,    56,    57,    52,    54,    45,    46,    47,    48,
      49,     0,    41,     0,     0,    34,     3,     0,     5,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    16,     6,     8,    30,     7,     0,
       0,    31,    31,    31,     0,     0,     0,     0,    31,    31,
      31,    31,     0,     0,     4,     0,     0,     0,     0,     0,
       0,     0,    10,     0,     0,     0,     0,     0,    15,    17,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    11,
      12,     0,     0,     0,     0,    19,     2,    21,    22,    23,
      18,    24,    26,     0,     0,     0,    27,    28,    29,    20,
       0,    14,     9,    13,    25
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
     -77,   -77,   -77,   -77,   -77,   -77,   -77,   -77,    75,   -37,
     -77,   134,   -76,   -77,    -3
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,     2,    58,    60,    75,    76,   118,   119,   120,    77,
      93,    78,    34,    35,    36
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_uint8 yytable[] =
{
      15,    91,    30,    31,    32,    96,    97,    98,    92,    17,
      18,    19,   103,   104,   105,   106,     1,    38,    39,    40,
      41,    42,    43,    44,    45,    46,    47,    48,    49,    50,
      51,    62,    63,    64,    65,    66,    67,     3,    68,    69,
      70,    71,    72,     4,    16,    52,    73,    53,    56,    59,
      55,    63,    64,    65,    66,    67,    61,    68,    57,    70,
      71,    72,    80,    81,    82,    73,    83,    84,    87,     5,
       6,     7,     8,    74,     9,    10,    11,    85,   131,   132,
      86,    88,   100,   101,   136,   137,   138,    12,    89,   107,
      95,    90,    74,   108,    13,    94,   114,   142,   102,   110,
      99,   111,    14,   144,    20,    21,    22,    23,    24,    25,
     112,    26,    27,    28,    29,    30,    31,    32,    20,    21,
      22,    23,    24,    25,   125,    26,    27,    28,    29,    30,
      31,    32,    20,    21,    22,    23,    24,    25,   130,    26,
      27,    28,    29,    30,    31,    32,    28,    29,    30,    31,
      32,    37,    20,    21,    22,    23,    24,    25,   113,    26,
      27,    28,    29,    30,    31,    32,   117,   121,   122,   123,
     124,    54,    20,    21,    22,    23,    24,    25,   126,    26,
      27,    28,    29,    30,    31,    32,   127,   128,   129,   134,
     133,    79,    20,    21,    22,    23,    24,    25,    74,    26,
      27,    28,    29,    30,    31,    32,   135,   139,   140,   141,
     143,   115,    20,    21,    22,    23,    24,    25,     0,    26,
      27,    28,    29,    30,    31,    32,     0,   109,     0,     0,
       0,   116,    20,    21,    22,    23,    24,    25,     0,    26,
      27,    28,    29,    30,    31,    32,     0,     0,     0,     0,
      33,    20,    21,    22,    23,    24,    25,     0,    26,    27,
      28,    29,    30,    31,    32,    20,    21,    22,    23,    24,
       0,     0,    26,    27,    28,    29,    30,    31,    32,    20,
      21,    22,    23,     0,     0,     0,    26,    27,    28,    29,
      30,    31,    32,    22,    23,     0,     0,     0,    26,    27,
      28,    29,    30,    31,    32
};

static const yytype_int16 yycheck[] =
{
       3,    42,    36,    37,    38,    81,    82,    83,    49,    12,
      13,    14,    88,    89,    90,    91,     3,    20,    21,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,     5,     6,     7,     8,     9,    10,    42,    12,    13,
      14,    15,    16,     0,    42,    44,    20,    43,    45,    42,
      53,     6,     7,     8,     9,    10,    59,    12,     4,    14,
      15,    16,    42,    42,    42,    20,    42,    20,    20,    17,
      18,    19,    20,    47,    22,    23,    24,    42,   115,   116,
      42,    42,    85,    86,   121,   122,   123,    35,    42,    92,
      21,    42,    47,    48,    42,    45,    99,   134,    42,    44,
      49,    44,    50,   140,    25,    26,    27,    28,    29,    30,
      44,    32,    33,    34,    35,    36,    37,    38,    25,    26,
      27,    28,    29,    30,    45,    32,    33,    34,    35,    36,
      37,    38,    25,    26,    27,    28,    29,    30,    45,    32,
      33,    34,    35,    36,    37,    38,    34,    35,    36,    37,
      38,    44,    25,    26,    27,    28,    29,    30,    44,    32,
      33,    34,    35,    36,    37,    38,    20,    44,    44,    44,
      44,    44,    25,    26,    27,    28,    29,    30,    45,    32,
      33,    34,    35,    36,    37,    38,    45,    45,    45,    44,
      46,    44,    25,    26,    27,    28,    29,    30,    47,    32,
      33,    34,    35,    36,    37,    38,    43,    45,    11,    20,
     135,    44,    25,    26,    27,    28,    29,    30,    -1,    32,
      33,    34,    35,    36,    37,    38,    -1,    93,    -1,    -1,
      -1,    44,    25,    26,    27,    28,    29,    30,    -1,    32,
      33,    34,    35,    36,    37,    38,    -1,    -1,    -1,    -1,
      43,    25,    26,    27,    28,    29,    30,    -1,    32,    33,
      34,    35,    36,    37,    38,    25,    26,    27,    28,    29,
      -1,    -1,    32,    33,    34,    35,    36,    37,    38,    25,
      26,    27,    28,    -1,    -1,    -1,    32,    33,    34,    35,
      36,    37,    38,    27,    28,    -1,    -1,    -1,    32,    33,
      34,    35,    36,    37,    38
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     3,    52,    42,     0,    17,    18,    19,    20,    22,
      23,    24,    35,    42,    50,    65,    42,    65,    65,    65,
      25,    26,    27,    28,    29,    30,    32,    33,    34,    35,
      36,    37,    38,    43,    63,    64,    65,    44,    65,    65,
      65,    65,    65,    65,    65,    65,    65,    65,    65,    65,
      65,    65,    44,    43,    44,    65,    45,     4,    53,    42,
      54,    65,     5,     6,     7,     8,     9,    10,    12,    13,
      14,    15,    16,    20,    47,    55,    56,    60,    62,    44,
      42,    42,    42,    42,    20,    42,    42,    20,    42,    42,
      42,    42,    49,    61,    45,    21,    63,    63,    63,    49,
      65,    65,    42,    63,    63,    63,    63,    65,    48,    62,
      44,    44,    44,    44,    65,    44,    44,    20,    57,    58,
      59,    44,    44,    44,    44,    45,    45,    45,    45,    45,
      45,    60,    60,    46,    44,    43,    60,    60,    60,    45,
      11,    20,    60,    59,    60
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    51,    52,    53,    53,    54,    54,    55,    55,    56,
      57,    57,    58,    58,    59,    60,    61,    61,    62,    62,
      62,    62,    62,    62,    62,    62,    62,    62,    62,    62,
      62,    63,    63,    64,    64,    65,    65,    65,    65,    65,
      65,    65,    65,    65,    65,    65,    65,    65,    65,    65,
      65,    65,    65,    65,    65,    65,    65,    65
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,    14,     0,     5,     0,     2,     1,     1,     6,
       0,     1,     1,     3,     3,     3,     0,     2,     5,     4,
       5,     5,     5,     5,     5,     7,     5,     5,     5,     5,
       1,     0,     1,     1,     3,     1,     1,     1,     1,     1,
       1,     4,     3,     2,     2,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3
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
        yyerror (out, YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF

/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)                                \
    do                                                                  \
      if (N)                                                            \
        {                                                               \
          (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;        \
          (Current).first_column = YYRHSLOC (Rhs, 1).first_column;      \
          (Current).last_line    = YYRHSLOC (Rhs, N).last_line;         \
          (Current).last_column  = YYRHSLOC (Rhs, N).last_column;       \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).first_line   = (Current).last_line   =              \
            YYRHSLOC (Rhs, 0).last_line;                                \
          (Current).first_column = (Current).last_column =              \
            YYRHSLOC (Rhs, 0).last_column;                              \
        }                                                               \
    while (0)
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K])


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


/* YYLOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

# ifndef YYLOCATION_PRINT

#  if defined YY_LOCATION_PRINT

   /* Temporary convenience wrapper in case some people defined the
      undocumented and private YY_LOCATION_PRINT macros.  */
#   define YYLOCATION_PRINT(File, Loc)  YY_LOCATION_PRINT(File, *(Loc))

#  elif defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL

/* Print *YYLOCP on YYO.  Private, do not rely on its existence. */

YY_ATTRIBUTE_UNUSED
static int
yy_location_print_ (FILE *yyo, YYLTYPE const * const yylocp)
{
  int res = 0;
  int end_col = 0 != yylocp->last_column ? yylocp->last_column - 1 : 0;
  if (0 <= yylocp->first_line)
    {
      res += YYFPRINTF (yyo, "%d", yylocp->first_line);
      if (0 <= yylocp->first_column)
        res += YYFPRINTF (yyo, ".%d", yylocp->first_column);
    }
  if (0 <= yylocp->last_line)
    {
      if (yylocp->first_line < yylocp->last_line)
        {
          res += YYFPRINTF (yyo, "-%d", yylocp->last_line);
          if (0 <= end_col)
            res += YYFPRINTF (yyo, ".%d", end_col);
        }
      else if (0 <= end_col && yylocp->first_column < end_col)
        res += YYFPRINTF (yyo, "-%d", end_col);
    }
  return res;
}

#   define YYLOCATION_PRINT  yy_location_print_

    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT(File, Loc)  YYLOCATION_PRINT(File, &(Loc))

#  else

#   define YYLOCATION_PRINT(File, Loc) ((void) 0)
    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT  YYLOCATION_PRINT

#  endif
# endif /* !defined YYLOCATION_PRINT */


# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value, Location, out); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp, Program **out)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  YY_USE (yylocationp);
  YY_USE (out);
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
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp, Program **out)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  YYLOCATION_PRINT (yyo, yylocationp);
  YYFPRINTF (yyo, ": ");
  yy_symbol_value_print (yyo, yykind, yyvaluep, yylocationp, out);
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
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp, YYLTYPE *yylsp,
                 int yyrule, Program **out)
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
                       &yyvsp[(yyi + 1) - (yynrhs)],
                       &(yylsp[(yyi + 1) - (yynrhs)]), out);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, yylsp, Rule, out); \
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
  YYLTYPE *yylloc;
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
          = yysize + yystrlen (yysymbol_name (yyarg[yyi]));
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
          yyp = yystpcpy (yyp, yysymbol_name (yyarg[yyi++]));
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
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep, YYLTYPE *yylocationp, Program **out)
{
  YY_USE (yyvaluep);
  YY_USE (yylocationp);
  YY_USE (out);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  switch (yykind)
    {
    case YYSYMBOL_IDENT: /* IDENT  */
#line 45 "src/parser.y"
            { free(((*yyvaluep).string)); }
#line 1302 "build/parser.tab.c"
        break;

    case YYSYMBOL_STRING: /* STRING  */
#line 45 "src/parser.y"
            { free(((*yyvaluep).string)); }
#line 1308 "build/parser.tab.c"
        break;

    case YYSYMBOL_opt_background: /* opt_background  */
#line 46 "src/parser.y"
            { ast_expr_free(((*yyvaluep).expr)); }
#line 1314 "build/parser.tab.c"
        break;

    case YYSYMBOL_top_items: /* top_items  */
#line 48 "src/parser.y"
            { ast_stmt_free(((*yyvaluep).stmt)); }
#line 1320 "build/parser.tab.c"
        break;

    case YYSYMBOL_top_item: /* top_item  */
#line 48 "src/parser.y"
            { ast_stmt_free(((*yyvaluep).stmt)); }
#line 1326 "build/parser.tab.c"
        break;

    case YYSYMBOL_function: /* function  */
#line 48 "src/parser.y"
            { ast_stmt_free(((*yyvaluep).stmt)); }
#line 1332 "build/parser.tab.c"
        break;

    case YYSYMBOL_opt_params: /* opt_params  */
#line 49 "src/parser.y"
            { ast_params_free(((*yyvaluep).param)); }
#line 1338 "build/parser.tab.c"
        break;

    case YYSYMBOL_params: /* params  */
#line 49 "src/parser.y"
            { ast_params_free(((*yyvaluep).param)); }
#line 1344 "build/parser.tab.c"
        break;

    case YYSYMBOL_parameter: /* parameter  */
#line 49 "src/parser.y"
            { ast_params_free(((*yyvaluep).param)); }
#line 1350 "build/parser.tab.c"
        break;

    case YYSYMBOL_block: /* block  */
#line 48 "src/parser.y"
            { ast_stmt_free(((*yyvaluep).stmt)); }
#line 1356 "build/parser.tab.c"
        break;

    case YYSYMBOL_statements: /* statements  */
#line 48 "src/parser.y"
            { ast_stmt_free(((*yyvaluep).stmt)); }
#line 1362 "build/parser.tab.c"
        break;

    case YYSYMBOL_statement: /* statement  */
#line 48 "src/parser.y"
            { ast_stmt_free(((*yyvaluep).stmt)); }
#line 1368 "build/parser.tab.c"
        break;

    case YYSYMBOL_opt_args: /* opt_args  */
#line 47 "src/parser.y"
            { ast_args_free(((*yyvaluep).exprs)); }
#line 1374 "build/parser.tab.c"
        break;

    case YYSYMBOL_args: /* args  */
#line 47 "src/parser.y"
            { ast_args_free(((*yyvaluep).exprs)); }
#line 1380 "build/parser.tab.c"
        break;

    case YYSYMBOL_expr: /* expr  */
#line 46 "src/parser.y"
            { ast_expr_free(((*yyvaluep).expr)); }
#line 1386 "build/parser.tab.c"
        break;

      default:
        break;
    }
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Location data for the lookahead symbol.  */
YYLTYPE yylloc
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
  = { 1, 1, 1, 1 }
# endif
;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (Program **out)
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

    /* The location stack: array, bottom, top.  */
    YYLTYPE yylsa[YYINITDEPTH];
    YYLTYPE *yyls = yylsa;
    YYLTYPE *yylsp = yyls;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;
  YYLTYPE yyloc;

  /* The locations where the error started and ended.  */
  YYLTYPE yyerror_range[3];

  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYPTRDIFF_T yymsg_alloc = sizeof yymsgbuf;

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N), yylsp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  yylsp[0] = yylloc;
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
        YYLTYPE *yyls1 = yyls;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yyls1, yysize * YYSIZEOF (*yylsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
        yyls = yyls1;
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
        YYSTACK_RELOCATE (yyls_alloc, yyls);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;
      yylsp = yyls + yysize - 1;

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
      yyerror_range[1] = yylloc;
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
  *++yylsp = yylloc;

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

  /* Default location. */
  YYLLOC_DEFAULT (yyloc, (yylsp - yylen), yylen);
  yyerror_range[1] = yyloc;
  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* program: CANVAS '(' expr ',' expr ')' ';' opt_background top_items SAVE '(' STRING ')' ';'  */
#line 65 "src/parser.y"
        { *out = ast_program((yyvsp[-11].expr),(yyvsp[-9].expr),(yyvsp[-6].expr),(yyvsp[-5].stmt),(yyvsp[-2].string),LOC((yylsp[-13]))); }
#line 1684 "build/parser.tab.c"
    break;

  case 3: /* opt_background: %empty  */
#line 69 "src/parser.y"
             { (yyval.expr)=NULL; }
#line 1690 "build/parser.tab.c"
    break;

  case 4: /* opt_background: BACKGROUND '(' expr ')' ';'  */
#line 70 "src/parser.y"
                                  { (yyval.expr)=(yyvsp[-2].expr); }
#line 1696 "build/parser.tab.c"
    break;

  case 5: /* top_items: %empty  */
#line 74 "src/parser.y"
             { (yyval.stmt)=NULL; }
#line 1702 "build/parser.tab.c"
    break;

  case 6: /* top_items: top_items top_item  */
#line 75 "src/parser.y"
                         { (yyval.stmt)=ast_stmt_append((yyvsp[-1].stmt),(yyvsp[0].stmt)); }
#line 1708 "build/parser.tab.c"
    break;

  case 7: /* top_item: statement  */
#line 78 "src/parser.y"
                { (yyval.stmt)=(yyvsp[0].stmt); }
#line 1714 "build/parser.tab.c"
    break;

  case 8: /* top_item: function  */
#line 79 "src/parser.y"
               { (yyval.stmt)=(yyvsp[0].stmt); }
#line 1720 "build/parser.tab.c"
    break;

  case 9: /* function: FN IDENT '(' opt_params ')' block  */
#line 83 "src/parser.y"
        { (yyval.stmt)=ast_stmt(ST_FN,LOC((yylsp[-5]))); (yyval.stmt)->name=(yyvsp[-4].string); (yyval.stmt)->params=(yyvsp[-2].param); (yyval.stmt)->body=(yyvsp[0].stmt); }
#line 1726 "build/parser.tab.c"
    break;

  case 10: /* opt_params: %empty  */
#line 86 "src/parser.y"
             { (yyval.param)=NULL; }
#line 1732 "build/parser.tab.c"
    break;

  case 11: /* opt_params: params  */
#line 87 "src/parser.y"
             { (yyval.param)=(yyvsp[0].param); }
#line 1738 "build/parser.tab.c"
    break;

  case 12: /* params: parameter  */
#line 90 "src/parser.y"
                { (yyval.param)=(yyvsp[0].param); }
#line 1744 "build/parser.tab.c"
    break;

  case 13: /* params: params ',' parameter  */
#line 91 "src/parser.y"
                           { (yyval.param)=ast_param_append((yyvsp[-2].param),(yyvsp[0].param)); }
#line 1750 "build/parser.tab.c"
    break;

  case 14: /* parameter: IDENT ':' IDENT  */
#line 94 "src/parser.y"
                    { (yyval.param)=ast_param((yyvsp[-2].string),(yyvsp[0].string),LOC((yylsp[-2]))); }
#line 1756 "build/parser.tab.c"
    break;

  case 15: /* block: '{' statements '}'  */
#line 97 "src/parser.y"
                       { (yyval.stmt)=(yyvsp[-1].stmt); }
#line 1762 "build/parser.tab.c"
    break;

  case 16: /* statements: %empty  */
#line 100 "src/parser.y"
             { (yyval.stmt)=NULL; }
#line 1768 "build/parser.tab.c"
    break;

  case 17: /* statements: statements statement  */
#line 101 "src/parser.y"
                           { (yyval.stmt)=ast_stmt_append((yyvsp[-1].stmt),(yyvsp[0].stmt)); }
#line 1774 "build/parser.tab.c"
    break;

  case 18: /* statement: LET IDENT '=' expr ';'  */
#line 105 "src/parser.y"
        { (yyval.stmt)=ast_stmt(ST_LET,LOC((yylsp[-4]))); (yyval.stmt)->name=(yyvsp[-3].string); (yyval.stmt)->args=ast_arg((yyvsp[-1].expr)); }
#line 1780 "build/parser.tab.c"
    break;

  case 19: /* statement: IDENT '=' expr ';'  */
#line 107 "src/parser.y"
        { (yyval.stmt)=ast_stmt(ST_ASSIGN,LOC((yylsp[-3]))); (yyval.stmt)->name=(yyvsp[-3].string); (yyval.stmt)->args=ast_arg((yyvsp[-1].expr)); }
#line 1786 "build/parser.tab.c"
    break;

  case 20: /* statement: IDENT '(' opt_args ')' ';'  */
#line 109 "src/parser.y"
        { (yyval.stmt)=ast_stmt(ST_CALL,LOC((yylsp[-4]))); (yyval.stmt)->name=(yyvsp[-4].string); (yyval.stmt)->args=(yyvsp[-2].exprs); }
#line 1792 "build/parser.tab.c"
    break;

  case 21: /* statement: CIRCLE '(' opt_args ')' ';'  */
#line 111 "src/parser.y"
        { (yyval.stmt)=ast_stmt(ST_CIRCLE,LOC((yylsp[-4]))); (yyval.stmt)->args=(yyvsp[-2].exprs); }
#line 1798 "build/parser.tab.c"
    break;

  case 22: /* statement: RECT '(' opt_args ')' ';'  */
#line 113 "src/parser.y"
        { (yyval.stmt)=ast_stmt(ST_RECT,LOC((yylsp[-4]))); (yyval.stmt)->args=(yyvsp[-2].exprs); }
#line 1804 "build/parser.tab.c"
    break;

  case 23: /* statement: LINE '(' opt_args ')' ';'  */
#line 115 "src/parser.y"
        { (yyval.stmt)=ast_stmt(ST_LINE,LOC((yylsp[-4]))); (yyval.stmt)->args=(yyvsp[-2].exprs); }
#line 1810 "build/parser.tab.c"
    break;

  case 24: /* statement: IF '(' expr ')' block  */
#line 117 "src/parser.y"
        { (yyval.stmt)=ast_stmt(ST_IF,LOC((yylsp[-4]))); (yyval.stmt)->args=ast_arg((yyvsp[-2].expr)); (yyval.stmt)->body=(yyvsp[0].stmt); }
#line 1816 "build/parser.tab.c"
    break;

  case 25: /* statement: IF '(' expr ')' block ELSE block  */
#line 119 "src/parser.y"
        { (yyval.stmt)=ast_stmt(ST_IF,LOC((yylsp[-6]))); (yyval.stmt)->args=ast_arg((yyvsp[-4].expr)); (yyval.stmt)->body=(yyvsp[-2].stmt); (yyval.stmt)->otherwise=(yyvsp[0].stmt); }
#line 1822 "build/parser.tab.c"
    break;

  case 26: /* statement: WHILE '(' expr ')' block  */
#line 121 "src/parser.y"
        { (yyval.stmt)=ast_stmt(ST_WHILE,LOC((yylsp[-4]))); (yyval.stmt)->args=ast_arg((yyvsp[-2].expr)); (yyval.stmt)->body=(yyvsp[0].stmt); }
#line 1828 "build/parser.tab.c"
    break;

  case 27: /* statement: ROTATE '(' opt_args ')' block  */
#line 123 "src/parser.y"
        { (yyval.stmt)=ast_stmt(ST_ROTATE,LOC((yylsp[-4]))); (yyval.stmt)->args=(yyvsp[-2].exprs); (yyval.stmt)->body=(yyvsp[0].stmt); }
#line 1834 "build/parser.tab.c"
    break;

  case 28: /* statement: SCALE '(' opt_args ')' block  */
#line 125 "src/parser.y"
        { (yyval.stmt)=ast_stmt(ST_SCALE,LOC((yylsp[-4]))); (yyval.stmt)->args=(yyvsp[-2].exprs); (yyval.stmt)->body=(yyvsp[0].stmt); }
#line 1840 "build/parser.tab.c"
    break;

  case 29: /* statement: TRANSLATE '(' opt_args ')' block  */
#line 127 "src/parser.y"
        { (yyval.stmt)=ast_stmt(ST_TRANSLATE,LOC((yylsp[-4]))); (yyval.stmt)->args=(yyvsp[-2].exprs); (yyval.stmt)->body=(yyvsp[0].stmt); }
#line 1846 "build/parser.tab.c"
    break;

  case 30: /* statement: block  */
#line 129 "src/parser.y"
        { (yyval.stmt)=ast_stmt(ST_BLOCK,LOC((yylsp[0]))); (yyval.stmt)->body=(yyvsp[0].stmt); }
#line 1852 "build/parser.tab.c"
    break;

  case 31: /* opt_args: %empty  */
#line 132 "src/parser.y"
             { (yyval.exprs)=NULL; }
#line 1858 "build/parser.tab.c"
    break;

  case 32: /* opt_args: args  */
#line 133 "src/parser.y"
           { (yyval.exprs)=(yyvsp[0].exprs); }
#line 1864 "build/parser.tab.c"
    break;

  case 33: /* args: expr  */
#line 136 "src/parser.y"
           { (yyval.exprs)=ast_arg((yyvsp[0].expr)); }
#line 1870 "build/parser.tab.c"
    break;

  case 34: /* args: args ',' expr  */
#line 137 "src/parser.y"
                    { (yyval.exprs)=ast_args_append((yyvsp[-2].exprs),(yyvsp[0].expr)); }
#line 1876 "build/parser.tab.c"
    break;

  case 35: /* expr: INT_LITERAL  */
#line 140 "src/parser.y"
                  { (yyval.expr)=ast_int((yyvsp[0].integer),LOC((yylsp[0]))); }
#line 1882 "build/parser.tab.c"
    break;

  case 36: /* expr: FLOAT_LITERAL  */
#line 141 "src/parser.y"
                    { (yyval.expr)=ast_float((yyvsp[0].floating),LOC((yylsp[0]))); }
#line 1888 "build/parser.tab.c"
    break;

  case 37: /* expr: COLOR_LITERAL  */
#line 142 "src/parser.y"
                    { (yyval.expr)=ast_color((yyvsp[0].integer),LOC((yylsp[0]))); }
#line 1894 "build/parser.tab.c"
    break;

  case 38: /* expr: TRUE  */
#line 143 "src/parser.y"
           { (yyval.expr)=ast_bool(1,LOC((yylsp[0]))); }
#line 1900 "build/parser.tab.c"
    break;

  case 39: /* expr: FALSE  */
#line 144 "src/parser.y"
            { (yyval.expr)=ast_bool(0,LOC((yylsp[0]))); }
#line 1906 "build/parser.tab.c"
    break;

  case 40: /* expr: IDENT  */
#line 145 "src/parser.y"
            { (yyval.expr)=ast_var((yyvsp[0].string),LOC((yylsp[0]))); }
#line 1912 "build/parser.tab.c"
    break;

  case 41: /* expr: RGB '(' opt_args ')'  */
#line 146 "src/parser.y"
                           { (yyval.expr)=ast_rgb((yyvsp[-1].exprs),LOC((yylsp[-3]))); }
#line 1918 "build/parser.tab.c"
    break;

  case 42: /* expr: '(' expr ')'  */
#line 147 "src/parser.y"
                   { (yyval.expr)=(yyvsp[-1].expr); }
#line 1924 "build/parser.tab.c"
    break;

  case 43: /* expr: '-' expr  */
#line 148 "src/parser.y"
                            { (yyval.expr)=ast_unary(OP_NEG,(yyvsp[0].expr),LOC((yylsp[-1]))); }
#line 1930 "build/parser.tab.c"
    break;

  case 44: /* expr: '!' expr  */
#line 149 "src/parser.y"
                          { (yyval.expr)=ast_unary(OP_NOT,(yyvsp[0].expr),LOC((yylsp[-1]))); }
#line 1936 "build/parser.tab.c"
    break;

  case 45: /* expr: expr '+' expr  */
#line 150 "src/parser.y"
                    { (yyval.expr)=ast_binary(OP_ADD,(yyvsp[-2].expr),(yyvsp[0].expr),LOC((yylsp[-1]))); }
#line 1942 "build/parser.tab.c"
    break;

  case 46: /* expr: expr '-' expr  */
#line 151 "src/parser.y"
                    { (yyval.expr)=ast_binary(OP_SUB,(yyvsp[-2].expr),(yyvsp[0].expr),LOC((yylsp[-1]))); }
#line 1948 "build/parser.tab.c"
    break;

  case 47: /* expr: expr '*' expr  */
#line 152 "src/parser.y"
                    { (yyval.expr)=ast_binary(OP_MUL,(yyvsp[-2].expr),(yyvsp[0].expr),LOC((yylsp[-1]))); }
#line 1954 "build/parser.tab.c"
    break;

  case 48: /* expr: expr '/' expr  */
#line 153 "src/parser.y"
                    { (yyval.expr)=ast_binary(OP_DIV,(yyvsp[-2].expr),(yyvsp[0].expr),LOC((yylsp[-1]))); }
#line 1960 "build/parser.tab.c"
    break;

  case 49: /* expr: expr '%' expr  */
#line 154 "src/parser.y"
                    { (yyval.expr)=ast_binary(OP_MOD,(yyvsp[-2].expr),(yyvsp[0].expr),LOC((yylsp[-1]))); }
#line 1966 "build/parser.tab.c"
    break;

  case 50: /* expr: expr EQ expr  */
#line 155 "src/parser.y"
                   { (yyval.expr)=ast_binary(OP_EQ,(yyvsp[-2].expr),(yyvsp[0].expr),LOC((yylsp[-1]))); }
#line 1972 "build/parser.tab.c"
    break;

  case 51: /* expr: expr NE expr  */
#line 156 "src/parser.y"
                   { (yyval.expr)=ast_binary(OP_NE,(yyvsp[-2].expr),(yyvsp[0].expr),LOC((yylsp[-1]))); }
#line 1978 "build/parser.tab.c"
    break;

  case 52: /* expr: expr '<' expr  */
#line 157 "src/parser.y"
                    { (yyval.expr)=ast_binary(OP_LT,(yyvsp[-2].expr),(yyvsp[0].expr),LOC((yylsp[-1]))); }
#line 1984 "build/parser.tab.c"
    break;

  case 53: /* expr: expr LE expr  */
#line 158 "src/parser.y"
                   { (yyval.expr)=ast_binary(OP_LE,(yyvsp[-2].expr),(yyvsp[0].expr),LOC((yylsp[-1]))); }
#line 1990 "build/parser.tab.c"
    break;

  case 54: /* expr: expr '>' expr  */
#line 159 "src/parser.y"
                    { (yyval.expr)=ast_binary(OP_GT,(yyvsp[-2].expr),(yyvsp[0].expr),LOC((yylsp[-1]))); }
#line 1996 "build/parser.tab.c"
    break;

  case 55: /* expr: expr GE expr  */
#line 160 "src/parser.y"
                   { (yyval.expr)=ast_binary(OP_GE,(yyvsp[-2].expr),(yyvsp[0].expr),LOC((yylsp[-1]))); }
#line 2002 "build/parser.tab.c"
    break;

  case 56: /* expr: expr AND expr  */
#line 161 "src/parser.y"
                    { (yyval.expr)=ast_binary(OP_AND,(yyvsp[-2].expr),(yyvsp[0].expr),LOC((yylsp[-1]))); }
#line 2008 "build/parser.tab.c"
    break;

  case 57: /* expr: expr OR expr  */
#line 162 "src/parser.y"
                   { (yyval.expr)=ast_binary(OP_OR,(yyvsp[-2].expr),(yyvsp[0].expr),LOC((yylsp[-1]))); }
#line 2014 "build/parser.tab.c"
    break;


#line 2018 "build/parser.tab.c"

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
  *++yylsp = yyloc;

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
          = {yyssp, yytoken, &yylloc};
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
        yyerror (out, yymsgp);
        if (yysyntax_error_status == YYENOMEM)
          YYNOMEM;
      }
    }

  yyerror_range[1] = yylloc;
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
                      yytoken, &yylval, &yylloc, out);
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

      yyerror_range[1] = *yylsp;
      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp, yylsp, out);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  yyerror_range[2] = yylloc;
  ++yylsp;
  YYLLOC_DEFAULT (*yylsp, yyerror_range, 2);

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
  yyerror (out, YY_("memory exhausted"));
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
                  yytoken, &yylval, &yylloc, out);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp, yylsp, out);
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

#line 164 "src/parser.y"

void yyerror(Program **out, const char *message) {
    (void)out;
    if (!lexer_has_error())
        fprintf(stderr, "%s:%d:%d: syntax error: %s\n", current_filename, yylloc.first_line, yylloc.first_column, message);
}
int parse_file(FILE *input,const char *filename,Program **out) {
    if(!input || !out)return 1;
    *out=NULL;
    current_filename=filename?filename:"<input>";
    yyrestart(input);
    lexer_reset();
    int result=yyparse(out);
    if(result || lexer_has_error()){
        if(*out){program_free(*out);*out=NULL;}
        return 1;
    }
    return *out?0:1;
}
const char *parser_current_filename(void){return current_filename;}
