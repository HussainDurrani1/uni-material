// Task 5 Version A: 4 threads increment ONE shared counter (race condition).
#include <stdio.h>
#include <pthread.h>

#define THREADS 4
#define ITER 100

long counter = 0;

void *work(void *arg) {
    (void)arg;
    for (int i = 0; i < ITER; i++) counter++;
    return NULL;
}

int main(void) {
    pthread_t t[THREADS];
    for (int i = 0; i < THREADS; i++) pthread_create(&t[i], NULL, work, NULL);
    for (int i = 0; i < THREADS; i++) pthread_join(t[i], NULL);
    printf("Version A: counter = %ld (expected %d)\n", counter, THREADS * ITER);
    return 0;
}

/* Why it can be < 400: counter++ is really 3 steps: (1) READ counter into a
 * register, (2) ADD 1, (3) WRITE it back. If two threads both read 57, both
 * add 1 and both write 58, one increment is lost. With only 100 iterations a
 * thread often finishes before the next starts, so you may still see 400;
 * with a bigger ITER the lost updates show up.
 */
