// Task 5: Student structure passed to two threads, each returns the average
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

struct Student {
    char name[50];
    double marks[3];
};

void *average(void *arg) {
    struct Student *s = arg;
    double *avg = malloc(sizeof(double));
    *avg = (s->marks[0] + s->marks[1] + s->marks[2]) / 3.0;
    return avg;
}

int main(void) {
    struct Student s[3] = {
        { "Hussain", { 85, 90, 78 } },
        { "Ali", { 70, 65, 88 } },
	{ "Talha", { 80, 87, 69 } }
    };
    pthread_t t[3];
    void *r[3];

    for (int i = 0; i < 3; i++) pthread_create(&t[i], NULL, average, &s[i]);
    for (int i = 0; i < 3; i++) pthread_join(t[i], &r[i]);

    for (int i = 0; i < 3; i++) {
        printf("%s scored %.2f\n", s[i].name, *(double *)r[i]);
        free(r[i]);
    }
    return 0;
}
