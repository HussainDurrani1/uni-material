// Task 3: pass structures to two different thread functions, return doubles.
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define PI 3.14159

typedef struct { double length, width; } Rectangle;
typedef struct { double radius; } Circle;

void *rect_area(void *arg) {
    Rectangle *r = arg;
    double *area = malloc(sizeof *area);
    if (!area) pthread_exit(NULL);
    *area = r->length * r->width;
    return area;
}

void *circle_area(void *arg) {
    Circle *c = arg;
    double *area = malloc(sizeof *area);
    if (!area) pthread_exit(NULL);
    *area = PI * c->radius * c->radius;
    return area;
}

int main(void) {
    Rectangle r = {8, 5};
    Circle c = {3};
    pthread_t t1, t2;
    void *a1, *a2;

    if (pthread_create(&t1, NULL, rect_area, &r) != 0) { perror("create 1"); return 1; }
    if (pthread_create(&t2, NULL, circle_area, &c) != 0) { perror("create 2"); return 1; }

    pthread_join(t1, &a1);
    pthread_join(t2, &a2);
    if (!a1 || !a2) { fprintf(stderr, "Thread failed\n"); return 1; }

    printf("Rectangle (%.0f x %.0f) area = %.2f\n", r.length, r.width, *(double *)a1);
    printf("Circle (radius %.0f) area = %.2f\n", c.radius, *(double *)a2);
    free(a1); free(a2);
    return 0;
}
