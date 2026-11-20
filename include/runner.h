#ifndef PIXELLANG_RUNNER_H
#define PIXELLANG_RUNNER_H
#include "ast.h"
/* Run a checked program in the caller's directory. 3 means preview failure. */
int run_program(const Program *program,const char *compiler_path,int preview);
#endif
