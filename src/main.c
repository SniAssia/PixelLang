#define _POSIX_C_SOURCE 200809L
#include "ast.h"
#include "ast_dot.h"
#include "codegen.h"
#include "parser_api.h"
#include "semantic.h"
#include "runner.h"
#include "paths.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static void usage(const char *name){fprintf(stderr,"Usage: %s INPUT.pxl [-o OUTPUT.c | --no-preview] [--ast-dot OUTPUT.dot]\n",name);}
static int conflict(const char *a,const char *b,const char *kind){
    if(!a||!b)return 0;
    int same=paths_same(a,b);
    if(same<0){perror("pixellang: resolving output paths");return 1;}
    if(same)fprintf(stderr,"pixellang: %s output path conflicts with protected input or output\n",kind);
    return same;
}
static int export_ast(const Program *p,const char *path){
    size_t length=strlen(path);
    if(length>SIZE_MAX-20){fputs("pixellang: AST output path is too long\n",stderr);return 1;}
    char *stage=malloc(length+20);
    if(!stage){fputs("pixellang: out of memory\n",stderr);return 1;}
    snprintf(stage,length+20,"%s.tmpXXXXXX",path);
    int fd=mkstemp(stage),status=1;
    if(fd<0)perror(path);
    else{
        FILE *out=fdopen(fd,"w");
        if(!out){perror(path);close(fd);}
        else{
            status=ast_dot_emit(p,out);
            if(fclose(out)!=0)status=1;
            if(!status&&rename(stage,path)!=0){perror(path);status=1;}
        }
        if(status)unlink(stage);
    }
    if(status)fprintf(stderr,"pixellang: failed to emit AST '%s'\n",path);
    free(stage);return status;
}
int main(int argc,char **argv){
    const char *input=NULL,*output=NULL,*dot=NULL;
    int no_preview=0;
    for(int i=1;i<argc;i++){
        if(!strcmp(argv[i],"-o") && i+1<argc){output=argv[++i];}
        else if(!strcmp(argv[i],"--no-preview")){no_preview=1;}
        else if(!strcmp(argv[i],"--ast-dot")){
            if(dot||i+1>=argc||argv[i+1][0]=='-'||!argv[i+1][0]){usage(argv[0]);return 2;}
            dot=argv[++i];
        }
        else if(argv[i][0]=='-'||input){usage(argv[0]);return 2;}
        else input=argv[i];
    }
    if(!input||(output&&no_preview)){usage(argv[0]);return 2;}
    if(conflict(output,input,"C")||conflict(dot,input,"AST")||conflict(dot,output,"AST"))return 2;
    FILE *in=fopen(input,"rb");if(!in){perror(input);return 1;}
    Program *p=NULL;int status=parse_file(in,input,&p);if(fclose(in)!=0){perror(input);status=1;}
    if(status||!p){program_free(p);return 1;}
    if(conflict(p->save_path,input,"SVG")||conflict(p->save_path,output,"SVG")||
       conflict(p->save_path,dot,"SVG")){
        program_free(p);return 2;
    }
    if(dot&&export_ast(p,dot)){program_free(p);return 1;}
    if(semantic_analyze(p,input)){program_free(p);return 1;}
    if(!output){status=run_program(p,argv[0],!no_preview);program_free(p);return status;}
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
