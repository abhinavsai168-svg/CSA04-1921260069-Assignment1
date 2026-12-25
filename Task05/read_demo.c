#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <stdio.h>
#include <unistd.h>
int main(void) {
    char buffer[128]; ssize_t n;
    do { n=read(STDIN_FILENO,buffer,sizeof buffer); } while(n<0 && errno==EINTR);
    if(n<0){perror("read");return 1;}
    if(n>0 && write(STDOUT_FILENO,buffer,(size_t)n)<0){perror("write");return 1;}
    return 0;
}
