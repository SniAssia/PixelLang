#ifndef PIXELLANG_PARSER_API_H
#define PIXELLANG_PARSER_API_H
#include <stdio.h>
#include "ast.h"
/* The caller owns input and receives an owned AST only on success. */
int parse_file(FILE *input, const char *filename, Program **out);
void lexer_error(Location loc, const char *message);
#endif
