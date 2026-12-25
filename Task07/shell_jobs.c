#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

static int run_job(const char *label,const char *cmd,const char *arg1,const char *arg2){
    printf("shell: running %s\n",label);
    fflush(stdout); /* avoid duplicating buffered output in the child */
    pid_t pid=fork();
    if(pid<0){perror("fork");return -1;}
    if(pid==0){
        if(arg2) execlp(cmd,cmd,arg1,arg2,(char *)NULL);
        else execlp(cmd,cmd,arg1,(char *)NULL);
        perror("execlp");
        _exit(127);
    }
    int status;
    while(waitpid(pid,&status,0)<0){
        if(errno==EINTR)continue;
        perror("waitpid");return -1;
    }
    if(WIFEXITED(status)){
        int code=WEXITSTATUS(status);
        printf("%s exit status %d\n",label,code);
        return code;
    }
    if(WIFSIGNALED(status))printf("%s terminated by signal %d\n",label,WTERMSIG(status));
    return -1;
}
int main(void){
    if(run_job("job 1","printf","42\\n",NULL)<0)return 1;
    if(run_job("job 2","sh","-c","exit 3")<0)return 1;
    return 0;
}
