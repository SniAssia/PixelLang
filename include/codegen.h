#ifndef PIXELLANG_CODEGEN_H
#define PIXELLANG_CODEGEN_H
#include "ast.h"
#include <stdio.h>
/* Return nonzero if the C output could not be written. AST must be checked first. */
int codegen_emit(const Program *program, FILE *output);
#endif
