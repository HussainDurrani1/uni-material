// Task 9: worker cancelled after 5 seconds.
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

static int use_disable = 0;

void *worker(void *arg) {
    (void)arg;
    pthread_setcancelstate(PTHREAD_CANCEL_ENABLE, NULL);
    pthread_setcanceltype(PTHREAD_CANCEL_DEFERRED, NULL);   

    int seconds = 0;
    while (1) {
        if (use_disable) pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, NULL);

        printf("Working... %d\n", ++seconds);
        fflush(stdout);

        if (use_disable) pthread_setcancelstate(PTHREAD_CANCEL_ENABLE, NULL);

        pthread_testcancel(); 
        sleep(1);
    }
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc == 2 && strcmp(argv[1], "disabled") == 0) use_disable = 1;
    printf("Mode: %s\n", use_disable ? "cancellation disabled while printing" : "deferred, safe point");

    pthread_t t;
    void *ret;
    pthread_create(&t, NULL, worker, NULL);

    sleep(5);
    pthread_cancel(t);
    pthread_join(t, &ret);

    if (ret == PTHREAD_CANCELED) printf("Worker cancelled\n");
    return 0;
}
