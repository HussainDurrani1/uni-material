// Task 2: factorial computed in a worker thread, result returned via malloc.
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void *factorial(void *arg) {
    int n = *(int *)arg;
    unsigned long long *result = malloc(sizeof *result);
    if (!result) pthread_exit(NULL);
    *result = 1;
    for (int i = 2; i <= n; i++) *result *= i;
    return result;
}

int main(void) {
    int n;
    printf("Enter a number: ");
    if (scanf("%d", &n) != 1 || n < 0 || n > 20) {
        fprintf(stderr, "Enter an integer from 0 to 20\n");
        return 1;
    }

    pthread_t tid;
    if (pthread_create(&tid, NULL, factorial, &n) != 0) { perror("pthread_create"); return 1; }

    void *ret;
    pthread_join(tid, &ret);
    if (!ret) { fprintf(stderr, "Thread failed\n"); return 1; }

    printf("Factorial of %d is %llu\n", n, *(unsigned long long *)ret);
    free(ret);
    return 0;
}
