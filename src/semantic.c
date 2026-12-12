#include "semantic.h"
#include "builtins.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Binding { Symbol *symbol; struct Binding *next; } Binding;
typedef struct Scope { Binding *bindings; struct Scope *parent; } Scope;
typedef struct { Program *program; const char *filename; Scope *scope; unsigned next_var, next_fn; int errors; Type result; int groups; } Context;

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
static Stmt *record_by_name(Context *c,const char *name){for(Stmt *s=c->program->body;s;s=s->next)if(s->kind==ST_STRUCT&&s->record_type>=TYPE_RECORD_BASE&&!strcmp(s->name,name))return s;return NULL;}
static Stmt *record_by_type(Context *c,Type t){for(Stmt *s=c->program->body;s;s=s->next)if(s->kind==ST_STRUCT&&s->record_type==t)return s;return NULL;}
static Type field_type(Context *c,Type t,const char *name,Location loc){if(t==TYPE_POINT){if(!strcmp(name,"x")||!strcmp(name,"y"))return TYPE_INT;}else if(t>=TYPE_RECORD_BASE){Stmt *r=record_by_type(c,t);if(r)for(Param *p=r->params;p;p=p->next)if(!strcmp(p->name,name))return p->field_type;}fail(c,loc,"unknown field '%s' or not a structure",name);return TYPE_INVALID;}
static Type declared_type(Context *c,const char *name,Location loc){
    if(!strcmp(name,"int"))return TYPE_INT;
    if(!strcmp(name,"bool"))return TYPE_BOOL;
    if(!strcmp(name,"color"))return TYPE_COLOR;
    if(!strcmp(name,"float"))return TYPE_FLOAT;
    for(Type t=TYPE_STRING;t<=TYPE_POINT_ARRAY;t++)if(t!=TYPE_VOID&&t!=TYPE_NUMERIC&&!strcmp(name,type_name(t)))return t;
    Stmt *r=record_by_name(c,name);if(r)return r->record_type;
    fail(c,loc,"unknown parameter type '%s'",name);return TYPE_INVALID;
}
static Type expr_type(Context *c,Expr *e);
static void require(Context *c,Expr *e,Type expected);
static int count_args(ExprList *p);
static int count_params(Param *p);
static FunctionSymbol *find_fn(Context *c,const char *name);
static Type call_type(Context *c,const char *name,ExprList *args,Location loc,int group,const Builtin **builtin,FunctionSymbol **fn){
    *builtin=builtin_find(name); *fn=NULL;
    if(*builtin){const Builtin *b=*builtin;
        if(b->group!=group)fail(c,loc,"%s requires %s",name,b->group?"a block":"a call without a block");
        if(count_args(args)!=b->count)fail(c,loc,"%s expects %d arguments, got %d",name,b->count,count_args(args));
        int i=0;for(ExprList *a=args;a;a=a->next,i++){if(i<b->count)require(c,a->expr,b->args[i]);else expr_type(c,a->expr);}return b->result;
    }
    if(!group&&!strcmp(name,"len")){if(count_args(args)!=1)fail(c,loc,"len expects one argument");for(ExprList *a=args;a;a=a->next){Type t=expr_type(c,a->expr);if(element_type(t)==TYPE_INVALID&&t!=TYPE_STRING&&t!=TYPE_INVALID)fail(c,loc,"len requires array or string");}return TYPE_INT;}
    *fn=find_fn(c,name);if(!*fn||group){fail(c,loc,"undefined %s '%s'",group?"group":"function",name);for(;args;args=args->next)expr_type(c,args->expr);return TYPE_INVALID;}
    Param *p=(*fn)->definition->params;if(count_args(args)!=count_params(p))fail(c,loc,"%s expects %d arguments",name,count_params(p));
    while(args&&p){require(c,args->expr,declared_type(c,p->type_name,p->loc));args=args->next;p=p->next;}for(;args;args=args->next)expr_type(c,args->expr);return (*fn)->result;
}
static Type expr_type(Context *c,Expr *e){
    if(!e)return TYPE_INVALID;
    Type a=TYPE_INVALID,b=TYPE_INVALID;
    switch(e->kind){
    case EX_STRING:e->type=TYPE_STRING;break;
    case EX_CALL:{Stmt *r=record_by_name(c,e->name);if(r){e->record=r;e->type=r->record_type;if(count_args(e->args)!=count_params(r->params))fail(c,e->loc,"structure %s expects %d fields",r->name,count_params(r->params));ExprList *a=e->args;Param *p=r->params;for(;a&&p;a=a->next,p=p->next)require(c,a->expr,p->field_type);for(;a;a=a->next)expr_type(c,a->expr);break;}}e->type=call_type(c,e->name,e->args,e->loc,0,&e->builtin,&e->function);if(e->type==TYPE_VOID){fail(c,e->loc,"void call cannot be used as a value");e->type=TYPE_INVALID;}break;
    case EX_ARRAY:{Type t=TYPE_INVALID;for(ExprList *x=e->args;x;x=x->next){Type u=expr_type(c,x->expr);if(x==e->args)t=u;else if(t!=u)fail(c,x->expr->loc,"array elements must have one type");}e->type=array_type(t);if(e->type==TYPE_INVALID)fail(c,e->loc,"unsupported or empty array");break;}
    case EX_INDEX:a=expr_type(c,e->left);require(c,e->right,TYPE_INT);e->type=element_type(a);if(e->type==TYPE_INVALID)fail(c,e->loc,"indexing requires an array");break;
    case EX_FIELD:a=expr_type(c,e->left);e->type=field_type(c,a,e->name,e->loc);break;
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
        case OP_EQ:case OP_NE:if(element_type(a)!=TYPE_INVALID||a==TYPE_POINT||a>=TYPE_RECORD_BASE)fail(c,e->loc,"equality is not defined for arrays or points");if(a!=b)fail(c,e->loc,"equality requires matching operand types");e->type=TYPE_BOOL;break;
        case OP_AND:case OP_OR:if(a!=TYPE_BOOL||b!=TYPE_BOOL)fail(c,e->loc,"logical operator requires two bool operands");e->type=TYPE_BOOL;break;
        default:fail(c,e->loc,"unknown operator");e->type=TYPE_INVALID;break;
        }break;
    }
    return e->type;
}
static void require(Context *c,Expr *e,Type expected){Type got=expr_type(c,e);if(got!=expected && got!=TYPE_INVALID && !(expected==TYPE_NUMERIC&&(got==TYPE_INT||got==TYPE_FLOAT)))fail(c,e->loc,"expected %s, got %s",type_name(expected),type_name(got));}
static int count_args(ExprList *p){int n=0;for(;p;p=p->next)n++;return n;}
static int count_params(Param *p){int n=0;for(;p;p=p->next)n++;return n;}
static FunctionSymbol *find_fn(Context *c,const char *name){for(FunctionSymbol *f=c->program->functions;f;f=f->next)if(!strcmp(f->name,name))return f;return NULL;}

static void analyze_stmts(Context *c,Stmt *seq,int inside_function){
    for(Stmt *s=seq;s;s=s->next){
        switch(s->kind){
        case ST_STRUCT:break;
        case ST_FIELD_ASSIGN:{s->symbol=lookup(c,s->name);if(!s->symbol){fail(c,s->loc,"undeclared variable %s",s->name);expr_type(c,s->args->expr);}else require(c,s->args->expr,field_type(c,s->symbol->type,s->field_name,s->loc));break;}
        case ST_FN: if(inside_function)fail(c,s->loc,"functions only allowed at top level");break;
        case ST_LET:{Type t=expr_type(c,s->args->expr);s->symbol=declare(c,s->name,t,s->loc);break;}
        case ST_ASSIGN:{Symbol *sym=lookup(c,s->name);if(!sym)fail(c,s->loc,"undeclared variable '%s'",s->name);
            s->symbol=sym;Type t=expr_type(c,s->args->expr);if(sym&&t!=TYPE_INVALID&&t!=sym->type)fail(c,s->loc,"cannot assign %s to %s",type_name(t),type_name(sym->type));break;}
        case ST_CIRCLE:case ST_RECT:case ST_LINE:{
            int wanted=s->kind==ST_CIRCLE?4:5;if(count_args(s->args)!=wanted)fail(c,s->loc,"drawing expects %d arguments",wanted);
            int i=0;for(ExprList *a=s->args;a;a=a->next,i++)require(c,a->expr,i==wanted-1?TYPE_COLOR:TYPE_INT);
            break;}
        case ST_CALL:{Type t=call_type(c,s->name,s->args,s->loc,0,&s->builtin,&s->function);if(t!=TYPE_VOID&&t!=TYPE_INVALID)fail(c,s->loc,"value-returning call must be used in an expression");break;}
        case ST_GROUP:{call_type(c,s->name,s->args,s->loc,1,&s->builtin,&s->function);push(c);c->groups++;analyze_stmts(c,s->body,inside_function);c->groups--;pop(c);break;}
        case ST_RETURN:if(!inside_function||c->result==TYPE_VOID)fail(c,s->loc,"return requires a value-returning function");else require(c,s->args->expr,c->result);if(c->groups)fail(c,s->loc,"return inside a drawing group is not supported");break;
        case ST_FOR:push(c);analyze_stmts(c,s->init,inside_function);require(c,s->args->expr,TYPE_BOOL);push(c);analyze_stmts(c,s->body,inside_function);pop(c);analyze_stmts(c,s->step,inside_function);pop(c);break;
        case ST_INDEX_ASSIGN:{s->symbol=lookup(c,s->name);Type t=s->symbol?element_type(s->symbol->type):TYPE_INVALID;if(t==TYPE_INVALID)fail(c,s->loc,"indexed assignment requires a declared array");require(c,s->args->expr,TYPE_INT);require(c,s->args->next->expr,t);break;}
        case ST_IF:case ST_WHILE:
            require(c,s->args->expr,TYPE_BOOL);
            push(c);analyze_stmts(c,s->body,inside_function);pop(c);
            if(s->otherwise){push(c);analyze_stmts(c,s->otherwise,inside_function);pop(c);}break;
        case ST_BLOCK:push(c);analyze_stmts(c,s->body,inside_function);pop(c);break;
        case ST_ROTATE:case ST_TRANSLATE:case ST_SCALE:{
            int wanted=s->kind==ST_ROTATE?1:2;
            if(count_args(s->args)!=wanted)fail(c,s->loc,"transform expects %d arguments",wanted);
            for(ExprList *a=s->args;a;a=a->next){if(s->kind==ST_SCALE){Type t=expr_type(c,a->expr);if(t!=TYPE_INT&&t!=TYPE_FLOAT&&t!=TYPE_INVALID)fail(c,a->expr->loc,"scale factors must be numeric");}else require(c,a->expr,TYPE_INT);}
            push(c);c->groups++;analyze_stmts(c,s->body,inside_function);c->groups--;pop(c);break;}
        }
    }
}
static int returns(Stmt *s){for(;s;s=s->next){if(s->kind==ST_RETURN)return 1;if(s->kind==ST_BLOCK&&returns(s->body))return 1;if(s->kind==ST_IF&&s->otherwise&&returns(s->body)&&returns(s->otherwise))return 1;}return 0;}
int semantic_analyze(Program *p,const char *filename){
    Context c={0};c.program=p;c.filename=filename;
    
    unsigned next_record=TYPE_RECORD_BASE;
    for(Stmt *s=p->body;s;s=s->next)if(s->kind==ST_STRUCT){
        if(record_by_name(&c,s->name)||builtin_find(s->name)||!strcmp(s->name,"len")){fail(&c,s->loc,"duplicate or reserved structure name '%s'",s->name);continue;}
        if(!s->params)fail(&c,s->loc,"structure must contain at least one field");
        for(Param *f=s->params;f;f=f->next){f->field_type=declared_type(&c,f->type_name,f->loc);for(Param *g=s->params;g!=f;g=g->next)if(!strcmp(f->name,g->name))fail(&c,f->loc,"duplicate field '%s'",f->name);}
        s->record_type=(Type)next_record++;
    }
    for(Stmt *s=p->body;s;s=s->next){if(s->kind!=ST_FN)continue;
        if(find_fn(&c,s->name)||record_by_name(&c,s->name)||builtin_find(s->name)||!strcmp(s->name,"len")){fail(&c,s->loc,"duplicate function '%s'",s->name);continue;}
        FunctionSymbol *f=safe_alloc(sizeof(*f));f->name=ast_strdup(s->name);f->id=++c.next_fn;f->definition=s;f->result=s->return_type?declared_type(&c,s->return_type,s->loc):TYPE_VOID;
        if(!p->functions)p->functions=f;else{FunctionSymbol *last=p->functions;while(last->next)last=last->next;last->next=f;}s->function=f;
    }
    push(&c);require(&c,p->width,TYPE_INT);require(&c,p->height,TYPE_INT);if(p->background)require(&c,p->background,TYPE_COLOR);pop(&c);
    for(FunctionSymbol *f=p->functions;f;f=f->next){
        c.result=f->result;if(f->result!=TYPE_VOID&&!returns(f->definition->body))fail(&c,f->definition->loc,"function may finish without returning a value");
        push(&c);for(Param *pa=f->definition->params;pa;pa=pa->next)pa->symbol=declare(&c,pa->name,declared_type(&c,pa->type_name,pa->loc),pa->loc);
        analyze_stmts(&c,f->definition->body,1);pop(&c);
    }
    push(&c);analyze_stmts(&c,p->body,0);pop(&c);
    return c.errors ? 1 : 0;
}
void semantic_symbols_free(Program *p){Symbol *s=p->symbols;while(s){Symbol *next=s->next;free(s->name);free(s);s=next;}p->symbols=NULL;
    FunctionSymbol *f=p->functions;while(f){FunctionSymbol *next=f->next;free(f->name);free(f);f=next;}p->functions=NULL;}
