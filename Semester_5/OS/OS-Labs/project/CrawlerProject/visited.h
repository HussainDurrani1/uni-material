#ifndef VISITED_H
#define VISITED_H

#include <pthread.h>
#include <stddef.h>

#define VISITED_BUCKETS 4096

typedef struct VisitedEntry {
    char *url;
    int completed; /* 1 = finished crawling, 0 = queued or in-flight */
    struct VisitedEntry *next;
} VisitedEntry;

typedef struct {
    VisitedEntry *buckets[VISITED_BUCKETS];
    char **completed_list;
    size_t completed_count;
    size_t completed_cap;
    pthread_mutex_t mutex;
} VisitedSet;

int visited_init(VisitedSet *v);
void visited_destroy(VisitedSet *v);

int visited_add_completed(VisitedSet *v, const char *url);
int visited_try_claim(VisitedSet *v, const char *url);
size_t visited_mark_done(VisitedSet *v, const char *url);
int visited_contains(VisitedSet *v, const char *url);
size_t visited_completed_count(VisitedSet *v);

int visited_snapshot_completed(VisitedSet *v, char ***out_urls, size_t *out_count);
void visited_free_snapshot(char **urls, size_t count);

#endif /* VISITED_H */
