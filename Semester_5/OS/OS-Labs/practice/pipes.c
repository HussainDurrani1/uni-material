#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    int fd[2];
    char buf[16];
    ssize_t n;

    const char *msgs[] = {"one", "two", "three"};
    int i;

    if (pipe(fd) == -1) {
        perror("pipe failed");
        exit(1);
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(2);
    }
    else if (pid == 0) {
        // CHILD: READS
        close(fd[1]);

        while ((n = read(fd[0], buf, sizeof(buf) - 1)) > 0) {
            buf[n] = '\0';
            printf("Child read %zd bytes: %s\n", n, buf);
        }

        printf("Child: read returned 0 (EOF), parent closed the pipe\n");

        close(fd[0]);
        exit(0);
    }
    else {
        // PARENT: WRITES
        close(fd[0]);

        for (i = 0; i < 3; i++) {
            write(fd[1], msgs[i],
                  strlen(msgs[i]) + 1);
            sleep(1);
        }

        close(fd[1]);
        wait(NULL);
    }

    return 0;
}