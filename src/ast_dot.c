#include "ast_dot.h"
#include <inttypes.h>
#include <stddef.h>

typedef struct { FILE *out; size_t next; } DotWriter;

static void text(FILE *out,const char *value){
    for(const unsigned char *p=(const unsigned char *)value;*p;p++){
        if(*p=='"'||*p=='\\'){fputc('\\',out);fputc(*p,out);}
        else if(*p=='\n')fputs("\\n",out);
        else if(*p<32||*p==127)fprintf(out,"\\\\x%02X",(unsigned)*p);
        else fputc(*p,out);
    }
}
static size_t node_open(DotWriter *w,const char *label){
    size_t id=++w->next;
    fprintf(w->out,"  n%zu [label=\"",id);text(w->out,label);return id;
}
static void node_close(DotWriter *w,Location loc){
    if(loc.line>0)fprintf(w->out,"\\n@%d:%d",loc.line,loc.column);
    fputs("\"];\n",w->out);
}
static size_t node(DotWriter *w,const char *label,Location loc){
    size_t id=node_open(w,label);node_close(w,loc);return id;
}
static void edge(DotWriter *w,size_t parent,size_t child,const char *role){
    fprintf(w->out,"  n%zu -> n%zu [label=\"",parent,child);
    text(w->out,role);fputs("\"];\n",w->out);
}
static void indexed_edge(DotWriter *w,size_t parent,size_t child,const char *role,size_t index){
    fprintf(w->out,"  n%zu -> n%zu [label=\"%s[%zu]\"];\n",parent,child,role,index);
}
static const char *operator_name(Op op){
    switch(op){
    case OP_NEG:return "-";case OP_NOT:return "!";case OP_ADD:return "+";
    case OP_SUB:return "-";case OP_MUL:return "*";case OP_DIV:return "/";
    case OP_MOD:return "%";case OP_EQ:return "==";case OP_NE:return "!=";
    case OP_LT:return "<";case OP_LE:return "<=";case OP_GT:return ">";
    case OP_GE:return ">=";case OP_AND:return "&&";case OP_OR:return "||";
    }
    return "?";
}
static size_t expression(DotWriter *w,const Expr *e);
static void arguments(DotWriter *w,size_t parent,const ExprList *args){
    size_t index=0;
    for(const ExprList *p=args;p;p=p->next){
        size_t child=expression(w,p->expr);
        indexed_edge(w,parent,child,"arg",++index);
    }
}
static size_t expression(DotWriter *w,const Expr *e){
    size_t id=node_open(w,"");
    switch(e->kind){
    case EX_INT:fprintf(w->out,"int %" PRId32,e->integer);break;
    case EX_FLOAT:fprintf(w->out,"float %.17g",e->floating);break;
    case EX_BOOL:fputs(e->integer?"bool true":"bool false",w->out);break;
    case EX_COLOR:fprintf(w->out,"color #%06" PRIX32,(uint32_t)e->integer);break;
    case EX_VAR:text(w->out,"var ");text(w->out,e->name);break;
    case EX_RGB:fputs("rgb",w->out);break;
    case EX_UNARY:text(w->out,"unary ");text(w->out,operator_name(e->op));break;
    case EX_BINARY:text(w->out,"binary ");text(w->out,operator_name(e->op));break;
    }
    node_close(w,e->loc);
    if(e->kind==EX_UNARY)edge(w,id,expression(w,e->left),"operand");
    else if(e->kind==EX_BINARY){
        edge(w,id,expression(w,e->left),"left");
        edge(w,id,expression(w,e->right),"right");
    }else if(e->kind==EX_RGB)arguments(w,id,e->args);
    return id;
}
static const char *statement_name(StmtKind kind){
    switch(kind){
    case ST_LET:return "let";case ST_ASSIGN:return "assign";
    case ST_CIRCLE:return "circle";case ST_RECT:return "rect";case ST_LINE:return "line";
    case ST_CALL:return "call";case ST_BLOCK:return "block";case ST_IF:return "if";
    case ST_WHILE:return "while";case ST_FN:return "fn";case ST_ROTATE:return "rotate";
    case ST_SCALE:return "scale";case ST_TRANSLATE:return "translate";
    }
    return "?";
}
static size_t statements(DotWriter *w,const Stmt *seq);
static size_t statement(DotWriter *w,const Stmt *s){
    size_t id=node_open(w,statement_name(s->kind));
    if(s->name){fputc(' ',w->out);text(w->out,s->name);}
    node_close(w,s->loc);
    switch(s->kind){
    case ST_LET:case ST_ASSIGN:
        edge(w,id,expression(w,s->args->expr),s->kind==ST_LET?"initializer":"value");break;
    case ST_IF:case ST_WHILE:
        edge(w,id,expression(w,s->args->expr),"condition");
        edge(w,id,statements(w,s->body),s->kind==ST_IF?"then":"body");
        if(s->otherwise)edge(w,id,statements(w,s->otherwise),"else");
        break;
    case ST_FN:{
        size_t params=node(w,"Parameters",(Location){0,0}),index=0;
        edge(w,id,params,"parameters");
        for(const Param *p=s->params;p;p=p->next){
            size_t param=node_open(w,"param ");text(w->out,p->name);
            text(w->out,": ");text(w->out,p->type_name);node_close(w,p->loc);
            indexed_edge(w,params,param,"param",++index);
        }
        edge(w,id,statements(w,s->body),"body");break;}
    case ST_BLOCK:edge(w,id,statements(w,s->body),"body");break;
    case ST_ROTATE:case ST_SCALE:case ST_TRANSLATE:
        arguments(w,id,s->args);edge(w,id,statements(w,s->body),"body");break;
    case ST_CIRCLE:case ST_RECT:case ST_LINE:case ST_CALL:
        arguments(w,id,s->args);break;
    }
    return id;
}
static size_t statements(DotWriter *w,const Stmt *seq){
    size_t id=node(w,"Statements",(Location){0,0}),index=0;
    for(const Stmt *s=seq;s;s=s->next){
        size_t child=statement(w,s);
        indexed_edge(w,id,child,"statement",++index);
    }
    return id;
}
int ast_dot_emit(const Program *p,FILE *output){
    DotWriter w={output,0};
    fputs("digraph PixelLangAST {\n  node [shape=box];\n",output);
    size_t root=node(&w,"Program",(Location){0,0});
    size_t canvas=node(&w,"Canvas",p->loc);
    edge(&w,root,canvas,"canvas");
    edge(&w,canvas,expression(&w,p->width),"width");
    edge(&w,canvas,expression(&w,p->height),"height");
    if(p->background){
        size_t background=node(&w,"Background",(Location){0,0});
        edge(&w,root,background,"background");
        edge(&w,background,expression(&w,p->background),"color");
    }
    edge(&w,root,statements(&w,p->body),"body");
    size_t save=node_open(&w,"Save ");text(output,p->save_path);node_close(&w,(Location){0,0});
    edge(&w,root,save,"save");
    fputs("}\n",output);
    return ferror(output)?1:0;
}
