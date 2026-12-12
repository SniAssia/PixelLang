#ifndef PIXELLANG_AST_H
#define PIXELLANG_AST_H
#include <stdint.h>

typedef struct { int line, column; } Location;
typedef enum { TYPE_INVALID, TYPE_INT, TYPE_BOOL, TYPE_COLOR, TYPE_FLOAT, TYPE_STRING, TYPE_VOID, TYPE_NUMERIC, TYPE_INT_ARRAY, TYPE_FLOAT_ARRAY, TYPE_COLOR_ARRAY, TYPE_BOOL_ARRAY, TYPE_STRING_ARRAY, TYPE_POINT, TYPE_POINT_ARRAY, TYPE_RECORD_BASE=100 } Type;
typedef enum { EX_INT, EX_FLOAT, EX_BOOL, EX_COLOR, EX_VAR, EX_RGB, EX_UNARY, EX_BINARY, EX_STRING, EX_CALL, EX_ARRAY, EX_INDEX, EX_FIELD } ExprKind;
typedef enum { OP_NEG, OP_NOT, OP_ADD, OP_SUB, OP_MUL, OP_DIV, OP_MOD, OP_EQ, OP_NE, OP_LT, OP_LE, OP_GT, OP_GE, OP_AND, OP_OR } Op;
typedef enum { ST_LET, ST_ASSIGN, ST_CIRCLE, ST_RECT, ST_LINE, ST_CALL, ST_BLOCK, ST_IF, ST_WHILE, ST_FN, ST_ROTATE, ST_SCALE, ST_TRANSLATE, ST_GROUP, ST_RETURN, ST_FOR, ST_INDEX_ASSIGN, ST_STRUCT, ST_FIELD_ASSIGN } StmtKind;

typedef struct Builtin Builtin;
typedef struct Symbol Symbol;
typedef struct FunctionSymbol FunctionSymbol;
typedef struct Expr Expr;
typedef struct ExprList ExprList;
typedef struct Param Param;
typedef struct Stmt Stmt;
typedef struct Program Program;

struct Expr {
    ExprKind kind;
    Location loc;
    Type type;
    Op op;
    int32_t integer;
    double floating;
    char *name;
    Expr *left, *right;
    ExprList *args;
    Symbol *symbol; /* owned by Program */
    FunctionSymbol *function;
    const Builtin *builtin;
    Stmt *record;
};
struct ExprList { Expr *expr; ExprList *next; };
struct Param { char *name; char *type_name; Location loc; Symbol *symbol; Type field_type; Param *next; };
struct Stmt {
    StmtKind kind;
    Location loc;
    char *name;
    char *return_type;
    char *field_name;
    Type record_type;
    const Builtin *builtin;
    ExprList *args;
    Param *params;
    Stmt *body, *otherwise, *next;
    Stmt *init, *step;
    Symbol *symbol; /* let / assign */
    FunctionSymbol *function; /* call or function */
};
struct Program {
    Expr *width, *height, *background;
    Stmt *body;
    char *save_path;
    Location loc;
    Symbol *symbols;
    FunctionSymbol *functions;
};

char *ast_strdup(const char *s);
Expr *ast_expr(ExprKind kind, Location loc);
Expr *ast_int(int32_t n, Location loc);
Expr *ast_float(double n, Location loc);
Expr *ast_bool(int n, Location loc);
Expr *ast_color(int32_t n, Location loc);
Expr *ast_var(char *owned_name, Location loc);
Expr *ast_unary(Op op, Expr *arg, Location loc);
Expr *ast_binary(Op op, Expr *lhs, Expr *rhs, Location loc);
Expr *ast_rgb(ExprList *args, Location loc);
ExprList *ast_arg(Expr *expr);
ExprList *ast_args_append(ExprList *list, Expr *expr);
Stmt *ast_stmt(StmtKind kind, Location loc);
Stmt *ast_stmt_append(Stmt *list, Stmt *item);
Param *ast_param(char *owned_name, char *owned_type, Location loc);
Param *ast_param_append(Param *list, Param *item);
Program *ast_program(Expr *w, Expr *h, Expr *bg, Stmt *body, char *owned_save_path, Location loc);
void ast_expr_free(Expr *e);
void ast_args_free(ExprList *args);
void ast_params_free(Param *params);
void ast_stmt_free(Stmt *s);
void program_free(Program *p);
const char *type_name(Type type);
#endif
