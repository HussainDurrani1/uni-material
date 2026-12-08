#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

struct data { int *nums; int count; };

void *average(void *arg) {
    struct data *d = arg;
    long sum = 0;
    for (int i = 0; i < d->count; i++) sum += d->nums[i];
    int *r = malloc(sizeof(int));
    *r = (int)(sum / d->count);
    return r;
}

void *minimum(void *arg) {
    struct data *d = arg;
    int *r = malloc(sizeof(int));
    *r = d->nums[0];
    for (int i = 1; i < d->count; i++) if (d->nums[i] < *r) *r = d->nums[i];
    return r;
}

void *maximum(void *arg) {
    struct data *d = arg;
    int *r = malloc(sizeof(int));
    *r = d->nums[0];
    for (int i = 1; i < d->count; i++) if (d->nums[i] > *r) *r = d->nums[i];
    return r;
}

int main(int argc, char *argv[]) {
    if (argc < 2) { fprintf(stderr, "Usage: %s n1 n2 ...\n", argv[0]); return 1; }

    struct data d;
    d.count = argc - 1;
    d.nums = malloc(d.count * sizeof(int));
    for (int i = 0; i < d.count; i++) d.nums[i] = atoi(argv[i + 1]);

    pthread_t t[3];
    void *r[3];
    void *(*fn[3])(void *) = { average, minimum, maximum };

    for (int i = 0; i < 3; i++) pthread_create(&t[i], NULL, fn[i], &d);
    for (int i = 0; i < 3; i++) pthread_join(t[i], &r[i]);

    printf("The average value is %d\n", *(int *)r[0]);
    printf("The minimum value is %d\n", *(int *)r[1]);
    printf("The maximum value is %d\n", *(int *)r[2]);

    for (int i = 0; i < 3; i++) free(r[i]);
    free(d.nums);
    return 0;
}
