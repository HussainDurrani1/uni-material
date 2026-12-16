#ifndef QUEUE_H
#define QUEUE_H

#include <pthread.h>
#include <stddef.h>

typedef struct QueueNode {
    char *url;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *head;
    QueueNode *tail;
    size_t size;
    int active_workers;
    int stop_requested;
    int max_pages;
    int pages_claimed;
    size_t next_url_id;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} UrlQueue;

int queue_init(UrlQueue *q, int max_pages, size_t start_url_id);
void queue_destroy(UrlQueue *q);

int queue_push(UrlQueue *q, const char *url, size_t *out_size);
int queue_pop(UrlQueue *q, int thread_num, char **out_url, size_t *out_url_id);
void queue_mark_worker_done(UrlQueue *q);

void queue_request_stop(UrlQueue *q);
int queue_is_stopped(UrlQueue *q);
size_t queue_size(UrlQueue *q);
int queue_pages_claimed(UrlQueue *q);

int queue_snapshot(UrlQueue *q, char ***out_urls, size_t *out_count);
void queue_free_snapshot(char **urls, size_t count);

#endif /* QUEUE_H */
