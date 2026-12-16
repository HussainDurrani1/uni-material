// Task 4 Version B: FIXED - each thread gets the address of its own array slot.
#include <stdio.h>
#include <pthread.h>

void *show(void *arg) {
    printf("Thread got: %d\n", *(int *)arg);
    return NULL;
}

int main(void) {
    pthread_t t[5];
    int ids[5];

    for (int i = 0; i < 5; i++) {
        ids[i] = i;
        pthread_create(&t[i], NULL, show, &ids[i]);
    }
    for (int j = 0; j < 5; j++) pthread_join(t[j], NULL);
    
    return 0;
}
