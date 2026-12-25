#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
int main(int argc,char **argv) {
    if(argc!=4){fprintf(stderr,"Usage: %s SOURCE DESTINATION BUFFER_SIZE\n",argv[0]);return 2;}
    char *end=NULL;errno=0;unsigned long parsed=strtoul(argv[3],&end,10);
    if(errno||end==argv[3]||*end||parsed==0||parsed>16777216UL){fprintf(stderr,"Buffer size must be 1..16777216 bytes\n");return 2;}
    int in=open(argv[1],O_RDONLY);if(in<0){perror("open source");return 1;}
    int out=open(argv[2],O_WRONLY|O_CREAT|O_TRUNC,0644);if(out<0){perror("open destination");close(in);return 1;}
    size_t cap=(size_t)parsed;char *buf=malloc(cap);if(!buf){perror("malloc");close(in);close(out);return 1;}
    unsigned long long calls=0,total=0;int failed=0;
    for(;;){
        ssize_t n;do{n=read(in,buf,cap);}while(n<0&&errno==EINTR);
        if(n<0){perror("read");failed=1;break;}
        calls++; /* include the final read() that returns EOF */
        if(n==0)break;
        total+=(unsigned long long)n;ssize_t off=0;
        while(off<n){ssize_t w;do{w=write(out,buf+off,(size_t)(n-off));}while(w<0&&errno==EINTR);
            if(w<=0){if(w<0)perror("write");failed=1;break;}off+=w;}
        if(failed)break;
    }
    if(close(in)<0){perror("close input");failed=1;}if(close(out)<0){perror("close output");failed=1;}
    free(buf);if(failed)return 1;
    printf("buffer %zu bytes: %llu read() calls, %llu bytes copied\n",cap,calls,total);return 0;
}
