#define _POSIX_C_SOURCE 200809L
#include "ast.h"
#include "ast_dot.h"
#include "codegen.h"
#include "parser_api.h"
#include "semantic.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static void usage(const char *name){fprintf(stderr,"Usage: %s INPUT.pxl -o OUTPUT.c [--ast-dot OUTPUT.dot]\n",name);}
/* Compare existing files and equivalent spellings of not-yet-created files. */
static int same_path(const char *a,const char *b){
    if(!strcmp(a,b))return 1;
    struct stat sa,sb;
    if(!stat(a,&sa)&&!stat(b,&sb)&&sa.st_dev==sb.st_dev&&sa.st_ino==sb.st_ino)return 1;
    char *acopy=strdup(a),*bcopy=strdup(b);
    if(!acopy||!bcopy){free(acopy);free(bcopy);fputs("pixellang: out of memory\n",stderr);return -1;}
    char *aslash=strrchr(acopy,'/'),*bslash=strrchr(bcopy,'/');
    const char *aname=aslash?aslash+1:acopy,*bname=bslash?bslash+1:bcopy;
    const char *aparent=".",*bparent=".";
    if(aslash){*aslash='\0';aparent=aslash==acopy?"/":acopy;}
    if(bslash){*bslash='\0';bparent=bslash==bcopy?"/":bcopy;}
    int same=!strcmp(aname,bname)&&!stat(aparent,&sa)&&!stat(bparent,&sb)&&
             sa.st_dev==sb.st_dev&&sa.st_ino==sb.st_ino;
    free(acopy);free(bcopy);return same;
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
    for(int i=1;i<argc;i++){
        if(!strcmp(argv[i],"-o") && i+1<argc){output=argv[++i];}
        else if(!strcmp(argv[i],"--ast-dot")){
            if(dot||i+1>=argc||argv[i+1][0]=='-'||!argv[i+1][0]){usage(argv[0]);return 2;}
            dot=argv[++i];
        }
        else if(argv[i][0]=='-'||input){usage(argv[0]);return 2;}
        else input=argv[i];
    }
    if(!input||!output){usage(argv[0]);return 2;}
    if(dot){
        int input_conflict=same_path(dot,input),output_conflict=same_path(dot,output);
        if(input_conflict<0||output_conflict<0)return 1;
        if(input_conflict||output_conflict){fputs("pixellang: AST output path conflicts with input or C output\n",stderr);return 2;}
    }
    FILE *in=fopen(input,"rb");if(!in){perror(input);return 1;}
    Program *p=NULL;int status=parse_file(in,input,&p);if(fclose(in)!=0){perror(input);status=1;}
    if(status||!p){program_free(p);return 1;}
    if(dot&&export_ast(p,dot)){program_free(p);return 1;}
    if(semantic_analyze(p,input)){program_free(p);return 1;}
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
