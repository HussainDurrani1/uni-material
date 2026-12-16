/* Task 7: count primes 1..100 with 4 threads, 2 MB stack via attributes. */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define THREADS 4
#define STACK_SIZE (2 * 1024 * 1024)

typedef struct { int id, start, end; } Range;

int is_prime(int n) {
    if (n < 2) return 0;
    for (int d = 2; d * d <= n; d++)
        if (n % d == 0) return 0;
    return 1;
}

void *count_primes(void *arg) {
    Range *r = arg;
    pthread_attr_t attr;
    size_t stack = 0;
    if (pthread_getattr_np(pthread_self(), &attr) == 0) {   /* read actual stack size */
        pthread_attr_getstacksize(&attr, &stack);
        pthread_attr_destroy(&attr);
    }
    printf("Thread %d stack size = %zu bytes\n", r->id, stack);

    int *cnt = malloc(sizeof *cnt);
    if (!cnt) pthread_exit(NULL);
    *cnt = 0;
    for (int n = r->start; n <= r->end; n++)
        *cnt += is_prime(n);
    return cnt;
}

int main(void) {
    pthread_t t[THREADS];
    Range r[THREADS];
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, STACK_SIZE);

    for (int i = 0; i < THREADS; i++) {
        r[i].id = i;
        r[i].start = i * 25 + 1;
        r[i].end = (i + 1) * 25;
        if (pthread_create(&t[i], &attr, count_primes, &r[i]) != 0) {
            perror("pthread_create"); return 1;
        }
    }
    pthread_attr_destroy(&attr);

    int total = 0;
    for (int i = 0; i < THREADS; i++) {
        void *ret;
        pthread_join(t[i], &ret);
        int c = *(int *)ret;
        printf("Thread %d (%d - %d): %d primes\n", i, r[i].start, r[i].end, c);
        total += c;
        free(ret);
    }
    printf("Total primes up to 100 = %d\n", total);
    return 0;
}
