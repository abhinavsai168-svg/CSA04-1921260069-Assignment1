#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
static int run_job(const char *label,const char *cmd,char *const args[]){
    printf("shell: running %s\n",label);fflush(stdout);
    pid_t pid=fork();if(pid<0){perror("fork");return -1;}
    if(pid==0){execvp(cmd,args);perror("execvp");_exit(127);}
    int status;while(waitpid(pid,&status,0)<0){if(errno==EINTR)continue;perror("waitpid");return -1;}
    if(WIFEXITED(status)){int code=WEXITSTATUS(status);printf("%s exit status %d\n",label,code);return code;}
    if(WIFSIGNALED(status))printf("%s terminated by signal %d\n",label,WTERMSIG(status));
    return -1;
}
int main(void){
    char *a1[]={"printf","42\n",NULL};char *a2[]={"sh","-c","exit 3",NULL};
    if(run_job("job 1","printf",a1)<0)return 1;
    if(run_job("job 2","sh",a2)<0)return 1;return 0;
}
