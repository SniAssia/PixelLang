%option noyywrap nounput noinput nodefault
%x COMMENT
%{
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "parser.tab.h"
#include "parser_api.h"

static int current_line=1, current_column=1;
static int comment_line=1,comment_col=1;
static int lexical_failed=0;
extern const char *parser_current_filename(void);
static void advance_location(const char *text, int size){
    yylloc.first_line=current_line;
    yylloc.first_column=current_column;
    for(int i=0;i<size;i++){
        if(text[i]=='\n'){current_line++;current_column=1;}
        else current_column++;
    }
    yylloc.last_line=current_line;
    yylloc.last_column=current_column-1;
}
#define YY_USER_ACTION advance_location(yytext,yyleng);
static char *string_value(const char *text, int size){
    char *s=malloc((size_t)size+1u);
    if(!s){fputs("pixellang: out of memory\n",stderr);exit(2);}
    memcpy(s,text,(size_t)size);s[size]='\0';return s;
}
static int keyword_or_identifier(const char *s){
    struct Keyword {const char *name;int token;};
    static const struct Keyword keys[]={
        {"canvas",CANVAS},{"background",BACKGROUND},{"save",SAVE},
        {"circle",CIRCLE},{"rect",RECT},{"line",LINE},{"let",LET},
        {"struct",STRUCT},{"for",FOR},{"return",RETURN},{"if",IF},{"else",ELSE},{"while",WHILE},{"fn",FN},{"function",FN},
        {"rotate",ROTATE},{"scale",SCALE},{"translate",TRANSLATE},
        {"rgb",RGB},{"true",TRUE},{"false",FALSE}
    };
    for(size_t i=0;i<sizeof(keys)/sizeof(keys[0]);i++)if(!strcmp(s,keys[i].name))return keys[i].token;
    struct Palette {const char *name;int32_t color;};
    static const struct Palette palette[]={
        {"BLACK",0x000000},{"WHITE",0xFFFFFF},{"RED",0xFF0000},
        {"GREEN",0x00FF00},{"BLUE",0x0000FF},{"YELLOW",0xFFFF00},
        {"CYAN",0x00FFFF},{"MAGENTA",0xFF00FF},{"ORANGE",0xFFA500},
        {"PURPLE",0x800080},{"PINK",0xFFC0CB},{"GRAY",0x808080}
    };
    for(size_t i=0;i<sizeof(palette)/sizeof(palette[0]);i++)if(!strcmp(s,palette[i].name)){
        yylval.integer=palette[i].color;return COLOR_LITERAL;
    }
    yylval.string=ast_strdup(s);return IDENT;
}
void lexer_error(Location loc,const char *message){
    if(lexical_failed)return;
    lexical_failed=1;
    fprintf(stderr,"%s:%d:%d: lexical error: %s\n",parser_current_filename(),loc.line,loc.column,message);
}
#define FAIL(message) do {lexer_error((Location){yylloc.first_line, yylloc.first_column},message);return INVALID;}while(0)
%}
DIGIT [0-9]
ID [a-zA-Z_][a-zA-Z0-9_]*
%%
[ \t\r\n]+          { /* locations updated by YY_USER_ACTION */ }
"//"[^\n]*         { /* line comment */ }
"/*"                { comment_line=yylloc.first_line;comment_col=yylloc.first_column;BEGIN(COMMENT); }
<COMMENT>"*/"       { BEGIN(INITIAL); }
<COMMENT>[^*\n]+    { }
<COMMENT>"*"+[^*/\n]* { }
<COMMENT>\n         { }
<COMMENT><<EOF>>    { lexer_error((Location){comment_line,comment_col},"unterminated block comment");return INVALID; }
"\""[^\"\\\r\n]*"\""   { yylval.string=string_value(yytext+1,yyleng-2);return STRING; }
"\""[^\"\r\n]*    { FAIL("unterminated string literal or unsupported escape"); }
{DIGIT}+(\.{DIGIT}+)?{ID} { FAIL("invalid numeric literal"); }
{DIGIT}+\.{DIGIT}+  { errno=0;double v=strtod(yytext,NULL);if(errno==ERANGE||!isfinite(v))FAIL("float literal is out of range");yylval.floating=v;return FLOAT_LITERAL; }
{DIGIT}+            { errno=0;long long v=strtoll(yytext,NULL,10);if(errno==ERANGE||v>INT32_MAX)FAIL("integer literal exceeds signed 32-bit range");yylval.integer=(int32_t)v;return INT_LITERAL; }
{ID}                { return keyword_or_identifier(yytext); }
"=="                { return EQ; }
"!="                { return NE; }
"<="                { return LE; }
">="                { return GE; }
"&&"                { return AND; }
"||"                { return OR; }
[(){}\[\].;,:=+*/%<>!-]   { return yytext[0]; }
.                   { FAIL("unexpected character"); }
<<EOF>>             { yylloc.first_line=current_line; yylloc.last_line=current_line; yylloc.first_column=current_column; yylloc.last_column=current_column; return 0; }
%%
void lexer_reset(void){current_line=1;current_column=1;comment_line=1;comment_col=1;lexical_failed=0;BEGIN(INITIAL);}
int lexer_has_error(void){return lexical_failed;}
