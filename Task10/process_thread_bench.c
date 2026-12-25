#define _POSIX_C_SOURCE 200809L
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#define COUNT 1000
static double elapsed(struct timespec a,struct timespec b){return (double)(b.tv_sec-a.tv_sec)+(double)(b.tv_nsec-a.tv_nsec)/1e9;}
static void *worker(void *p){(void)p;return NULL;}
int main(void){
    struct timespec a,b;clock_gettime(CLOCK_MONOTONIC,&a);
    for(int i=0;i<COUNT;i++){pid_t p=fork();if(p<0){perror("fork");return 1;}if(p==0)_exit(0);int s;while(waitpid(p,&s,0)<0){}}
    clock_gettime(CLOCK_MONOTONIC,&b);printf("1000 fork+wait children: %.6f seconds\n",elapsed(a,b));
    pthread_t *t=calloc(COUNT,sizeof *t);if(!t){perror("calloc");return 1;}
    clock_gettime(CLOCK_MONOTONIC,&a);int made=0;
    for(;made<COUNT;made++){int e=pthread_create(&t[made],NULL,worker,NULL);if(e){fprintf(stderr,"pthread_create failed at %d: %d\n",made,e);break;}}
    for(int i=0;i<made;i++)pthread_join(t[i],NULL);
    clock_gettime(CLOCK_MONOTONIC,&b);printf("%d pthread create+join: %.6f seconds\n",made,elapsed(a,b));
    free(t);return made==COUNT?0:1;
}
