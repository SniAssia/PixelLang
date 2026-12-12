#include "ast.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "semantic.h"

static void *alloc(size_t count) { void *p = calloc(1, count); if (!p) { fputs("pixellang: out of memory\n", stderr); exit(2); } return p; }
char *ast_strdup(const char *s) { size_t n=strlen(s)+1; char *p=alloc(n); memcpy(p,s,n); return p; }
Expr *ast_expr(ExprKind kind, Location loc) { Expr *e=alloc(sizeof(*e)); e->kind=kind; e->loc=loc; return e; }
Expr *ast_int(int32_t n, Location loc) { Expr *e=ast_expr(EX_INT,loc); e->integer=n; return e; }
Expr *ast_float(double n, Location loc) { Expr *e=ast_expr(EX_FLOAT,loc); e->floating=n; return e; }
Expr *ast_bool(int n, Location loc) { Expr *e=ast_expr(EX_BOOL,loc); e->integer=n; return e; }
Expr *ast_color(int32_t n, Location loc) { Expr *e=ast_expr(EX_COLOR,loc); e->integer=n; return e; }
Expr *ast_var(char *name, Location loc) { Expr *e=ast_expr(EX_VAR,loc); e->name=name; return e; }
Expr *ast_unary(Op op, Expr *arg, Location loc) { Expr *e=ast_expr(EX_UNARY,loc); e->op=op; e->left=arg; return e; }
Expr *ast_binary(Op op, Expr *lhs, Expr *rhs, Location loc) { Expr *e=ast_expr(EX_BINARY,loc); e->op=op; e->left=lhs; e->right=rhs; return e; }
Expr *ast_rgb(ExprList *args, Location loc) { Expr *e=ast_expr(EX_RGB,loc); e->args=args; return e; }
ExprList *ast_arg(Expr *e) { ExprList *a=alloc(sizeof(*a)); a->expr=e; return a; }
ExprList *ast_args_append(ExprList *l,Expr *e) { ExprList *n=ast_arg(e); if(!l)return n; ExprList *p=l;while(p->next)p=p->next;p->next=n;return l; }
Stmt *ast_stmt(StmtKind kind, Location loc) { Stmt *s=alloc(sizeof(*s)); s->kind=kind; s->loc=loc; return s; }
Stmt *ast_stmt_append(Stmt *l,Stmt *s) { if(!l)return s; Stmt *p=l;while(p->next)p=p->next;p->next=s;return l; }
Param *ast_param(char *name,char *type,Location loc) { Param *p=alloc(sizeof(*p));p->name=name;p->type_name=type;p->loc=loc;return p; }
Param *ast_param_append(Param *l,Param *item) {if(!l)return item;Param *p=l;while(p->next)p=p->next;p->next=item;return l;}
Program *ast_program(Expr *w,Expr *h,Expr *bg,Stmt *body,char *path,Location loc){Program *p=alloc(sizeof(*p));p->width=w;p->height=h;p->background=bg;p->body=body;p->save_path=path;p->loc=loc;return p;}
void ast_args_free(ExprList *a) {while(a){ExprList *n=a->next;ast_expr_free(a->expr);free(a);a=n;}}
void ast_expr_free(Expr *e){if(!e)return;ast_expr_free(e->left);ast_expr_free(e->right);ast_args_free(e->args);free(e->name);free(e);}
void ast_params_free(Param *p){while(p){Param *n=p->next;free(p->name);free(p->type_name);free(p);p=n;}}
void ast_stmt_free(Stmt *s){while(s){Stmt *n=s->next;free(s->name);free(s->return_type);free(s->field_name);ast_stmt_free(s->init);ast_stmt_free(s->step);ast_args_free(s->args);ast_params_free(s->params);ast_stmt_free(s->body);ast_stmt_free(s->otherwise);free(s);s=n;}}
void program_free(Program *p){if(!p)return;ast_expr_free(p->width);ast_expr_free(p->height);ast_expr_free(p->background);ast_stmt_free(p->body);free(p->save_path);semantic_symbols_free(p);free(p);}
const char *type_name(Type t){if(t>=TYPE_RECORD_BASE)return "record";switch(t){case TYPE_INT:return "int";case TYPE_BOOL:return "bool";case TYPE_COLOR:return "color";case TYPE_FLOAT:return "float";case TYPE_STRING:return "string";case TYPE_VOID:return "void";case TYPE_NUMERIC:return "number";case TYPE_INT_ARRAY:return "int_array";case TYPE_FLOAT_ARRAY:return "float_array";case TYPE_COLOR_ARRAY:return "color_array";case TYPE_BOOL_ARRAY:return "bool_array";case TYPE_STRING_ARRAY:return "string_array";case TYPE_POINT:return "point";case TYPE_POINT_ARRAY:return "point_array";default:return "invalid";}}
