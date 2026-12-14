/* Task 6 Version A: DEFERRED cancellation (default) + pthread_testcancel(). */
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

void *counter(void *arg) {
    (void)arg;
    for (int n = 1; ; n++) {
        sleep(1);
        printf("Count: %d\n", n);
        fflush(stdout);
        pthread_testcancel();      /* safe point: cancellation takes effect HERE */
    }
    return NULL;
}

int main(void) {
    pthread_t t;
    void *res;
    pthread_create(&t, NULL, counter, NULL);
    sleep(5);
    usleep(500000);                /* 5.5 s: lets counts 1..5 print, avoids a tie at 6 */
    pthread_cancel(t);
    pthread_join(t, &res);
    if (res == PTHREAD_CANCELED) printf("Thread cancelled\n");
    return 0;
}

/* Deferred is safer: the thread only dies at known cancellation points, so it
 * is never stopped halfway through updating data, holding a lock or inside
 * malloc/printf, which could leave memory/locks corrupted.
 */
