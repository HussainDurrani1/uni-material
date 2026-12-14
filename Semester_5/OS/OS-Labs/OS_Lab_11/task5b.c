// Task 5 Version B: each thread owns count[id]; main sums after joins.
#include <stdio.h>
#include <pthread.h>

#define THREADS 4
#define ITER 100

long count[THREADS];

void *work(void *arg) {
    int id = *(int *)arg;
    for (int i = 0; i < ITER; i++) count[id]++;
    return NULL;
}

int main(void) {
    pthread_t t[THREADS];
    int ids[THREADS];
    for (int i = 0; i < THREADS; i++) {
        ids[i] = i;
        pthread_create(&t[i], NULL, work, &ids[i]);
    }
    for (int i = 0; i < THREADS; i++) pthread_join(t[i], NULL);

    long total = 0;
    printf("Version B: count[0..3] =");
    for (int i = 0; i < THREADS; i++) { printf(" %ld", count[i]); total += count[i]; }
    printf(", total = %ld\n", total);
    return 0;
}
