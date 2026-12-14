#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sched.h>
#include <sys/wait.h>
#include <string.h>

int main(int argc, char *argv[]) {
    if (argc < 2) { perror("Provide integer values."); return 1; }

    int n = argc - 1;
    int nums[n];
    for (int i = 0; i < n; i++) nums[i] = atoi(argv[i + 1]);

    int fd[2];
    pipe(fd);

    for (int i = 0; i < 2; i++) {
        if (fork() == 0) {
            close(fd[0]);
            cpu_set_t set;
            CPU_ZERO(&set);
            CPU_SET(i, &set);
            sched_setaffinity(0, sizeof(set), &set);

            char buf[128];
            if (i == 0) {
                long sum = 0;
                for (int j = 0; j < n; j++) sum += nums[j];
                printf("Child 1 Sum: %ld\n", sum);
                snprintf(buf, sizeof(buf), "Sum: %ld", sum);
            } else {
                int min = nums[0], max = nums[0];
                for (int j = 1; j < n; j++) {
                    if (nums[j] < min) min = nums[j];
                    if (nums[j] > max) max = nums[j];
                }
                printf("Child 2 Min: %d, Max: %d\n", min, max);
                snprintf(buf, sizeof(buf), "Min: %d, Max: %d", min, max);
            }
            write(fd[1], buf, sizeof(buf));
            close(fd[1]);
            exit(0);
        }
    }

    close(fd[1]);
    char res[128];
    for (int i = 0; i < 2; i++) {
        read(fd[0], res, sizeof(res));
        printf("Parent received -> %s\n", res);
    }
    close(fd[0]);

    for (int i = 0; i < 2; i++) wait(NULL);
    return 0;
}
