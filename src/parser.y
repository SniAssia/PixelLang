%{
#include <stdio.h>
#include <stdlib.h>
#include "parser_api.h"

int yylex(void);
void yyerror(Program **out, const char *message);
extern FILE *yyin;
void yyrestart(FILE *input_file);
void lexer_reset(void);
int lexer_has_error(void);
static const char *current_filename = "<input>";
#define LOC(position) ((Location){(position).first_line, (position).first_column})
%}

%code requires {
#include <stdint.h>
#include "ast.h"
}
%define parse.error detailed
%locations
%parse-param { Program **out }

%union {
    int32_t integer;
    double floating;
    char *string;
    Expr *expr;
    ExprList *exprs;
    Stmt *stmt;
    Param *param;
    Program *program;
}

%token CANVAS BACKGROUND SAVE CIRCLE RECT LINE LET IF ELSE WHILE FN
%token ROTATE SCALE TRANSLATE RGB TRUE FALSE FOR RETURN STRUCT
%token <string> IDENT STRING
%token <integer> INT_LITERAL COLOR_LITERAL
%token <floating> FLOAT_LITERAL
%token EQ NE LE GE AND OR INVALID
%type <expr> expr opt_background
%type <exprs> opt_args args
%type <stmt> top_items top_item structure function statement block statements for_init for_step
%type <param> opt_params params parameter fields
%type <string> opt_return
%destructor { free($$); } <string>
%destructor { ast_expr_free($$); } <expr>
%destructor { ast_args_free($$); } <exprs>
%destructor { ast_stmt_free($$); } <stmt>
%destructor { ast_params_free($$); } <param>

%left OR
%left AND
%left EQ NE
%left '<' '>' LE GE
%left '+' '-'
%left '*' '/' '%'
%precedence IF_WITHOUT_ELSE
%precedence ELSE
%precedence UMINUS UNOT
%left '[' '.'

%start program
%%
program:
    CANVAS '(' expr ',' expr ')' ';' opt_background top_items SAVE '(' STRING ')' ';'
        { *out = ast_program($3,$5,$8,$9,$12,LOC(@1)); }
    ;

opt_background:
      %empty { $$=NULL; }
    | BACKGROUND '(' expr ')' ';' { $$=$3; }
    ;

top_items:
      %empty { $$=NULL; }
    | top_items top_item { $$=ast_stmt_append($1,$2); }
    ;
top_item:
      statement { $$=$1; }
    | function { $$=$1; }
    | structure { $$=$1; }
    ;
structure: STRUCT IDENT '{' fields '}' { $$=ast_stmt(ST_STRUCT,LOC(@1)); $$->name=$2; $$->params=$4; };
fields: %empty { $$=NULL; } | fields parameter ';' { $$=ast_param_append($1,$2); };
function:
    FN IDENT '(' opt_params ')' opt_return block
        { $$=ast_stmt(ST_FN,LOC(@1)); $$->name=$2; $$->params=$4; $$->return_type=$6; $$->body=$7; }
    ;
opt_return: %empty { $$=NULL; } | ':' IDENT { $$=$2; };
opt_params:
      %empty { $$=NULL; }
    | params { $$=$1; }
    ;
params:
      parameter { $$=$1; }
    | params ',' parameter { $$=ast_param_append($1,$3); }
    ;
parameter:
    IDENT ':' IDENT { $$=ast_param($1,$3,LOC(@1)); }
    ;
block:
    '{' statements '}' { $$=$2; }
    ;
statements:
      %empty { $$=NULL; }
    | statements statement { $$=ast_stmt_append($1,$2); }
    ;
statement:
      LET IDENT '=' expr ';'
        { $$=ast_stmt(ST_LET,LOC(@1)); $$->name=$2; $$->args=ast_arg($4); }
    | IDENT '=' expr ';'
        { $$=ast_stmt(ST_ASSIGN,LOC(@1)); $$->name=$1; $$->args=ast_arg($3); }
    | IDENT '(' opt_args ')' ';'
        { $$=ast_stmt(ST_CALL,LOC(@1)); $$->name=$1; $$->args=$3; }
    | IDENT '(' opt_args ')' block
        { $$=ast_stmt(ST_GROUP,LOC(@1)); $$->name=$1; $$->args=$3; $$->body=$5; }
    | RETURN expr ';' { $$=ast_stmt(ST_RETURN,LOC(@1)); $$->args=ast_arg($2); }
    | FOR '(' for_init ';' expr ';' for_step ')' block
        { $$=ast_stmt(ST_FOR,LOC(@1)); $$->init=$3; $$->args=ast_arg($5); $$->step=$7; $$->body=$9; }
    | IDENT '.' IDENT '=' expr ';' { $$=ast_stmt(ST_FIELD_ASSIGN,LOC(@1)); $$->name=$1; $$->field_name=$3; $$->args=ast_arg($5); }
    | IDENT '[' expr ']' '=' expr ';'
        { $$=ast_stmt(ST_INDEX_ASSIGN,LOC(@1)); $$->name=$1; $$->args=ast_args_append(ast_arg($3),$6); }
    | CIRCLE '(' opt_args ')' ';'
        { $$=ast_stmt(ST_CIRCLE,LOC(@1)); $$->args=$3; }
    | RECT '(' opt_args ')' ';'
        { $$=ast_stmt(ST_RECT,LOC(@1)); $$->args=$3; }
    | LINE '(' opt_args ')' ';'
        { $$=ast_stmt(ST_LINE,LOC(@1)); $$->args=$3; }
    | IF '(' expr ')' block %prec IF_WITHOUT_ELSE
        { $$=ast_stmt(ST_IF,LOC(@1)); $$->args=ast_arg($3); $$->body=$5; }
    | IF '(' expr ')' block ELSE block
        { $$=ast_stmt(ST_IF,LOC(@1)); $$->args=ast_arg($3); $$->body=$5; $$->otherwise=$7; }
    | WHILE '(' expr ')' block
        { $$=ast_stmt(ST_WHILE,LOC(@1)); $$->args=ast_arg($3); $$->body=$5; }
    | ROTATE '(' opt_args ')' block
        { $$=ast_stmt(ST_ROTATE,LOC(@1)); $$->args=$3; $$->body=$5; }
    | SCALE '(' opt_args ')' block
        { $$=ast_stmt(ST_SCALE,LOC(@1)); $$->args=$3; $$->body=$5; }
    | TRANSLATE '(' opt_args ')' block
        { $$=ast_stmt(ST_TRANSLATE,LOC(@1)); $$->args=$3; $$->body=$5; }
    | block
        { $$=ast_stmt(ST_BLOCK,LOC(@1)); $$->body=$1; }
    ;
for_init: LET IDENT '=' expr { $$=ast_stmt(ST_LET,LOC(@1)); $$->name=$2; $$->args=ast_arg($4); };
for_step: IDENT '=' expr { $$=ast_stmt(ST_ASSIGN,LOC(@1)); $$->name=$1; $$->args=ast_arg($3); };
opt_args:
      %empty { $$=NULL; }
    | args { $$=$1; }
    ;
args:
      expr { $$=ast_arg($1); }
    | args ',' expr { $$=ast_args_append($1,$3); }
    ;
expr:
      INT_LITERAL { $$=ast_int($1,LOC(@1)); }
    | FLOAT_LITERAL { $$=ast_float($1,LOC(@1)); }
    | COLOR_LITERAL { $$=ast_color($1,LOC(@1)); }
    | TRUE { $$=ast_bool(1,LOC(@1)); }
    | FALSE { $$=ast_bool(0,LOC(@1)); }
    | IDENT { $$=ast_var($1,LOC(@1)); }
    | STRING { $$=ast_expr(EX_STRING,LOC(@1)); $$->name=$1; }
    | IDENT '(' opt_args ')' { $$=ast_expr(EX_CALL,LOC(@1)); $$->name=$1; $$->args=$3; }
    | '[' args ']' { $$=ast_expr(EX_ARRAY,LOC(@1)); $$->args=$2; }
    | expr '[' expr ']' %prec '[' { $$=ast_expr(EX_INDEX,LOC(@2)); $$->left=$1; $$->right=$3; }
    | expr '.' IDENT %prec '.' { $$=ast_expr(EX_FIELD,LOC(@2)); $$->left=$1; $$->name=$3; }
    | RGB '(' opt_args ')' { $$=ast_rgb($3,LOC(@1)); }
    | '(' expr ')' { $$=$2; }
    | '-' expr %prec UMINUS { $$=ast_unary(OP_NEG,$2,LOC(@1)); }
    | '!' expr %prec UNOT { $$=ast_unary(OP_NOT,$2,LOC(@1)); }
    | expr '+' expr { $$=ast_binary(OP_ADD,$1,$3,LOC(@2)); }
    | expr '-' expr { $$=ast_binary(OP_SUB,$1,$3,LOC(@2)); }
    | expr '*' expr { $$=ast_binary(OP_MUL,$1,$3,LOC(@2)); }
    | expr '/' expr { $$=ast_binary(OP_DIV,$1,$3,LOC(@2)); }
    | expr '%' expr { $$=ast_binary(OP_MOD,$1,$3,LOC(@2)); }
    | expr EQ expr { $$=ast_binary(OP_EQ,$1,$3,LOC(@2)); }
    | expr NE expr { $$=ast_binary(OP_NE,$1,$3,LOC(@2)); }
    | expr '<' expr { $$=ast_binary(OP_LT,$1,$3,LOC(@2)); }
    | expr LE expr { $$=ast_binary(OP_LE,$1,$3,LOC(@2)); }
    | expr '>' expr { $$=ast_binary(OP_GT,$1,$3,LOC(@2)); }
    | expr GE expr { $$=ast_binary(OP_GE,$1,$3,LOC(@2)); }
    | expr AND expr { $$=ast_binary(OP_AND,$1,$3,LOC(@2)); }
    | expr OR expr { $$=ast_binary(OP_OR,$1,$3,LOC(@2)); }
    ;
%%
void yyerror(Program **out, const char *message) {
    (void)out;
    if (!lexer_has_error())
        fprintf(stderr, "%s:%d:%d: syntax error: %s\n", current_filename, yylloc.first_line, yylloc.first_column, message);
}
int parse_file(FILE *input,const char *filename,Program **out) {
    if(!input || !out)return 1;
    *out=NULL;
    current_filename=filename?filename:"<input>";
    yyrestart(input);
    lexer_reset();
    int result=yyparse(out);
    if(result || lexer_has_error()){
        if(*out){program_free(*out);*out=NULL;}
        return 1;
    }
    return *out?0:1;
}
const char *parser_current_filename(void){return current_filename;}
