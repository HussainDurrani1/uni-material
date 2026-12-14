// Task 1: create N threads, each greets, main joins all then prints.
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void *greet(void *arg) {
    int id = *(int *)arg;
    printf("Hello from thread %d\n", id);
    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    if (argc != 2) { fprintf(stderr, "Usage: %s N must be given.\n", argv[0]); return 1; }
    int n = atoi(argv[1]);
    if (n <= 0) { fprintf(stderr, "N must be positive\n"); return 1; }

    pthread_t *tids = malloc(n * sizeof(pthread_t));
    int *ids = malloc(n * sizeof(int));
    if (!tids || !ids) { perror("malloc"); return 1; }

    for (int i = 0; i < n; i++) {
        ids[i] = i;
        int rc = pthread_create(&tids[i], NULL, greet, &ids[i]);
        if (rc != 0) { fprintf(stderr, "pthread_create failed: %d\n", rc); return 1; }
    }

    for (int i = 0; i < n; i++) { pthread_join(tids[i], NULL); }

    printf("All threads finished\n");
    free(tids); free(ids);
    return 0;
}
