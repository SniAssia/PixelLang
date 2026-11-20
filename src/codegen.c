#include "codegen.h"
#include "semantic.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { FILE *out; unsigned temp; int depth; int failed; } Writer;
static void indent(Writer *w){for(int i=0;i<w->depth;i++)fputs("    ",w->out);}
static const char *ctype(Type t){switch(t){case TYPE_INT:return "int32_t";case TYPE_BOOL:return "int";case TYPE_COLOR:return "uint32_t";case TYPE_FLOAT:return "double";default:return "int";}}
static void argname(FILE *f,unsigned id){fprintf(f,"px_t_%u",id);}
static void varname(FILE *f,const Symbol *s){fprintf(f,"px_v_%u",s?s->id:0);}
static unsigned expr(Writer *w,const Expr *e);
static unsigned tmp_open(Writer *w,Type ty){unsigned n=++w->temp;indent(w);fprintf(w->out,"%s px_t_%u = ",ctype(ty),n);return n;}
static unsigned expression_result(Writer *w,Type ty,const char *format,unsigned a,unsigned b){
    unsigned n=tmp_open(w,ty);
    fprintf(w->out,format,a,b);fputs(";\n",w->out);return n;
}
static const char *intop(Op op){switch(op){case OP_ADD:return "px_iadd";case OP_SUB:return "px_isub";case OP_MUL:return "px_imul";case OP_DIV:return "px_idiv";case OP_MOD:return "px_imod";default:return "px_iadd";}}
static const char *floatop(Op op){switch(op){case OP_ADD:return "px_fadd";case OP_SUB:return "px_fsub";case OP_MUL:return "px_fmul";case OP_DIV:return "px_fdiv";default:return "px_fadd";}}
static const char *cmpop(Op op){switch(op){case OP_EQ:return "==";case OP_NE:return "!=";case OP_LT:return "<";case OP_LE:return "<=";case OP_GT:return ">";case OP_GE:return ">=";default:return "==";}}
static unsigned expr(Writer *w,const Expr *e){
    unsigned a=0,b=0,n=0;
    switch(e->kind){
    case EX_INT:n=tmp_open(w,TYPE_INT);fprintf(w->out,"INT32_C(%d);\n",e->integer);return n;
    case EX_FLOAT:n=tmp_open(w,TYPE_FLOAT);fprintf(w->out,"%.17g;\n",e->floating);return n;
    case EX_BOOL:n=tmp_open(w,TYPE_BOOL);fprintf(w->out,"%d;\n",!!e->integer);return n;
    case EX_COLOR:n=tmp_open(w,TYPE_COLOR);fprintf(w->out,"UINT32_C(%u);\n",(uint32_t)e->integer);return n;
    case EX_VAR:n=tmp_open(w,e->type);varname(w->out,e->symbol);fputs(";\n",w->out);return n;
    case EX_RGB:{unsigned ids[3]={0};int i=0;for(ExprList *p=e->args;p&&i<3;p=p->next)ids[i++]=expr(w,p->expr);
        n=tmp_open(w,TYPE_COLOR);fprintf(w->out,"px_rgb(px_t_%u, px_t_%u, px_t_%u);\n",ids[0],ids[1],ids[2]);return n;}
    case EX_UNARY:a=expr(w,e->left);n=tmp_open(w,e->type);
        if(e->op==OP_NOT)fprintf(w->out,"(!px_t_%u);\n",a);
        else fprintf(w->out,"%s(px_t_%u);\n",e->type==TYPE_FLOAT?"px_fneg":"px_ineg",a);
        return n;
    case EX_BINARY:
        a=expr(w,e->left);
        if(e->op==OP_AND || e->op==OP_OR){
            n=tmp_open(w,TYPE_BOOL);fprintf(w->out,"px_t_%u;\n",a);
            indent(w);fprintf(w->out,"if (%spx_t_%u) {\n",e->op==OP_OR?"!":"",n);
            w->depth++;b=expr(w,e->right);indent(w);fprintf(w->out,"px_t_%u = px_t_%u;\n",n,b);w->depth--;
            indent(w);fputs("}\n",w->out);return n;
        }
        b=expr(w,e->right);
        if(e->op>=OP_ADD && e->op<=OP_MOD){
            n=tmp_open(w,e->type);fprintf(w->out,"%s(px_t_%u, px_t_%u);\n",e->type==TYPE_FLOAT?floatop(e->op):intop(e->op),a,b);
            return n;
        }
        n=tmp_open(w,TYPE_BOOL);fprintf(w->out,"(px_t_%u %s px_t_%u);\n",a,cmpop(e->op),b);return n;
    }
    return expression_result(w,TYPE_INT,"px_t_%u + px_t_%u",a,b);
}
static void function_call(Writer *w,const Stmt *s){
    size_t count=0,i=0;
    unsigned *ids=NULL;
    for(const ExprList *p=s->args;p;p=p->next){
        if(count==SIZE_MAX/sizeof(*ids)){
            fputs("pixellang: function call argument list is too large\n",stderr);
            w->failed=1;return;
        }
        count++;
    }
    if(count){
        ids=malloc(count*sizeof(*ids));
        if(!ids){
            fputs("pixellang: out of memory while generating function call\n",stderr);
            w->failed=1;return;
        }
    }
    /* Emit each complete argument before the next; save its actual result ID. */
    for(const ExprList *p=s->args;p;p=p->next)ids[i++]=expr(w,p->expr);
    indent(w);fprintf(w->out,"px_fn_%u(",s->function->id);
    for(size_t j=0;j<count;j++){if(j)fputs(", ",w->out);argname(w->out,ids[j]);}
    fputs(");\n",w->out);
    free(ids);
}
static void statements(Writer *w,const Stmt *seq){
    for(const Stmt *s=seq;s&&!w->failed;s=s->next){
        unsigned ids[5]={0};int i=0;unsigned v=0;
        switch(s->kind){
        case ST_FN:break;
        case ST_LET:v=expr(w,s->args->expr);indent(w);fprintf(w->out,"%s ",ctype(s->symbol->type));varname(w->out,s->symbol);fprintf(w->out," = px_t_%u;\n",v);break;
        case ST_ASSIGN:v=expr(w,s->args->expr);indent(w);varname(w->out,s->symbol);fprintf(w->out," = px_t_%u;\n",v);break;
        case ST_CALL:function_call(w,s);break;
        case ST_CIRCLE:case ST_RECT:case ST_LINE:{
            for(ExprList *p=s->args;p&&i<5;p=p->next)ids[i++]=expr(w,p->expr);
            indent(w);
            fprintf(w->out,"%s(",s->kind==ST_CIRCLE?"px_svg_circle":s->kind==ST_RECT?"px_svg_rect":"px_svg_line");
            for(int j=0;j<i;j++){if(j)fputs(", ",w->out);argname(w->out,ids[j]);}
            fputs(");\n",w->out);break;}
        case ST_BLOCK:indent(w);fputs("{\n",w->out);w->depth++;statements(w,s->body);w->depth--;indent(w);fputs("}\n",w->out);break;
        case ST_IF:v=expr(w,s->args->expr);indent(w);fprintf(w->out,"if (px_t_%u) {\n",v);
            w->depth++;statements(w,s->body);w->depth--;indent(w);fputs("}\n",w->out);
            if(s->otherwise){indent(w);fputs("else {\n",w->out);w->depth++;statements(w,s->otherwise);w->depth--;indent(w);fputs("}\n",w->out);}break;
        case ST_WHILE:indent(w);fputs("while (1) {\n",w->out);w->depth++;
            indent(w);fputs("px_tick();\n",w->out);v=expr(w,s->args->expr);indent(w);fprintf(w->out,"if (!px_t_%u) break;\n",v);
            statements(w,s->body);w->depth--;indent(w);fputs("}\n",w->out);break;
        case ST_ROTATE:case ST_SCALE:case ST_TRANSLATE:
            for(ExprList *p=s->args;p&&i<2;p=p->next)ids[i++]=expr(w,p->expr);
            indent(w);fprintf(w->out,"%s(",s->kind==ST_ROTATE?"px_svg_rotate":s->kind==ST_SCALE?"px_svg_scale":"px_svg_translate");
            for(int j=0;j<i;j++){if(j)fputs(", ",w->out);argname(w->out,ids[j]);}
            fputs(");\n",w->out);indent(w);fputs("{\n",w->out);w->depth++;statements(w,s->body);w->depth--;
            indent(w);fputs("}\n",w->out);indent(w);fputs("px_svg_end_group();\n",w->out);break;
        }
    }
}
static void signature(Writer *w,const FunctionSymbol *f){
    fprintf(w->out,"static void px_fn_%u(",f->id);
    const Param *p=f->definition->params;
    if(!p)fputs("void",w->out);
    for(;p;p=p->next){if(p!=f->definition->params)fputs(", ",w->out);
        fprintf(w->out,"%s ",ctype(p->symbol->type));varname(w->out,p->symbol);}
    fputc(')',w->out);
}
static void quote_c(FILE *out,const char *str){fputc('"',out);for(const unsigned char *s=(const unsigned char *)str;*s;s++){
    if(*s>=' '&&*s<=126&&*s!='"'&&*s!='\\')fputc(*s,out);else fprintf(out,"\\%03o",(unsigned)*s);
}fputc('"',out);}
int codegen_emit(const Program *p,FILE *output){
    Writer w={0};w.out=output;
    fputs("/* PixelLang-generated C11. Link with runtime/svg_runtime.c. */\n#include <stdint.h>\n#include \"svg_runtime.h\"\n\n",output);
    for(FunctionSymbol *f=p->functions;f;f=f->next){signature(&w,f);fputs(";\n",output);}
    if(p->functions)fputc('\n',output);
    for(FunctionSymbol *f=p->functions;f;f=f->next){signature(&w,f);fputs(" {\n",output);
        w.depth=1;indent(&w);fputs("px_call_enter();\n",output);statements(&w,f->definition->body);
        if(w.failed)return 1;
        indent(&w);fputs("px_call_leave();\n",output);fputs("}\n\n",output);
    }
    fputs("int main(void) {\n",output);w.depth=1;
    unsigned wd=expr(&w,p->width), ht=expr(&w,p->height);
    indent(&w);fprintf(output,"px_svg_begin(px_t_%u, px_t_%u);\n",wd,ht);
    if(p->background){unsigned bg=expr(&w,p->background);indent(&w);fprintf(output,"px_svg_background(px_t_%u);\n",bg);}
    statements(&w,p->body);
    if(w.failed)return 1;
    indent(&w);fputs("px_svg_save(",output);quote_c(output,p->save_path);fputs(");\n",output);
    indent(&w);fputs("return 0;\n}\n",output);
    return ferror(output)?1:0;
}
