// Task 6: sum of an array of 10 integers using exactly two threads
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

struct part {
    int *start; 
    int  count;
    long sum;   
};

void *add(void *arg) {
    struct part *p = arg;
    p->sum = 0;
    for (int i = 0; i < p->count; i++) p->sum += p->start[i];
    return NULL;
}

int main(void) {
    int a[10] = { 4, 8, 15, 16, 23, 42, 1, 2, 3, 5 };
    struct part p[2] = {
        { &a[0], 5, 0 },     
        { &a[5], 5, 0 }      
    };
    pthread_t t[2];

    for (int i = 0; i < 2; i++) pthread_create(&t[i], NULL, add, &p[i]);
    for (int i = 0; i < 2; i++) pthread_join(t[i], NULL);

    printf("Sum of first half  = %ld\n", p[0].sum);
    printf("Sum of second half = %ld\n", p[1].sum);
    printf("Total = %ld\n", p[0].sum + p[1].sum);
    return 0;
}
