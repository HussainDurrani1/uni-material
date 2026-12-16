#include <stdio.h>
#include <pthread.h>

int a = 10, b = 5;
int r1, r2, r3, r4;

void* T1(void* arg)
{
    r1 = a + b;
    printf("Addition = %d\n", r1);
    return NULL;
}

void* T2(void* arg)
{
    r2 = a - b;
    printf("Subtraction = %d\n", r2);
    return NULL;
}

void* T3(void* arg)
{
    r3 = a * b;
    printf("Multiplication = %d\n", r3);
    return NULL;
}

void* T4(void* arg)
{
    r4 = a / b;
    printf("Division = %d\n", r4);
    return NULL;
}

int main()
{
    pthread_t t1, t2, t3, t4;

    pthread_create(&t1, NULL, T1, NULL);
    pthread_create(&t2, NULL, T2, NULL);
    pthread_create(&t3, NULL, T3, NULL);
    pthread_create(&t4, NULL, T4, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);
    pthread_join(t4, NULL);

    return 0;
}
