/* Exercises static checks using C ASTs, independently of Flex/Bison tools. */
#include "ast.h"
#include "semantic.h"
#include <stdio.h>

#define L ((Location){1,1})
static Expr *num(int n){return ast_int(n,L);}
static Expr *name(const char *s){return ast_var(ast_strdup(s),L);}
static Stmt *let(const char *s,Expr *e){Stmt *a=ast_stmt(ST_LET,L);a->name=ast_strdup(s);a->args=ast_arg(e);return a;}
static Program *pg(Stmt *body){return ast_program(num(100),num(100),NULL,body,ast_strdup("no.svg"),L);}
int main(void){int passes=0;
    /* Undeclared name */
    Program *p=pg(let("x",name("missing")));passes+=semantic_analyze(p,"undeclared.pxl")!=0;program_free(p);
    /* Duplicate declaration in the same scope */
    Stmt *a=let("x",num(1));a=ast_stmt_append(a,let("x",num(2)));
    p=pg(a);passes+=semantic_analyze(p,"duplicate.pxl")!=0;program_free(p);
    /* Type-changing assignment */
    a=let("x",num(1));Stmt *assign=ast_stmt(ST_ASSIGN,L);assign->name=ast_strdup("x");assign->args=ast_arg(ast_color(0xFF,L));
    a=ast_stmt_append(a,assign);p=pg(a);passes+=semantic_analyze(p,"wrongtype.pxl")!=0;program_free(p);
    /* A variable in an inner block does not escape it */
    Stmt *block=ast_stmt(ST_BLOCK,L);block->body=let("hidden",num(3));
    a=ast_stmt_append(block,let("y",name("hidden")));p=pg(a);
    passes+=semantic_analyze(p,"scope.pxl")!=0;program_free(p);
    /* Float in place of circle radius */
    a=ast_stmt(ST_CIRCLE,L);a->args=ast_args_append(a->args,num(1));a->args=ast_args_append(a->args,num(2));
    a->args=ast_args_append(a->args,ast_float(1.0,L));a->args=ast_args_append(a->args,ast_color(0x22,L));
    p=pg(a);passes+=semantic_analyze(p,"radius.pxl")!=0;program_free(p);
    if(passes!=5){fprintf(stderr,"expected 5 negative tests, got %d\n",passes);return 1;}
    printf("Native semantic negative tests: %d/5 PASS\n",passes);return 0;
}
