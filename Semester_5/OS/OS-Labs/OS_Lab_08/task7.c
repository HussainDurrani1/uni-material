// Task 7: count evens, count odds, and sum of all numbers, in three threads
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

struct data { int *nums; int count; };

void *count_even(void *arg) {
    struct data *d = arg;
    int *r = malloc(sizeof(int));
    *r = 0;
    for (int i = 0; i < d->count; i++) if (d->nums[i] % 2 == 0) (*r)++;
    return r;
}

void *count_odd(void *arg) {
    struct data *d = arg;
    int *r = malloc(sizeof(int));
    *r = 0;
    for (int i = 0; i < d->count; i++) if (d->nums[i] % 2 != 0) (*r)++;
    return r;
}

void *sum_all(void *arg) {
    struct data *d = arg;
    long long *r = malloc(sizeof(long long));
    *r = 0;
    for (int i = 0; i < d->count; i++) *r += d->nums[i];
    return r;
}

int main(int argc, char *argv[]) {
    if (argc < 2) { fprintf(stderr, "Usage: %s n1 n2 ...\n", argv[0]); return 1; }

    struct data d = { malloc((argc - 1) * sizeof(int)), argc - 1 };
    for (int i = 0; i < d.count; i++) d.nums[i] = atoi(argv[i + 1]);

    pthread_t t[3];
    void *r[3];
    void *(*fn[3])(void *) = { count_even, count_odd, sum_all };

    for (int i = 0; i < 3; i++) pthread_create(&t[i], NULL, fn[i], &d);
    for (int i = 0; i < 3; i++) pthread_join(t[i], &r[i]);

    printf("Even numbers: %d\n", *(int *)r[0]);
    printf("Odd numbers : %d\n", *(int *)r[1]);
    printf("Sum         : %lld\n", *(long long *)r[2]);

    for (int i = 0; i < 3; i++) free(r[i]);
    free(d.nums);
    return 0;
}
