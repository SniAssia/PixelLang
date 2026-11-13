#include "semantic.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Binding { Symbol *symbol; struct Binding *next; } Binding;
typedef struct Scope { Binding *bindings; struct Scope *parent; } Scope;
typedef struct { Program *program; const char *filename; Scope *scope; unsigned next_var, next_fn; int errors; } Context;

static void *safe_alloc(size_t n){void *p=calloc(1,n);if(!p){fputs("pixellang: out of memory\n",stderr);exit(2);}return p;}
static void fail(Context *c, Location loc, const char *fmt, ...){
    va_list a;va_start(a,fmt);fprintf(stderr,"%s:%d:%d: semantic error: ",c->filename,loc.line,loc.column);
    vfprintf(stderr,fmt,a);fputc('\n',stderr);va_end(a);c->errors++;
}
static void push(Context *c){Scope *s=safe_alloc(sizeof(*s));s->parent=c->scope;c->scope=s;}
static void pop(Context *c){Scope *s=c->scope;if(!s)return;Binding *b=s->bindings;while(b){Binding *n=b->next;free(b);b=n;}c->scope=s->parent;free(s);}
static Symbol *lookup(Context *c,const char *name){for(Scope *s=c->scope;s;s=s->parent)for(Binding *b=s->bindings;b;b=b->next)if(!strcmp(b->symbol->name,name))return b->symbol;return NULL;}
static Symbol *declare(Context *c,const char *name,Type t,Location loc){
    if (!c->scope) {fail(c,loc,"internal: no scope");return NULL;}
    for(Binding *b=c->scope->bindings;b;b=b->next)if(!strcmp(b->symbol->name,name)){fail(c,loc,"duplicate declaration '%s' in this scope",name);return NULL;}
    Symbol *v=safe_alloc(sizeof(*v));v->name=ast_strdup(name);v->type=t;v->id=++c->next_var;
    v->next=c->program->symbols;c->program->symbols=v;
    Binding *b=safe_alloc(sizeof(*b));b->symbol=v;b->next=c->scope->bindings;c->scope->bindings=b;return v;
}
static Type declared_type(Context *c,const char *name,Location loc){
    if(!strcmp(name,"int"))return TYPE_INT;
    if(!strcmp(name,"bool"))return TYPE_BOOL;
    if(!strcmp(name,"color"))return TYPE_COLOR;
    if(!strcmp(name,"float"))return TYPE_FLOAT;
    fail(c,loc,"unknown parameter type '%s'",name);return TYPE_INVALID;
}
static Type expr_type(Context *c,Expr *e){
    if(!e)return TYPE_INVALID;
    Type a=TYPE_INVALID,b=TYPE_INVALID;
    switch(e->kind){
    case EX_INT:e->type=TYPE_INT;break;
    case EX_FLOAT:e->type=TYPE_FLOAT;break;
    case EX_BOOL:e->type=TYPE_BOOL;break;
    case EX_COLOR:e->type=TYPE_COLOR;break;
    case EX_VAR:
        e->symbol=lookup(c,e->name);if(!e->symbol)fail(c,e->loc,"undeclared variable '%s'",e->name);
        e->type=e->symbol?e->symbol->type:TYPE_INVALID;break;
    case EX_RGB:{int count=0;for(ExprList *arg=e->args;arg;arg=arg->next){Type t=expr_type(c,arg->expr);if(t!=TYPE_INT && t!=TYPE_INVALID)fail(c,arg->expr->loc,"rgb requires int channels, got %s",type_name(t));count++;}
        if(count!=3)fail(c,e->loc,"rgb expects 3 arguments, got %d",count);
        e->type=TYPE_COLOR;break;}
    case EX_UNARY:a=expr_type(c,e->left);
        if(e->op==OP_NOT){if(a!=TYPE_BOOL && a!=TYPE_INVALID)fail(c,e->loc,"logical ! requires bool");e->type=TYPE_BOOL;}
        else{if(a!=TYPE_INT && a!=TYPE_FLOAT && a!=TYPE_INVALID)fail(c,e->loc,"unary - requires int or float");e->type=a;}break;
    case EX_BINARY:
        a=expr_type(c,e->left);b=expr_type(c,e->right);
        if(a==TYPE_INVALID||b==TYPE_INVALID){e->type=TYPE_INVALID;break;}
        switch(e->op){
        case OP_ADD:case OP_SUB:case OP_MUL:case OP_DIV:
            if(a!=b || (a!=TYPE_INT && a!=TYPE_FLOAT))fail(c,e->loc,"arithmetic requires matching numeric operands");
            e->type=a;break;
        case OP_MOD:if(a!=TYPE_INT||b!=TYPE_INT)fail(c,e->loc,"%% requires two ints");e->type=TYPE_INT;break;
        case OP_LT:case OP_LE:case OP_GT:case OP_GE:
            if(a!=b||(a!=TYPE_INT&&a!=TYPE_FLOAT))fail(c,e->loc,"comparison requires matching numeric operands");
            e->type=TYPE_BOOL;break;
        case OP_EQ:case OP_NE:if(a!=b)fail(c,e->loc,"equality requires matching operand types");e->type=TYPE_BOOL;break;
        case OP_AND:case OP_OR:if(a!=TYPE_BOOL||b!=TYPE_BOOL)fail(c,e->loc,"logical operator requires two bool operands");e->type=TYPE_BOOL;break;
        default:fail(c,e->loc,"unknown operator");e->type=TYPE_INVALID;break;
        }break;
    }
    return e->type;
}
static void require(Context *c,Expr *e,Type expected){Type got=expr_type(c,e);if(got!=expected && got!=TYPE_INVALID)fail(c,e->loc,"expected %s, got %s",type_name(expected),type_name(got));}
static int count_args(ExprList *p){int n=0;for(;p;p=p->next)n++;return n;}
static int count_params(Param *p){int n=0;for(;p;p=p->next)n++;return n;}
static FunctionSymbol *find_fn(Context *c,const char *name){for(FunctionSymbol *f=c->program->functions;f;f=f->next)if(!strcmp(f->name,name))return f;return NULL;}

static void analyze_stmts(Context *c,Stmt *seq,int inside_function){
    for(Stmt *s=seq;s;s=s->next){
        switch(s->kind){
        case ST_FN: if(inside_function)fail(c,s->loc,"functions only allowed at top level");break;
        case ST_LET:{Type t=expr_type(c,s->args->expr);s->symbol=declare(c,s->name,t,s->loc);break;}
        case ST_ASSIGN:{Symbol *sym=lookup(c,s->name);if(!sym)fail(c,s->loc,"undeclared variable '%s'",s->name);
            s->symbol=sym;Type t=expr_type(c,s->args->expr);if(sym&&t!=TYPE_INVALID&&t!=sym->type)fail(c,s->loc,"cannot assign %s to %s",type_name(t),type_name(sym->type));break;}
        case ST_CIRCLE:case ST_RECT:case ST_LINE:{
            int wanted=s->kind==ST_CIRCLE?4:5;if(count_args(s->args)!=wanted)fail(c,s->loc,"drawing expects %d arguments",wanted);
            int i=0;for(ExprList *a=s->args;a;a=a->next,i++)require(c,a->expr,i==wanted-1?TYPE_COLOR:TYPE_INT);
            break;}
        case ST_CALL:{
            FunctionSymbol *f=find_fn(c,s->name);s->function=f;
            if(!f){fail(c,s->loc,"undefined function '%s'",s->name);for(ExprList *a=s->args;a;a=a->next)(void)expr_type(c,a->expr);break;}
            if(count_args(s->args)!=count_params(f->definition->params))fail(c,s->loc,"%s expects %d arguments, got %d",s->name,count_params(f->definition->params),count_args(s->args));
            ExprList *a=s->args;Param *p=f->definition->params;
            while(a&&p){require(c,a->expr,declared_type(c,p->type_name,p->loc));a=a->next;p=p->next;}
            for(;a;a=a->next)(void)expr_type(c,a->expr);
            break;}
        case ST_IF:case ST_WHILE:
            require(c,s->args->expr,TYPE_BOOL);
            push(c);analyze_stmts(c,s->body,inside_function);pop(c);
            if(s->otherwise){push(c);analyze_stmts(c,s->otherwise,inside_function);pop(c);}break;
        case ST_BLOCK:push(c);analyze_stmts(c,s->body,inside_function);pop(c);break;
        case ST_ROTATE:case ST_TRANSLATE:case ST_SCALE:{
            int wanted=s->kind==ST_ROTATE?1:2;
            if(count_args(s->args)!=wanted)fail(c,s->loc,"transform expects %d arguments",wanted);
            for(ExprList *a=s->args;a;a=a->next){if(s->kind==ST_SCALE){Type t=expr_type(c,a->expr);if(t!=TYPE_INT&&t!=TYPE_FLOAT&&t!=TYPE_INVALID)fail(c,a->expr->loc,"scale factors must be numeric");}else require(c,a->expr,TYPE_INT);}
            push(c);analyze_stmts(c,s->body,inside_function);pop(c);break;}
        }
    }
}
int semantic_analyze(Program *p,const char *filename){
    Context c={0};c.program=p;c.filename=filename;
    push(&c);require(&c,p->width,TYPE_INT);require(&c,p->height,TYPE_INT);if(p->background)require(&c,p->background,TYPE_COLOR);pop(&c);
    for(Stmt *s=p->body;s;s=s->next){if(s->kind!=ST_FN)continue;
        if(find_fn(&c,s->name)){fail(&c,s->loc,"duplicate function '%s'",s->name);continue;}
        FunctionSymbol *f=safe_alloc(sizeof(*f));f->name=ast_strdup(s->name);f->id=++c.next_fn;f->definition=s;
        if(!p->functions)p->functions=f;else{FunctionSymbol *last=p->functions;while(last->next)last=last->next;last->next=f;}s->function=f;
    }
    for(FunctionSymbol *f=p->functions;f;f=f->next){
        push(&c);for(Param *pa=f->definition->params;pa;pa=pa->next)pa->symbol=declare(&c,pa->name,declared_type(&c,pa->type_name,pa->loc),pa->loc);
        analyze_stmts(&c,f->definition->body,1);pop(&c);
    }
    push(&c);analyze_stmts(&c,p->body,0);pop(&c);
    return c.errors ? 1 : 0;
}
void semantic_symbols_free(Program *p){Symbol *s=p->symbols;while(s){Symbol *next=s->next;free(s->name);free(s);s=next;}p->symbols=NULL;
    FunctionSymbol *f=p->functions;while(f){FunctionSymbol *next=f->next;free(f->name);free(f);f=next;}p->functions=NULL;}
