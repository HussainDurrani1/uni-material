// Task 4 Version A: BUGGY - passes &i (the loop variable) to every thread.
#include <stdio.h>
#include <pthread.h>

void *show(void *arg) {
    int v = *(int *)arg;
    printf("Thread got: %d\n", v);
    return NULL;
}

int main(void) {
    pthread_t t[5];
    int i;
    
    for (i = 0; i < 5; i++) pthread_create(&t[i], NULL, show, &i);

    for (int j = 0; j < 5; j++) pthread_join(t[j], NULL);

    return 0;
}
