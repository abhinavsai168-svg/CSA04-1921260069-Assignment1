#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <time.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define COUNT 1000
#define THREAD_STACK (256U * 1024U)

static double elapsed(struct timespec a, struct timespec b) {
    return (double)(b.tv_sec-a.tv_sec) + (double)(b.tv_nsec-a.tv_nsec)/1e9;
}
static void *worker(void *p) { (void)p; return NULL; }

int main(void) {
    struct timespec start, end;
    int failed = 0;
    clock_gettime(CLOCK_MONOTONIC, &start);
    for (int i = 0; i < COUNT; ++i) {
        pid_t pid = fork();
        if (pid < 0) { perror("fork"); failed = 1; break; }
        if (pid == 0) _exit(0);
        int status;
        pid_t w;
        do { w = waitpid(pid, &status, 0); } while (w < 0 && errno == EINTR);
        if (w < 0) { perror("waitpid"); failed = 1; break; }
        if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) { failed = 1; break; }
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    printf("1000 sequential fork+wait lifecycles: %.6f seconds\n", elapsed(start,end));

    pthread_attr_t attr;
    int e = pthread_attr_init(&attr);
    if (e) { fprintf(stderr, "pthread_attr_init: %d\n", e); return 1; }
    e = pthread_attr_setstacksize(&attr, THREAD_STACK);
    if (e) { fprintf(stderr, "pthread_attr_setstacksize: %d\n", e); pthread_attr_destroy(&attr); return 1; }

    clock_gettime(CLOCK_MONOTONIC, &start);
    int made = 0;
    for (; made < COUNT; ++made) {
        pthread_t thread;
        e = pthread_create(&thread, &attr, worker, NULL);
        if (e) { fprintf(stderr, "pthread_create failed at %d: %d\n", made, e); failed = 1; break; }
        e = pthread_join(thread, NULL);
        if (e) { fprintf(stderr, "pthread_join failed at %d: %d\n", made, e); failed = 1; break; }
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    printf("%d sequential pthread create+join lifecycles (256 KiB requested stack): %.6f seconds\n",
           made, elapsed(start,end));
    pthread_attr_destroy(&attr);
    return (failed || made != COUNT) ? 1 : 0;
}
