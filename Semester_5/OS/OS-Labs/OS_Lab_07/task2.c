#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sched.h>
#include <sys/wait.h>
#include <sys/types.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Please provide numbers.\n");
        return 1;
    }

    int n = argc - 1;
    int numbers[n];

    // Convert command-line arguments into integers
    for (int i = 0; i < n; i++) {
        numbers[i] = atoi(argv[i + 1]);
    }

    // Find three CPUs allowed for this process
    cpu_set_t available;
    CPU_ZERO(&available);

    if (sched_getaffinity(0, sizeof(cpu_set_t), &available) == -1) {
        perror("sched_getaffinity");
        return 1;
    }

    int cpus[3];
    int count = 0;

    for (int i = 0; i < CPU_SETSIZE && count < 3; i++) {
        if (CPU_ISSET(i, &available)) {
            cpus[count++] = i;
        }
    }

    if (count < 3) {
        printf("At least 3 available CPUs are required.\n");
        return 1;
    }

    // Create three child processes
    for (int i = 0; i < 3; i++) {
        pid_t pid = fork();

        if (pid < 0) {
            perror("fork");
            return 1;
        }

        if (pid == 0) {
            cpu_set_t set;

            CPU_ZERO(&set);
            CPU_SET(cpus[i], &set);

            if (sched_setaffinity(0, sizeof(cpu_set_t), &set) == -1) {
                perror("sched_setaffinity");
                _exit(1);
            }

            // Child 1: Calculate Average
            if (i == 0) {
                float sum = 0;
                for (int j = 0; j < n; j++) { sum += numbers[j]; }

                float average = sum / n;
                printf("Average value is %.2f\n", average);
            }

            // Child 2: Find Minimum and Maximum
            else if (i == 1) {
                int min = numbers[0];
                int max = numbers[0];

                for (int j = 1; j < n; j++) {
                    if (numbers[j] < min) min = numbers[j];
                    if (numbers[j] > max) max = numbers[j];
                }
                printf("Minimum and maximum values are %d and %d.\n", min, max);
            }

            // Child 3: Sort Numbers
            else if (i == 2) {
                int temp;

                for (int j = 0; j < n - 1; j++) {
                    for (int k = 0; k < n - j - 1; k++) {
                        if (numbers[k] > numbers[k + 1]) {
                            temp = numbers[k];
                            numbers[k] = numbers[k + 1];
                            numbers[k + 1] = temp;
                        }
                    }
                }
                printf("Sorted list: ");
                for (int j = 0; j < n; j++) {
                    printf("%d ", numbers[j]);
                }
                printf("\n");
            }

            printf("Child %d running on CPU %d\n", i + 1, sched_getcpu());
            
            fflush(stdout);
            _exit(0);
        }
    }

    // Parent waits for all three children
    for (int i = 0; i < 3; i++) {
        wait(NULL);
    }
    printf("Parent: All children finished.\n");

    return 0;
}
