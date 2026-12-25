#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#define COUNT 1000
#define THREAD_STACK (256U * 1024U)

static double elapsed(struct timespec a, struct timespec b) {
    return (double)(b.tv_sec-a.tv_sec) + (double)(b.tv_nsec-a.tv_nsec)/1e9;
}
static void *worker(void *p) { (void)p; return NULL; }

int main(void) {
    struct timespec start, end;
    pid_t *pids = calloc(COUNT, sizeof *pids);
    if (!pids) { perror("calloc pids"); return 1; }

    clock_gettime(CLOCK_MONOTONIC, &start);
    int made = 0;
    for (; made < COUNT; ++made) {
        pid_t pid = fork();
        if (pid < 0) { perror("fork"); break; }
        if (pid == 0) _exit(0);
        pids[made] = pid;
    }
    int failed = (made != COUNT);
    for (int i = 0; i < made; ++i) {
        int status;
        pid_t w;
        do { w = waitpid(pids[i], &status, 0); } while (w < 0 && errno == EINTR);
        if (w < 0) { perror("waitpid"); failed = 1; }
        else if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) failed = 1;
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    printf("%d/%d fork+wait children: %.6f seconds\n", made, COUNT, elapsed(start,end));
    free(pids);
    if (failed) fprintf(stderr, "Process benchmark did not complete all children.\n");

    pthread_t *threads = calloc(COUNT, sizeof *threads);
    if (!threads) { perror("calloc threads"); return 1; }
    pthread_attr_t attr;
    int e = pthread_attr_init(&attr);
    if (e) { fprintf(stderr, "pthread_attr_init: %d\n", e); free(threads); return 1; }
    e = pthread_attr_setstacksize(&attr, THREAD_STACK);
    if (e) { fprintf(stderr, "pthread_attr_setstacksize: %d\n", e); pthread_attr_destroy(&attr); free(threads); return 1; }

    clock_gettime(CLOCK_MONOTONIC, &start);
    made = 0;
    for (; made < COUNT; ++made) {
        e = pthread_create(&threads[made], &attr, worker, NULL);
        if (e) { fprintf(stderr, "pthread_create failed at %d: %d\n", made, e); break; }
    }
    for (int i = 0; i < made; ++i) {
        e = pthread_join(threads[i], NULL);
        if (e) { fprintf(stderr, "pthread_join failed at %d: %d\n", i, e); failed = 1; }
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    printf("%d/%d pthread create+join (256 KiB requested stack): %.6f seconds\n",
           made, COUNT, elapsed(start,end));
    pthread_attr_destroy(&attr);
    free(threads);
    return (failed || made != COUNT) ? 1 : 0;
}
