#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/stat.h>

static int hold(void){
    if(getenv("TEST_IGNORE_SIGNALS")){signal(SIGINT,SIG_IGN);signal(SIGTERM,SIG_IGN);}
    FILE *ready=fopen(getenv("TEST_READY"),"w");
    if(!ready)return 94;
    fprintf(ready,"%ld\n",(long)getpid());fclose(ready);
    for(;;)pause();
}

/* Native process fixtures: record argument boundaries, then compile or view. */
int main(int argc,char **argv){
    if(getenv("TEST_SENTINEL")||
       (getenv("TEST_BLOCK_EXEC")&&strstr(argv[0],"/program")))return hold();
    int viewer=strstr(argv[0],"preview")!=NULL;
    const char *log=getenv(viewer?"TEST_VIEWER_LOG":"TEST_CC_LOG");
    FILE *out=fopen(log,"w");
    if(!out)return 90;
    for(int i=1;i<argc;i++)fprintf(out,"%s\n",argv[i]);
    if(fclose(out))return 91;
    if(viewer){
        if(argc!=2||access(argv[1],R_OK))return 92;
        if(getenv("TEST_BLOCK_VIEWER"))return hold();
        return getenv("TEST_VIEWER_FAIL")?7:0;
    }
    if(getenv("TEST_CC_FAIL"))return 8;
    if(getenv("TEST_BLOCK_EXEC")){
        const char *target=NULL;
        for(int i=1;i+1<argc;i++)if(!strcmp(argv[i],"-o"))target=argv[i+1];
        FILE *in=fopen(argv[0],"rb"),*copy=target?fopen(target,"wb"):NULL;
        if(!in||!copy)return 95;
        int c;while((c=fgetc(in))!=EOF)fputc(c,copy);
        fclose(in);if(fclose(copy))return 96;
        return chmod(target,0700)?97:0;
    }
    argv[0]=getenv("TEST_REAL_CC");
    execv(argv[0],argv);
    perror("fixture compiler");return 93;
}
