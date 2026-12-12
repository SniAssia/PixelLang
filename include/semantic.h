#ifndef PIXELLANG_SEMANTIC_H
#define PIXELLANG_SEMANTIC_H
#include "ast.h"
struct Symbol { char *name; Type type; unsigned id; Symbol *next; };
struct FunctionSymbol { char *name; unsigned id; Type result; Stmt *definition; FunctionSymbol *next; };
/* Nonzero on type/scope/function errors; diagnostics: filename:line:column. */
int semantic_analyze(Program *program, const char *filename);
void semantic_symbols_free(Program *program);
#endif
