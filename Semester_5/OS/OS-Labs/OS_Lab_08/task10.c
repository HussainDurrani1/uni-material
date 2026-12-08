// Task 10: N threads fill a shared array with random numbers (1..100);
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

static int *arr;
static int  n;

struct job { int id; unsigned seed; };

void *fill(void *arg) {
    struct job *j = arg;
    arr[j->id] = rand_r(&j->seed) % 100 + 1;

    pthread_attr_t attr;
    size_t stack;
    pthread_getattr_np(pthread_self(), &attr);  
    pthread_attr_getstacksize(&attr, &stack);
    pthread_attr_destroy(&attr);
    printf("Thread %d stored %d, stack size = %zu bytes\n", j->id, arr[j->id], stack);
    return NULL;
}

void *find_max(void *arg) {
    (void)arg;
    int *m = malloc(sizeof(int));
    *m = arr[0];
    for (int i = 1; i < n; i++) if (arr[i] > *m) *m = arr[i];
    return m;
}

void *find_min(void *arg) {
    (void)arg;
    int *m = malloc(sizeof(int));
    *m = arr[0];
    for (int i = 1; i < n; i++) if (arr[i] < *m) *m = arr[i];
    return m;
}

int main(int argc, char *argv[]) {
    if (argc != 2) { fprintf(stderr, "Usage: %s N\n", argv[0]); return 1; }
    n = atoi(argv[1]);
    if (n < 1) { fprintf(stderr, "N must be positive\n"); return 1; }

    arr = malloc(n * sizeof(int));
    pthread_t *t = malloc(n * sizeof(pthread_t));
    struct job *jobs = malloc(n * sizeof(struct job));

    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 1024 * 1024);          /* 1 MB */

    unsigned base = (unsigned)time(NULL);
    for (int i = 0; i < n; i++) {
        jobs[i].id = i;
        jobs[i].seed = base + i;                             
        pthread_create(&t[i], &attr, fill, &jobs[i]);
    }
    for (int i = 0; i < n; i++) pthread_join(t[i], NULL);
    pthread_attr_destroy(&attr);

    pthread_t tmax, tmin;
    void *rmax, *rmin;
    pthread_create(&tmax, NULL, find_max, NULL);
    pthread_create(&tmin, NULL, find_min, NULL);
    pthread_join(tmax, &rmax);
    pthread_join(tmin, &rmin);

    printf("Largest  = %d\n", *(int *)rmax);
    printf("Smallest = %d\n", *(int *)rmin);

    free(rmax); free(rmin); free(arr); free(t); free(jobs);
    return 0;
}
