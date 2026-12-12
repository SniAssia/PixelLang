/* Tests the real C AST -> semantic analyzer -> C codegen without parser tools. */
#include "ast.h"
#include "semantic.h"
#include "codegen.h"
#include <stdio.h>

#define LOC ((Location){1,1})
static Expr *n(int x){return ast_int(x,LOC);}
static Expr *v(const char *s){return ast_var(ast_strdup(s),LOC);}
static ExprList *arg(ExprList *list,Expr *e){return ast_args_append(list,e);}
static Expr *rgb(int r,int g,int b){ExprList *a=NULL;a=arg(a,n(r));a=arg(a,n(g));a=arg(a,n(b));return ast_rgb(a,LOC);}
static Stmt *named(StmtKind k,const char *name,ExprList *args){Stmt *s=ast_stmt(k,LOC);s->name=ast_strdup(name);s->args=args;return s;}
int main(int argc,char **argv){
    if(argc!=2)return 2;
    /* A forward function call, inferred declaration, while, rotation, scaling and rgb. */
    Stmt *body=NULL;
    Stmt *call=named(ST_CALL,"draw",NULL);call->args=arg(call->args,n(35));
    body=ast_stmt_append(body,call);
    Stmt *fn=named(ST_FN,"draw",NULL);
    fn->params=ast_param(ast_strdup("size"),ast_strdup("int"),LOC);
    Stmt *rotate=ast_stmt(ST_ROTATE,LOC);rotate->args=arg(NULL,n(25));
    Stmt *scale=ast_stmt(ST_SCALE,LOC);scale->args=arg(arg(NULL,ast_float(1.2,LOC)),ast_float(1.5,LOC));
    Stmt *rect=ast_stmt(ST_RECT,LOC);
    rect->args=arg(arg(arg(arg(arg(NULL,n(10)),n(10)),v("size")),n(30)),rgb(30,80,220));
    scale->body=rect;rotate->body=scale;fn->body=rotate;
    body=ast_stmt_append(body,fn);
    Stmt *init=named(ST_LET,"i",arg(NULL,n(0)));
    body=ast_stmt_append(body,init);
    Stmt *loop=ast_stmt(ST_WHILE,LOC);
    loop->args=arg(NULL,ast_binary(OP_LT,v("i"),n(3),LOC));
    Stmt *conditional=ast_stmt(ST_IF,LOC);
    conditional->args=arg(NULL,ast_binary(OP_EQ,ast_binary(OP_MOD,v("i"),n(2),LOC),n(0),LOC));
    Stmt *dot=ast_stmt(ST_CIRCLE,LOC);
    dot->args=arg(arg(arg(arg(NULL,ast_binary(OP_ADD,n(30),v("i"),LOC)),n(50)),n(4)),rgb(255,20,10));
    conditional->body=dot;
    Stmt *other=ast_stmt(ST_RECT,LOC);
    other->args=arg(arg(arg(arg(arg(NULL,n(20)),n(70)),n(5)),n(6)),ast_color(0x22AA11,LOC));
    conditional->otherwise=other;
    Stmt *increase=named(ST_ASSIGN,"i",arg(NULL,ast_binary(OP_ADD,v("i"),n(1),LOC)));
    loop->body=ast_stmt_append(conditional,increase);
    body=ast_stmt_append(body,loop);
    Program *p=ast_program(n(200),n(200),rgb(5,15,25),body,ast_strdup("backend_fixture.svg"),LOC);
    int status=semantic_analyze(p,"<fixture>");
    if(!status){FILE *out=fopen(argv[1],"wb");if(!out)status=1;else{status=codegen_emit(p,out);if(fclose(out)!=0)status=1;}}
    program_free(p);
    return status;
}
