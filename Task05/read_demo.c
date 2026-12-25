#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <stdio.h>
#include <unistd.h>

int main(void) {
    char buffer[128];
    ssize_t n;
    do {
        n = read(STDIN_FILENO, buffer, sizeof buffer);
    } while (n < 0 && errno == EINTR);
    if (n < 0) { perror("read"); return 1; }

    ssize_t offset = 0;
    while (offset < n) {
        ssize_t written;
        do {
            written = write(STDOUT_FILENO, buffer + offset, (size_t)(n - offset));
        } while (written < 0 && errno == EINTR);
        if (written <= 0) {
            if (written < 0) perror("write");
            return 1;
        }
        offset += written;
    }
    return 0;
}
