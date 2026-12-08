// Task 4: thread returns square and cube of an integer (as an array)
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void *square_cube(void *arg) {
    long long x = *(int *)arg;
    long long *res = malloc(2 * sizeof(long long));
    res[0] = x * x;
    res[1] = x * x * x;
    return res;
}

int main(void) {
    int num;
    printf("Enter an integer: ");
    if (scanf("%d", &num) != 1) { fprintf(stderr, "Invalid input\n"); return 1; }

    pthread_t t;
    void *ret;
    pthread_create(&t, NULL, square_cube, &num);
    pthread_join(t, &ret);

    long long *res = ret;
    printf("Square of %d = %lld\n", num, res[0]);
    printf("Cube of %d   = %lld\n", num, res[1]);
    free(res);
    return 0;
}
