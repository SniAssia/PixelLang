#define _XOPEN_SOURCE 700
#include "runner.h"
#include "codegen.h"
#include "paths.h"
#include <errno.h>
#include <spawn.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

extern char **environ;

static char *join(const char *directory,const char *name){
    size_t a=strlen(directory),b=strlen(name);
    if(a>SIZE_MAX-2||b>SIZE_MAX-a-2){errno=ENOMEM;return NULL;}
    char *path=malloc(a+b+2);
    if(path)snprintf(path,a+b+2,"%s/%s",directory,name);
    return path;
}
/* Resolve argv[0] without Linux-specific /proc paths or a shell. */
static char *executable_path(const char *name){
    if(strchr(name,'/'))return realpath(name,NULL);
    const char *search=getenv("PATH");
    if(!search)search="/usr/bin:/bin";
    for(const char *p=search;;){
        const char *end=strchr(p,':');
        size_t length=end?(size_t)(end-p):strlen(p);
        char *directory=malloc(length+1);
        if(!directory)return NULL;
        memcpy(directory,p,length);directory[length]='\0';
        char *candidate=join(length?directory:".",name);
        free(directory);
        if(!candidate)return NULL;
        if(!access(candidate,X_OK)){
            char *resolved=realpath(candidate,NULL);free(candidate);return resolved;
        }
        free(candidate);
        if(!end)break;
        p=end+1;
    }
    errno=ENOENT;return NULL;
}
typedef struct { sigset_t signals,original; int interrupted; } RunSignals;

/* Signals stay blocked in the driver and are consumed synchronously. No signal
   handler performs allocation, stdio, child management, or filesystem cleanup. */
static void interruption(RunSignals *signals,long nanoseconds){
    struct timespec timeout={0,nanoseconds};
    int sig=sigtimedwait(&signals->signals,NULL,&timeout);
    if((sig==SIGINT||sig==SIGTERM)&&!signals->interrupted)signals->interrupted=sig;
}
static int process(char **args,const char *fallback,const char *phase,RunSignals *signals){
    interruption(signals,0);
    if(signals->interrupted)return 1;
    pid_t pid;
    posix_spawnattr_t attributes;
    int error=posix_spawnattr_init(&attributes);
    if(error){fprintf(stderr,"PixelLang %s failed: %s\n",phase,strerror(error));return 1;}
    error=posix_spawnattr_setsigmask(&attributes,&signals->original);
    if(!error)error=posix_spawnattr_setsigdefault(&attributes,&signals->signals);
    if(!error)error=posix_spawnattr_setpgroup(&attributes,0);
    if(!error)error=posix_spawnattr_setflags(&attributes,POSIX_SPAWN_SETSIGMASK|
                                           POSIX_SPAWN_SETSIGDEF|POSIX_SPAWN_SETPGROUP);
    if(!error)error=posix_spawnp(&pid,args[0],NULL,&attributes,args,environ);
    if(error==ENOENT&&fallback){
        args[0]=(char *)fallback;
        error=posix_spawnp(&pid,args[0],NULL,&attributes,args,environ);
    }
    posix_spawnattr_destroy(&attributes);
    if(error){fprintf(stderr,"PixelLang %s failed: %s: %s\n",phase,args[0],strerror(error));return 1;}
    struct timespec started={0,0};
    int forwarded=0;
    for(;;){
        interruption(signals,0);
        if(signals->interrupted){
            struct timespec now;
            clock_gettime(CLOCK_MONOTONIC,&now);
            if(!forwarded){
                kill(-pid,signals->interrupted);started=now;forwarded=1;
            }else if(now.tv_sec-started.tv_sec>2||
                     (now.tv_sec-started.tv_sec==2&&now.tv_nsec>=started.tv_nsec)){
                kill(-pid,SIGKILL);
            }
        }
        siginfo_t info={0};
        if(waitid(P_PID,(id_t)pid,&info,WEXITED|WNOHANG|WNOWAIT)<0){
            if(errno==EINTR)continue;
            if(errno==ECHILD){perror("pixellang: waitid");return 1;}
            perror("pixellang: waitid");kill(-pid,SIGKILL);break;
        }
        if(info.si_pid){
            if(info.si_code==CLD_KILLED&&(info.si_status==SIGINT||info.si_status==SIGTERM)&&
               !signals->interrupted)signals->interrupted=info.si_status;
            /* Keep the leader unreaped until the final group signal, so its PID
               cannot be reused to identify an unrelated process group. */
            if(signals->interrupted)kill(-pid,SIGKILL);
            break;
        }
        interruption(signals,100000000L);
    }
    int status;
    while(waitpid(pid,&status,0)<0){
        if(errno==EINTR)continue;
        fprintf(stderr,"PixelLang %s failed: waitpid: %s\n",phase,strerror(errno));return 1;
    }
    if(WIFEXITED(status)&&WEXITSTATUS(status)==0)return 0;
    if(WIFSIGNALED(status))fprintf(stderr,"PixelLang %s failed: signal %d\n",phase,WTERMSIG(status));
    else fprintf(stderr,"PixelLang %s failed: exit %d\n",phase,WIFEXITED(status)?WEXITSTATUS(status):1);
    return 1;
}
int run_program(const Program *p,const char *argv0,int preview){
    int result=1;
    RunSignals signals={0};
    sigemptyset(&signals.signals);sigaddset(&signals.signals,SIGINT);sigaddset(&signals.signals,SIGTERM);
    if(sigprocmask(SIG_BLOCK,&signals.signals,&signals.original)<0){perror("pixellang: signal mask");return 1;}
    /* Even if the invoking environment ignored SIGCHLD, retain each leader's
       waitable status until its process group can no longer be signaled. */
    struct sigaction child_default={0},original_child;
    child_default.sa_handler=SIG_DFL;sigemptyset(&child_default.sa_mask);
    if(sigaction(SIGCHLD,&child_default,&original_child)<0){
        perror("pixellang: child disposition");sigprocmask(SIG_SETMASK,&signals.original,NULL);return 1;
    }
    char *root=executable_path(argv0),*cwd=NULL,*temporary=NULL,*source=NULL,*binary=NULL;
    char *runtime=NULL,*include=NULL,*viewer=NULL,*artwork=NULL;
    if(!root){perror("pixellang: locating compiler resources");goto done;}
    char *slash=strrchr(root,'/');
    if(slash==root)slash[1]='\0';else *slash='\0';
    cwd=getcwd(NULL,0);
    if(!cwd){perror("pixellang: execution directory");goto done;}
    const char *base=getenv("TMPDIR");
    if(!base||!base[0])base="/tmp";
    char *absolute=base[0]=='/'?strdup(base):join(cwd,base);
    if(absolute){temporary=join(absolute,"pixellang-run-XXXXXX");free(absolute);}
    if(!temporary)goto memory_error;
    if(!mkdtemp(temporary)){perror("pixellang: temporary directory");free(temporary);temporary=NULL;goto done;}
    source=join(temporary,"program.c");binary=join(temporary,"program");
    runtime=join(root,"runtime/svg_runtime.c");include=join(root,"runtime");
    viewer=join(root,"build/pixellang-preview");
    artwork=p->save_path[0]=='/'?strdup(p->save_path):join(cwd,p->save_path);
    if(!source||!binary||!runtime||!include||!viewer||!artwork)goto memory_error;
    int c_conflict=paths_same(artwork,source),exe_conflict=paths_same(artwork,binary);
    if(c_conflict<0||exe_conflict<0){perror("pixellang: resolving output paths");goto done;}
    if(c_conflict||exe_conflict){
        fputs("pixellang: SVG output path conflicts with generated C or executable\n",stderr);goto done;
    }
    FILE *out=fopen(source,"w");
    if(!out){perror("pixellang: generated C");goto done;}
    int failed=codegen_emit(p,out);
    if(fclose(out)!=0)failed=1;
    if(failed){fputs("pixellang: C generation failed\n",stderr);goto done;}
    const char *cc=getenv("CC");
    char *compile_args[]={(char *)(cc&&cc[0]?cc:"gcc"),"-std=c11","-O2","-Wall",
                         "-Wextra","-Wpedantic",source,runtime,"-I",include,"-lm","-o",binary,NULL};
    if(process(compile_args,cc&&cc[0]?NULL:"clang","C compilation",&signals))goto done;
    char *run_args[]={binary,NULL};
    /* No chdir: save_path has exactly the runtime's usual relative-path meaning. */
    if(process(run_args,NULL,"execution",&signals))goto done;
    printf("Artwork saved: %s\n",artwork);fflush(stdout);
    result=0;
    if(preview){
        char *view_args[]={viewer,artwork,NULL};
        if(process(view_args,NULL,"preview",&signals)){
            if(signals.interrupted)goto done;
            fprintf(stderr,"Artwork was generated successfully: %s\n"
                    "Build the native viewer with 'make preview'; use --no-preview for headless execution.\n",artwork);
            result=3;
        }
    }
    goto done;
memory_error:
    fputs("pixellang: out of memory preparing execution\n",stderr);
done:
    if(source)unlink(source);
    if(binary)unlink(binary);
    if(temporary)rmdir(temporary);
    free(root);free(cwd);free(temporary);free(source);free(binary);
    free(runtime);free(include);free(viewer);free(artwork);
    interruption(&signals,0);
    if(signals.interrupted)result=128+signals.interrupted;
    sigaction(SIGCHLD,&original_child,NULL);
    sigprocmask(SIG_SETMASK,&signals.original,NULL);
    return result;
}
