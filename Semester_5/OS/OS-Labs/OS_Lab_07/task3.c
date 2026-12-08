#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sched.h>
#include <sys/wait.h>
#include <sys/sysinfo.h>

int main() {
    int nsteps = 10000000;
    int nproc = get_nprocs();

    double dx = 1.0 / nsteps;
    double pi = 0.0;

    int fd[2];

    if (pipe(fd) == -1) {
        perror("pipe");
        return 1;
    }

    int created = 0;

    for (int i = 0; i < nproc; i++) {
        pid_t pid = fork();

        if (pid == -1) {
            perror("fork");
            break;
        }

        if (pid == 0) {
            close(fd[0]);

            /* Assign this child to CPU i */
            cpu_set_t set;
            CPU_ZERO(&set);
            CPU_SET(i, &set);

            if (sched_setaffinity(0, sizeof(cpu_set_t), &set) == -1) {
                perror("sched_setaffinity");
                close(fd[1]);
                _exit(1);
            }

            /* Divide the work among the children */
            int start = i * nsteps / nproc;
            int stop = (i + 1) * nsteps / nproc;

            double partial = 0.0;

            for (int j = start; j < stop; j++) {
                double x = (j + 0.5) * dx;
                partial += 4.0 / (1.0 + x * x);
            }

            partial *= dx;

            /* Send this child's result to the parent */
            write(fd[1], &partial, sizeof(partial));

            close(fd[1]);
            _exit(0);
        }

        created++;
    }

    close(fd[1]);

    /* Parent receives the results */
    for (int i = 0; i < created; i++) {
        double partial;

        if (read(fd[0], &partial, sizeof(partial)) != sizeof(partial)) {
            perror("read");
            close(fd[0]);

            for (int j = 0; j < created; j++) wait(NULL);

            return 1;
        }

        pi += partial;
    }

    close(fd[0]);

    /* Wait for all created children */
    for (int i = 0; i < created; i++) wait(NULL);

    if (created != nproc) return 1;

    printf("Value of PI = %.10f\n", pi);

    return 0;
}
