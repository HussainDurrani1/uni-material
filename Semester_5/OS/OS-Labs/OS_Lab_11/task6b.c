/* Task 6 Version B: ASYNCHRONOUS cancellation (can stop at any instruction). */
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

void *counter(void *arg) {
    (void)arg;
    pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, NULL);
    for (int n = 1; ; n++) {
        sleep(1);
        printf("Count: %d\n", n);
        fflush(stdout);
    }
    return NULL;
}

int main(void) {
    pthread_t t;
    void *res;
    pthread_create(&t, NULL, counter, NULL);
    sleep(5);
    usleep(500000);
    pthread_cancel(t);
    pthread_join(t, &res);
    if (res == PTHREAD_CANCELED) printf("Thread cancelled\n");
    return 0;
}

/* Async is riskier: the thread may be killed in the middle of printf/malloc
 * or while holding a lock, leaving shared state broken. Deferred (Version A)
 * stops only at safe points, so cleanup stays under control.
 */
