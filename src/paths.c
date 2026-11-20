#define _XOPEN_SOURCE 700
#include "paths.h"
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static char *combine(const char *parent,const char *name){
    size_t a=strlen(parent),b=strlen(name);
    if(a>SIZE_MAX-2||b>SIZE_MAX-a-2){errno=ENOMEM;return NULL;}
    char *result=malloc(a+b+2);
    if(result)snprintf(result,a+b+2,"%s/%s",parent,name);
    return result;
}
static char *normalized(const char *path,unsigned depth){
    if(depth>40){errno=ELOOP;return NULL;}
    char *resolved=realpath(path,NULL);
    if(resolved)return resolved;
    if(errno==ENOMEM)return NULL;
    char *copy=strdup(path);
    if(!copy)return NULL;
    char *slash=strrchr(copy,'/');
    const char *name=slash?slash+1:copy,*parent=".";
    if(slash){*slash='\0';parent=slash==copy?"/":copy;}
    struct stat info;
    if(!lstat(path,&info)&&S_ISLNK(info.st_mode)){
        /* realpath cannot resolve a dangling final symlink; follow its target
           explicitly so it cannot alias a not-yet-created protected output. */
        size_t size=256;
        for(;;){
            char *target=malloc(size+1);
            if(!target){free(copy);return NULL;}
            ssize_t length=readlink(path,target,size);
            if(length<0){int error=errno;free(target);free(copy);errno=error;return NULL;}
            if((size_t)length==size){
                free(target);
                if(size>(SIZE_MAX-1)/2){free(copy);errno=ENOMEM;return NULL;}
                size*=2;continue;
            }
            target[length]='\0';
            char *next=target[0]=='/'?strdup(target):combine(parent,target);
            free(target);free(copy);
            if(!next)return NULL;
            resolved=normalized(next,depth+1);free(next);return resolved;
        }
    }
    char *directory=realpath(parent,NULL);
    if(directory){resolved=combine(directory,name);free(directory);}
    int error=errno;free(copy);errno=error;return resolved;
}
int paths_same(const char *a,const char *b){
    if(!strcmp(a,b))return 1;
    struct stat first,second;
    if(!stat(a,&first)&&!stat(b,&second)&&first.st_dev==second.st_dev&&first.st_ino==second.st_ino)return 1;
    char *left=normalized(a,0);
    if(!left)return errno==ENOMEM||errno==ELOOP?-1:0;
    char *right=normalized(b,0);
    int result=right?!strcmp(left,right):(errno==ENOMEM||errno==ELOOP?-1:0);
    free(left);free(right);return result;
}
