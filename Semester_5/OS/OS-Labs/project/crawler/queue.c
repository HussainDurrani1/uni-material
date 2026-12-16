#define _POSIX_C_SOURCE 200809L

#include "queue.h"
#include "logger.h"

#include <stdlib.h>
#include <string.h>

int queue_init(UrlQueue *q, int max_pages, size_t start_url_id) {
    if (!q) {
        return -1;
    }
    q->head = NULL;
    q->tail = NULL;
    q->size = 0;
    q->active_workers = 0;
    q->stop_requested = 0;
    q->max_pages = max_pages;
    q->pages_claimed = 0;
    q->next_url_id = start_url_id;
    if (pthread_mutex_init(&q->mutex, NULL) != 0) {
        return -1;
    }
    if (pthread_cond_init(&q->cond, NULL) != 0) {
        pthread_mutex_destroy(&q->mutex);
        return -1;
    }
    return 0;
}

void queue_destroy(UrlQueue *q) {
    if (!q) {
        return;
    }
    QueueNode *curr = q->head;
    while (curr) {
        QueueNode *next = curr->next;
        free(curr->url);
        free(curr);
        curr = next;
    }
    q->head = NULL;
    q->tail = NULL;
    q->size = 0;
    pthread_cond_destroy(&q->cond);
    pthread_mutex_destroy(&q->mutex);
}

int queue_push(UrlQueue *q, const char *url, size_t *out_size) {
    if (!q || !url) {
        return -1;
    }
    QueueNode *node = malloc(sizeof(QueueNode));
    if (!node) {
        return -1;
    }
    node->url = strdup(url);
    if (!node->url) {
        free(node);
        return -1;
    }
    node->next = NULL;

    pthread_mutex_lock(&q->mutex);
    if (q->tail) {
        q->tail->next = node;
        q->tail = node;
    } else {
        q->head = node;
        q->tail = node;
    }
    q->size++;
    if (out_size) {
        *out_size = q->size;
    }
    pthread_cond_signal(&q->cond);
    pthread_mutex_unlock(&q->mutex);
    return 0;
}

int queue_pop(UrlQueue *q, int thread_num, char **out_url, size_t *out_url_id) {
    if (!q || !out_url || !out_url_id) {
        return 0;
    }

    pthread_mutex_lock(&q->mutex);
    int announced_wait = 0;

    while (1) {
        if (q->stop_requested) {
            pthread_cond_broadcast(&q->cond);
            pthread_mutex_unlock(&q->mutex);
            return 0;
        }
        if (q->max_pages > 0 && q->pages_claimed >= q->max_pages) {
            pthread_cond_broadcast(&q->cond);
            pthread_mutex_unlock(&q->mutex);
            return 0;
        }
        if (q->head != NULL) {
            QueueNode *node = q->head;
            q->head = node->next;
            if (q->head == NULL) {
                q->tail = NULL;
            }
            q->size--;
            q->active_workers++;
            q->pages_claimed++;
            *out_url = node->url;
            *out_url_id = q->next_url_id++;
            free(node);
            pthread_mutex_unlock(&q->mutex);
            return 1;
        }
        if (q->active_workers == 0) {
            pthread_cond_broadcast(&q->cond);
            pthread_mutex_unlock(&q->mutex);
            return 0;
        }
        if (!announced_wait) {
            announced_wait = 1;
            pthread_mutex_unlock(&q->mutex);
            log_thread_state(thread_num, "Queue empty, waiting for new links...");
            pthread_mutex_lock(&q->mutex);
            continue;
        }
        pthread_cond_wait(&q->cond, &q->mutex);
    }
}

void queue_mark_worker_done(UrlQueue *q) {
    if (!q) {
        return;
    }
    pthread_mutex_lock(&q->mutex);
    if (q->active_workers > 0) {
        q->active_workers--;
    }
    if (q->active_workers == 0 && q->head == NULL) {
        pthread_cond_broadcast(&q->cond);
    }
    pthread_mutex_unlock(&q->mutex);
}

void queue_request_stop(UrlQueue *q) {
    if (!q) {
        return;
    }
    pthread_mutex_lock(&q->mutex);
    q->stop_requested = 1;
    pthread_cond_broadcast(&q->cond);
    pthread_mutex_unlock(&q->mutex);
}

int queue_is_stopped(UrlQueue *q) {
    if (!q) {
        return 1;
    }
    pthread_mutex_lock(&q->mutex);
    int stopped = q->stop_requested;
    pthread_mutex_unlock(&q->mutex);
    return stopped;
}

size_t queue_size(UrlQueue *q) {
    if (!q) {
        return 0;
    }
    pthread_mutex_lock(&q->mutex);
    size_t sz = q->size;
    pthread_mutex_unlock(&q->mutex);
    return sz;
}

int queue_pages_claimed(UrlQueue *q) {
    if (!q) {
        return 0;
    }
    pthread_mutex_lock(&q->mutex);
    int count = q->pages_claimed;
    pthread_mutex_unlock(&q->mutex);
    return count;
}

int queue_snapshot(UrlQueue *q, char ***out_urls, size_t *out_count) {
    if (!q || !out_urls || !out_count) {
        return -1;
    }
    *out_urls = NULL;
    *out_count = 0;

    pthread_mutex_lock(&q->mutex);
    if (q->size == 0) {
        pthread_mutex_unlock(&q->mutex);
        return 0;
    }
    char **urls = malloc(q->size * sizeof(char *));
    if (!urls) {
        pthread_mutex_unlock(&q->mutex);
        return -1;
    }
    size_t i = 0;
    for (QueueNode *curr = q->head; curr != NULL; curr = curr->next) {
        urls[i] = strdup(curr->url);
        if (!urls[i]) {
            queue_free_snapshot(urls, i);
            pthread_mutex_unlock(&q->mutex);
            return -1;
        }
        i++;
    }
    pthread_mutex_unlock(&q->mutex);

    *out_urls = urls;
    *out_count = i;
    return 0;
}

void queue_free_snapshot(char **urls, size_t count) {
    if (!urls) {
        return;
    }
    for (size_t i = 0; i < count; i++) {
        free(urls[i]);
    }
    free(urls);
}
