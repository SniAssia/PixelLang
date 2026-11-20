#ifndef PIXELLANG_AST_DOT_H
#define PIXELLANG_AST_DOT_H
#include "ast.h"
#include <stdio.h>

/* Export syntax only; accepts a parsed AST before semantic analysis.
   Does not mutate the AST or follow symbol links. Returns nonzero on I/O error. */
int ast_dot_emit(const Program *program, FILE *output);
#endif
