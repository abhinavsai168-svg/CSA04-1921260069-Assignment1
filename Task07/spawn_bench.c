#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <spawn.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

extern char **environ;

enum { COMMANDS = 1000, TRIALS = 5 };

static double seconds_between(struct timespec a, struct timespec b) {
    return (double)(b.tv_sec - a.tv_sec) +
           (double)(b.tv_nsec - a.tv_nsec) / 1000000000.0;
}

static int wait_for(pid_t pid) {
    int status;
    while (waitpid(pid, &status, 0) < 0) {
        if (errno == EINTR) continue;
        perror("waitpid");
        return -1;
    }
    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        fprintf(stderr, "child command failed\n");
        return -1;
    }
    return 0;
}

static int run_fork_exec(void) {
    for (int i = 0; i < COMMANDS; ++i) {
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            return -1;
        }
        if (pid == 0) {
            execl("/bin/true", "true", (char *)NULL);
            perror("execl");
            _exit(127);
        }
        if (wait_for(pid) != 0) return -1;
    }
    return 0;
}

static int run_posix_spawn(void) {
    char *const argv[] = {"true", NULL};
    for (int i = 0; i < COMMANDS; ++i) {
        pid_t pid;
        int rc = posix_spawn(&pid, "/bin/true", NULL, NULL, argv, environ);
        if (rc != 0) {
            errno = rc;
            perror("posix_spawn");
            return -1;
        }
        if (wait_for(pid) != 0) return -1;
    }
    return 0;
}

static int compare_double(const void *a, const void *b) {
    double x = *(const double *)a, y = *(const double *)b;
    return (x > y) - (x < y);
}

static int measure(const char *label, int (*fn)(void)) {
    double samples[TRIALS];
    for (int i = 0; i < TRIALS; ++i) {
        struct timespec start, end;
        if (clock_gettime(CLOCK_MONOTONIC, &start) != 0) {
            perror("clock_gettime");
            return 1;
        }
        if (fn() != 0) return 1;
        if (clock_gettime(CLOCK_MONOTONIC, &end) != 0) {
            perror("clock_gettime");
            return 1;
        }
        samples[i] = seconds_between(start, end);
        printf("%s trial %d: %.6f s\n", label, i + 1, samples[i]);
    }
    qsort(samples, TRIALS, sizeof samples[0], compare_double);
    printf("%s median for %d commands: %.6f s\n",
           label, COMMANDS, samples[TRIALS / 2]);
    return 0;
}

int main(void) {
    puts("Sequential /bin/true command startup benchmark (5 trials)");
    if (measure("fork+exec+wait", run_fork_exec) != 0) return 1;
    if (measure("posix_spawn+wait", run_posix_spawn) != 0) return 1;
    return 0;
}
