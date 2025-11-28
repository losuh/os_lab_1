#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>
#include <sys/wait.h>
#define BUF_SIZE 4096
int main() {
    int pipe1[2];
    int pipe_secondary[2];
    int pipe2[2];
    if (pipe(pipe1) == -1 || pipe(pipe_secondary) == -1 || pipe(pipe2) == -1) {
        perror("pipe");
        exit(1);
    }
    pid_t pid1 = fork();
    if (pid1 == -1) { perror("fork child1"); exit(1); }
    if (pid1 == 0) {
        close(pipe1[1]);
        close(pipe_secondary[0]);
        close(pipe2[0]);
        close(pipe2[1]);
        char buf[BUF_SIZE];
        ssize_t n;
        while ((n = read(pipe1[0], buf, BUF_SIZE-1)) > 0) {
            for (ssize_t i = 0; i < n; i++) {
                buf[i] = tolower((unsigned char)buf[i]);
            }
            write(pipe_secondary[1], buf, n);
        }
        close(pipe1[0]);
        close(pipe_secondary[1]);
        exit(0);
    }
    pid_t pid2 = fork();
    if (pid2 == -1) { perror("fork child2"); exit(1); }
    if (pid2 == 0) {
        close(pipe_secondary[1]);
        close(pipe2[0]);
        close(pipe1[0]);
        close(pipe1[1]);
        char buf[BUF_SIZE];
        ssize_t n;
        while ((n = read(pipe_secondary[0], buf, BUF_SIZE-1)) > 0) {
            for (ssize_t i = 0; i < n; i++) {
                if (isspace((unsigned char)buf[i])) {
                    buf[i] = '_';
                }
            }
            write(pipe2[1], buf, n);
        }
        close(pipe_secondary[0]);
        close(pipe2[1]);
        exit(0);
    }
    close(pipe1[0]);
    close(pipe_secondary[0]);
    close(pipe_secondary[1]);
    close(pipe2[1]);
    printf("Enter:\n");
    char line[BUF_SIZE];
    while (fgets(line, sizeof(line), stdin)) {
        ssize_t len = strlen(line);
        if (write(pipe1[1], line, len) != len) {
            perror("write to child1");
            break;
        }
        ssize_t n = read(pipe2[0], line, sizeof(line)-1);
        if (n > 0) {
            line[n] = '\0';
            printf("%s\n", line);
        }
    }
    close(pipe1[1]);
    close(pipe2[0]);
    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);
    return 0;
}