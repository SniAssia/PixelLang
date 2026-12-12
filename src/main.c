#define _POSIX_C_SOURCE 200809L
#include "ast.h"
#include "codegen.h"
#include "parser_api.h"
#include "semantic.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void ast_dump(const Program *,FILE *);
static void usage(const char *name){fprintf(stderr,"Usage: %s INPUT.pxl -o OUTPUT.c [--ast]\n",name);}
int main(int argc,char **argv){
    const char *input=NULL,*output=NULL;int dump=0;
    for(int i=1;i<argc;i++){
        if(!strcmp(argv[i],"--ast"))dump=1;
        else if(!strcmp(argv[i],"-o") && i+1<argc){output=argv[++i];}
        else if(argv[i][0]=='-'||input){usage(argv[0]);return 2;}
        else input=argv[i];
    }
    if(!input||!output){usage(argv[0]);return 2;}
    FILE *in=fopen(input,"rb");if(!in){perror(input);return 1;}
    Program *p=NULL;int status=parse_file(in,input,&p);if(fclose(in)!=0){perror(input);status=1;}
    if(status||!p){program_free(p);return 1;}
    if(semantic_analyze(p,input)){program_free(p);return 1;}
    if(dump)ast_dump(p,stdout);
    size_t n=strlen(output)+20;char *stage=malloc(n);if(!stage){program_free(p);fputs("out of memory\n",stderr);return 1;}
    snprintf(stage,n,"%s.tmpXXXXXX",output);
    int fd=mkstemp(stage);if(fd<0){perror(output);free(stage);program_free(p);return 1;}
    FILE *out=fdopen(fd,"w");if(!out){perror(stage);close(fd);unlink(stage);free(stage);program_free(p);return 1;}
    status=codegen_emit(p,out);
    if(fclose(out)!=0)status=1;
    if(!status && rename(stage,output)!=0){perror(output);status=1;}
    if(status){fprintf(stderr,"pixellang: failed to emit '%s'\n",output);unlink(stage);}
    free(stage);program_free(p);return status?1:0;
}
