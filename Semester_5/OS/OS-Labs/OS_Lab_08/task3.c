#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void *hello(void *arg) {
    int num = *(int *)arg;
    printf("Thread %d, thread ID = %lu\n", num, (unsigned long)pthread_self());
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 2) { fprintf(stderr, "Usage: %s N\n", argv[0]); return 1; }
    int n = atoi(argv[1]);
    if (n < 1) { fprintf(stderr, "N must be positive\n"); return 1; }

    pthread_t *t = malloc(n * sizeof(pthread_t));
    int *ids = malloc(n * sizeof(int));

    for (int i = 0; i < n; i++) {
        ids[i] = i;
        pthread_create(&t[i], NULL, hello, &ids[i]);
    }
    for (int i = 0; i < n; i++) pthread_join(t[i], NULL);

    printf("All threads finished\n");
    free(t); free(ids);
    return 0;
}
