#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>

int main()
{
    int pipe1[2];
    int pipe2[2];
    int pipe_secondary[2];

    if (pipe(pipe1) == -1 || pipe(pipe2) == -1 || pipe(pipe_secondary) == -1) {
        write(2, "pipe error\n", 11);
        exit(1);
    }

    pid_t pid1 = fork();
    if (pid1 == 0) {
        close(pipe1[1]);
        close(pipe2[0]);
        close(pipe2[1]);
        close(pipe_secondary[0]);

        dup2(pipe1[0], 0);
        dup2(pipe_secondary[1], 1);

        close(pipe1[0]);
        close(pipe_secondary[1]);

        execl("./child1", "child1", NULL);
        write(2, "exec child1 failed\n", 20);
        exit(1);
    }

    pid_t pid2 = fork();
    if (pid2 == 0) {
        close(pipe1[0]);
        close(pipe1[1]);
        close(pipe_secondary[1]);
        close(pipe2[0]);

        dup2(pipe_secondary[0], 0);
        dup2(pipe2[1], 1);

        close(pipe_secondary[0]);
        close(pipe2[1]);

        execl("./child2", "child2", NULL);
        write(2, "exec child2 failed\n", 20);
        exit(1);
    }

    // parent
    close(pipe1[0]);
    close(pipe_secondary[0]);
    close(pipe_secondary[1]);
    close(pipe2[1]);

    char buffer[1024];
    char result[1024];
    ssize_t n, r;

    while ((n = read(0, buffer, sizeof(buffer))) > 0) {
        write(pipe1[1], buffer, n);

        r = read(pipe2[0], result, sizeof(result));
        if (r > 0)
            write(1, result, r);
        else
            write(1, "failed\n", 7);
    }

    close(pipe1[1]);
    close(pipe2[0]);

    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);

    return 0;
}
