#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sched.h>
#include <sys/sysinfo.h>

int main(void)
{
    cpu_set_t set;
    cpu_set_t allowed;

    int cpu;
    int count = get_nprocs();

    printf("Available processors: %d\n", count);

    // Get CPUs currently allowed for this process
    CPU_ZERO(&allowed);

    if (sched_getaffinity(0, sizeof(cpu_set_t), &allowed) == -1)
    {
        perror("sched_getaffinity");
        return 1;
    }

    printf("Available CPU IDs: ");

    for (int i = 0; i < CPU_SETSIZE; i++)
    {
        if (CPU_ISSET(i, &allowed))
        {
            printf("%d ", i);
        }
    }

    printf("\nEnter CPU number: ");

    if (scanf("%d", &cpu) != 1)
    {
        printf("Invalid input.\n");
        return 1;
    }

    if (cpu < 0 || cpu >= CPU_SETSIZE ||
        !CPU_ISSET(cpu, &allowed))
    {
        printf("Invalid CPU selection.\n");
        return 1;
    }

    // Select only the chosen CPU
    CPU_ZERO(&set);
    CPU_SET(cpu, &set);

    if (sched_setaffinity(0, sizeof(cpu_set_t), &set) == -1)
    {
        perror("sched_setaffinity");
        return 1;
    }

    printf("Process pinned to CPU %d.\n", cpu);
    printf("Starting interactive shell...\n");

    fflush(stdout);

    // Replace this program with an interactive shell
    execlp("bash", "bash", "-i", (char *)NULL);

    perror("execlp");

    return 1;
}


