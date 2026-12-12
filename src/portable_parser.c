/* Portable recursive-descent frontend for the same grammar as parser.y.
 * Builds the original C AST; the semantic analyzer/code generator are shared. */
#include "parser_api.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <setjmp.h>
#include <stdlib.h>
#include <string.h>

enum { END=0, ID=256, STR, INTEGER, FLOATING, COLOR, TRUE_T, FALSE_T, EQ_T,NE_T,LE_T,GE_T,AND_T,OR_T,CANVAS_T,BG_T,SAVE_T,LET_T,IF_T,ELSE_T,WHILE_T,FN_T,FOR_T,RETURN_T,STRUCT_T };
typedef struct {char *source;size_t pos;int line,col,tok;Location loc;char *value;int32_t integer;double floating;const char *file;jmp_buf error;unsigned depth;} Parser;
static void error(Parser *p,const char *stage,const char *msg){fprintf(stderr,"%s:%d:%d: %s error: %s\n",p->file,p->loc.line,p->loc.column,stage,msg);longjmp(p->error,1);}
static int peek(Parser *p){return (unsigned char)p->source[p->pos];}
static int take(Parser *p){int c=peek(p);if(c){p->pos++;if(c=='\n'){p->line++;p->col=1;}else p->col++;}return c;}
static char *slice(Parser *p,size_t a,size_t b){char *s=malloc(b-a+1);if(!s)error(p,"lexical","out of memory");memcpy(s,p->source+a,b-a);s[b-a]=0;return s;}
static void next(Parser *p){free(p->value);p->value=NULL;for(;;){while(isspace(peek(p)))take(p);if(peek(p)=='/'&&p->source[p->pos+1]=='/'){while(peek(p)&&peek(p)!='\n')take(p);continue;}if(peek(p)=='/'&&p->source[p->pos+1]=='*'){p->loc=(Location){p->line,p->col};take(p);take(p);while(peek(p)&&!(peek(p)=='*'&&p->source[p->pos+1]=='/'))take(p);if(!peek(p))error(p,"lexical","unterminated block comment");take(p);take(p);continue;}break;}
 p->loc=(Location){p->line,p->col};size_t a=p->pos;int c=take(p);p->tok=c;if(!c)return;
 if(isalpha(c)||c=='_'){while(isalnum(peek(p))||peek(p)=='_')take(p);p->value=slice(p,a,p->pos);p->tok=ID;
 struct {const char *s;int t;} keys[]={{"canvas",CANVAS_T},{"background",BG_T},{"save",SAVE_T},{"let",LET_T},{"if",IF_T},{"else",ELSE_T},{"while",WHILE_T},{"fn",FN_T},{"function",FN_T},{"for",FOR_T},{"return",RETURN_T},{"struct",STRUCT_T},{"true",TRUE_T},{"false",FALSE_T}};for(size_t i=0;i<sizeof(keys)/sizeof(*keys);i++)if(!strcmp(p->value,keys[i].s)){p->tok=keys[i].t;return;}
 struct {const char *s;int32_t v;} colors[]={{"BLACK",0},{"WHITE",0xffffff},{"RED",0xff0000},{"GREEN",0xff00},{"BLUE",0xff},{"YELLOW",0xffff00},{"CYAN",0xffff},{"MAGENTA",0xff00ff},{"ORANGE",0xffa500},{"PURPLE",0x800080},{"PINK",0xffc0cb},{"GRAY",0x808080}};for(size_t i=0;i<sizeof(colors)/sizeof(*colors);i++)if(!strcmp(p->value,colors[i].s)){p->tok=COLOR;p->integer=colors[i].v;return;}return;}
 if(isdigit(c)){while(isdigit(peek(p)))take(p);int isfloat=peek(p)=='.'&&isdigit((unsigned char)p->source[p->pos+1]);if(isfloat){take(p);while(isdigit(peek(p)))take(p);}if(isalpha(peek(p))||peek(p)=='_')error(p,"lexical","invalid numeric literal");p->value=slice(p,a,p->pos);errno=0;if(isfloat){p->floating=strtod(p->value,NULL);if(errno||!isfinite(p->floating))error(p,"lexical","float literal out of range");p->tok=FLOATING;}else{long long n=strtoll(p->value,NULL,10);if(errno||n>INT32_MAX)error(p,"lexical","integer literal exceeds signed 32-bit range");p->integer=(int32_t)n;p->tok=INTEGER;}return;}
 if(c=='"'){a=p->pos;while(peek(p)&&peek(p)!='"'&&peek(p)!='\n'&&peek(p)!='\r'&&peek(p)!='\\')take(p);if(peek(p)!='"')error(p,"lexical","unterminated string or unsupported escape");p->value=slice(p,a,p->pos);take(p);p->tok=STR;return;}
 if(c=='='&&peek(p)=='='){take(p);p->tok=EQ_T;}else if(c=='!'&&peek(p)=='='){take(p);p->tok=NE_T;}else if(c=='<'&&peek(p)=='='){take(p);p->tok=LE_T;}else if(c=='>'&&peek(p)=='='){take(p);p->tok=GE_T;}else if(c=='&'&&peek(p)=='&'){take(p);p->tok=AND_T;}else if(c=='|'&&peek(p)=='|'){take(p);p->tok=OR_T;}else if(!strchr("(){}[];,:.=+*/%<>!-",c))error(p,"lexical","unexpected character");
}
static int accept(Parser *p,int t){if(p->tok!=t)return 0;next(p);return 1;}
static void expect(Parser *p,int t){if(!accept(p,t)){char msg[80];if(t<128&&t>0)snprintf(msg,sizeof msg,"expected '%c'",t);else snprintf(msg,sizeof msg,"unexpected token, expected grammar element %d",t);error(p,"syntax",msg);}}
static char *name(Parser *p,int t){if(p->tok!=t)error(p,"syntax",t==ID?"expected identifier":"expected string");char *s=ast_strdup(p->value);next(p);return s;}
static Expr *expression(Parser *p,int min);
static ExprList *args(Parser *p,int close){ExprList *a=NULL;if(p->tok==close)return a;do{a=ast_args_append(a,expression(p,1));}while(accept(p,','));return a;}
static Expr *primary(Parser *p){Location l=p->loc;Expr *e=NULL;int t=p->tok;if(t==INTEGER||t==COLOR||t==FLOATING||t==TRUE_T||t==FALSE_T){e=t==INTEGER?ast_int(p->integer,l):t==COLOR?ast_color(p->integer,l):t==FLOATING?ast_float(p->floating,l):ast_bool(t==TRUE_T,l);next(p);}else if(t==STR){e=ast_expr(EX_STRING,l);e->name=name(p,STR);}else if(t==ID){char *s=name(p,ID);if(accept(p,'(')){ExprList *a=args(p,')');expect(p,')');if(!strcmp(s,"rgb")){e=ast_rgb(a,l);free(s);}else{e=ast_expr(EX_CALL,l);e->name=s;e->args=a;}}else e=ast_var(s,l);}else if(accept(p,'(')){e=expression(p,1);expect(p,')');}else if(accept(p,'[')){e=ast_expr(EX_ARRAY,l);e->args=args(p,']');if(!e->args)error(p,"syntax","empty array literal");expect(p,']');}else if(t=='-'||t=='!'){next(p);e=ast_unary(t=='-'?OP_NEG:OP_NOT,expression(p,7),l);}else error(p,"syntax","expected expression");
 for(;;){if(accept(p,'[')){Expr *n=ast_expr(EX_INDEX,l);n->left=e;n->right=expression(p,1);expect(p,']');e=n;}else if(accept(p,'.')){Expr *n=ast_expr(EX_FIELD,l);n->left=e;n->name=name(p,ID);e=n;}else break;}return e;}
static int precedence(int t,Op *op){switch(t){case OR_T:*op=OP_OR;return 1;case AND_T:*op=OP_AND;return 2;case EQ_T:*op=OP_EQ;return 3;case NE_T:*op=OP_NE;return 3;case '<':*op=OP_LT;return 4;case '>':*op=OP_GT;return 4;case LE_T:*op=OP_LE;return 4;case GE_T:*op=OP_GE;return 4;case '+':*op=OP_ADD;return 5;case '-':*op=OP_SUB;return 5;case '*':*op=OP_MUL;return 6;case '/':*op=OP_DIV;return 6;case '%':*op=OP_MOD;return 6;default:return 0;}}
static Expr *expression(Parser *p,int min){if(++p->depth>256)error(p,"syntax","expression nesting limit exceeded");Expr *e=primary(p);for(;;){Op op=OP_ADD;int n=precedence(p->tok,&op);if(n<min)break;Location l=p->loc;next(p);e=ast_binary(op,e,expression(p,n+1),l);}p->depth--;return e;}
static Stmt *statement(Parser *p,int top);
static Stmt *block(Parser *p){if(++p->depth>256)error(p,"syntax","block nesting limit exceeded");expect(p,'{');Stmt *s=NULL;while(p->tok!='}')s=ast_stmt_append(s,statement(p,0));expect(p,'}');p->depth--;return s;}
static Stmt *binding(Parser *p,int let){Location l=p->loc;if(let)expect(p,LET_T);Stmt *s=ast_stmt(let?ST_LET:ST_ASSIGN,l);s->name=name(p,ID);expect(p,'=');s->args=ast_arg(expression(p,1));return s;}
static Stmt *statement(Parser *p,int top){Location l=p->loc;Stmt *s=NULL;int t=p->tok;
 if(t==LET_T){s=binding(p,1);expect(p,';');return s;}
 if(t==STRUCT_T&&top){next(p);s=ast_stmt(ST_STRUCT,l);s->name=name(p,ID);expect(p,'{');while(p->tok!='}'){Location pl=p->loc;char *n=name(p,ID);expect(p,':');char *ty=name(p,ID);expect(p,';');s->params=ast_param_append(s->params,ast_param(n,ty,pl));}expect(p,'}');return s;}
 if(t==FN_T&&top){next(p);s=ast_stmt(ST_FN,l);s->name=name(p,ID);expect(p,'(');if(p->tok!=')')do{Location pl=p->loc;char *n=name(p,ID);expect(p,':');char *ty=name(p,ID);s->params=ast_param_append(s->params,ast_param(n,ty,pl));}while(accept(p,','));expect(p,')');if(accept(p,':'))s->return_type=name(p,ID);s->body=block(p);return s;}
 if(t==IF_T||t==WHILE_T){next(p);s=ast_stmt(t==IF_T?ST_IF:ST_WHILE,l);expect(p,'(');s->args=ast_arg(expression(p,1));expect(p,')');s->body=block(p);if(t==IF_T&&accept(p,ELSE_T))s->otherwise=block(p);return s;}
 if(accept(p,FOR_T)){s=ast_stmt(ST_FOR,l);expect(p,'(');s->init=binding(p,1);expect(p,';');s->args=ast_arg(expression(p,1));expect(p,';');s->step=binding(p,0);expect(p,')');s->body=block(p);return s;}
 if(accept(p,RETURN_T)){s=ast_stmt(ST_RETURN,l);s->args=ast_arg(expression(p,1));expect(p,';');return s;}
 if(t=='{'){s=ast_stmt(ST_BLOCK,l);s->body=block(p);return s;}
 if(t==ID){char *n=name(p,ID);if(accept(p,'=')){s=ast_stmt(ST_ASSIGN,l);s->args=ast_arg(expression(p,1));expect(p,';');}else if(accept(p,'.')){s=ast_stmt(ST_FIELD_ASSIGN,l);s->field_name=name(p,ID);expect(p,'=');s->args=ast_arg(expression(p,1));expect(p,';');}else if(accept(p,'[')){s=ast_stmt(ST_INDEX_ASSIGN,l);s->args=ast_arg(expression(p,1));expect(p,']');expect(p,'=');s->args=ast_args_append(s->args,expression(p,1));expect(p,';');}else{expect(p,'(');ExprList *a=args(p,')');expect(p,')');if(p->tok=='{'){s=ast_stmt(ST_GROUP,l);s->body=block(p);}else{s=ast_stmt(ST_CALL,l);expect(p,';');}s->args=a;}s->name=n;return s;}
 error(p,"syntax","expected statement");return NULL;
}
int parse_file(FILE *input,const char *filename,Program **out){*out=NULL;Parser *p=calloc(1,sizeof *p);if(!p)return 1;p->file=filename?filename:"<input>";p->line=p->col=1;size_t cap=4096,n=0;p->source=malloc(cap);if(!p->source){free(p);return 1;}int c;while((c=fgetc(input))!=EOF){if(n>=2*1024*1024||c==0){fprintf(stderr,"%s:1:1: lexical error: invalid or oversized input\n",p->file);free(p->source);free(p);return 1;}if(n+1==cap){cap*=2;char *s=realloc(p->source,cap);if(!s){free(p->source);free(p);return 1;}p->source=s;}p->source[n++]=(char)c;}p->source[n]=0;
 if(setjmp(p->error)){free(p->value);free(p->source);free(p);return 1;}next(p);Location l=p->loc;expect(p,CANVAS_T);expect(p,'(');Expr *w=expression(p,1);expect(p,',');Expr *h=expression(p,1);expect(p,')');expect(p,';');Expr *bg=NULL;if(accept(p,BG_T)){expect(p,'(');bg=expression(p,1);expect(p,')');expect(p,';');}Stmt *body=NULL;while(p->tok!=SAVE_T)body=ast_stmt_append(body,statement(p,1));expect(p,SAVE_T);expect(p,'(');char *save=name(p,STR);expect(p,')');expect(p,';');if(p->tok!=END)error(p,"syntax","nothing allowed after save");*out=ast_program(w,h,bg,body,save,l);free(p->value);free(p->source);free(p);return 0;}
