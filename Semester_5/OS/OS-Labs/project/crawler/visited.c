#define _POSIX_C_SOURCE 200809L

#include "visited.h"

#include <stdlib.h>
#include <string.h>

static unsigned long hash_url(const char *str) {
    unsigned long hash = 14695981039346656037UL;
    while (*str) {
        hash ^= (unsigned char)(*str++);
        hash *= 1099511628211UL;
    }
    return hash;
}

static VisitedEntry *find_entry_locked(VisitedSet *v, const char *url,
                                       size_t *out_bucket) {
    size_t bucket = (size_t)(hash_url(url) % VISITED_BUCKETS);
    if (out_bucket) {
        *out_bucket = bucket;
    }
    for (VisitedEntry *e = v->buckets[bucket]; e != NULL; e = e->next) {
        if (strcmp(e->url, url) == 0) {
            return e;
        }
    }
    return NULL;
}

static int append_completed_locked(VisitedSet *v, const char *url) {
    if (v->completed_count == v->completed_cap) {
        size_t new_cap = (v->completed_cap == 0) ? 64 : v->completed_cap * 2;
        char **tmp = realloc(v->completed_list, new_cap * sizeof(char *));
        if (!tmp) {
            return -1;
        }
        v->completed_list = tmp;
        v->completed_cap = new_cap;
    }
    char *copy = strdup(url);
    if (!copy) {
        return -1;
    }
    v->completed_list[v->completed_count++] = copy;
    return 0;
}

int visited_init(VisitedSet *v) {
    if (!v) {
        return -1;
    }
    memset(v->buckets, 0, sizeof(v->buckets));
    v->completed_list = NULL;
    v->completed_count = 0;
    v->completed_cap = 0;
    return pthread_mutex_init(&v->mutex, NULL);
}

void visited_destroy(VisitedSet *v) {
    if (!v) {
        return;
    }
    for (size_t i = 0; i < VISITED_BUCKETS; i++) {
        VisitedEntry *e = v->buckets[i];
        while (e) {
            VisitedEntry *next = e->next;
            free(e->url);
            free(e);
            e = next;
        }
        v->buckets[i] = NULL;
    }
    for (size_t i = 0; i < v->completed_count; i++) {
        free(v->completed_list[i]);
    }
    free(v->completed_list);
    v->completed_list = NULL;
    v->completed_count = 0;
    v->completed_cap = 0;
    pthread_mutex_destroy(&v->mutex);
}

int visited_add_completed(VisitedSet *v, const char *url) {
    if (!v || !url || url[0] == '\0') {
        return 0;
    }
    pthread_mutex_lock(&v->mutex);
    size_t bucket = 0;
    VisitedEntry *existing = find_entry_locked(v, url, &bucket);
    if (existing) {
        if (!existing->completed) {
            existing->completed = 1;
            append_completed_locked(v, url);
        }
        pthread_mutex_unlock(&v->mutex);
        return 0;
    }
    VisitedEntry *entry = malloc(sizeof(VisitedEntry));
    if (!entry) {
        pthread_mutex_unlock(&v->mutex);
        return -1;
    }
    entry->url = strdup(url);
    if (!entry->url) {
        free(entry);
        pthread_mutex_unlock(&v->mutex);
        return -1;
    }
    entry->completed = 1;
    entry->next = v->buckets[bucket];
    v->buckets[bucket] = entry;
    append_completed_locked(v, url);
    pthread_mutex_unlock(&v->mutex);
    return 1;
}

int visited_try_claim(VisitedSet *v, const char *url) {
    if (!v || !url || url[0] == '\0') {
        return 0;
    }
    pthread_mutex_lock(&v->mutex);
    size_t bucket = 0;
    if (find_entry_locked(v, url, &bucket) != NULL) {
        pthread_mutex_unlock(&v->mutex);
        return 0;
    }
    VisitedEntry *entry = malloc(sizeof(VisitedEntry));
    if (!entry) {
        pthread_mutex_unlock(&v->mutex);
        return 0;
    }
    entry->url = strdup(url);
    if (!entry->url) {
        free(entry);
        pthread_mutex_unlock(&v->mutex);
        return 0;
    }
    entry->completed = 0;
    entry->next = v->buckets[bucket];
    v->buckets[bucket] = entry;
    pthread_mutex_unlock(&v->mutex);
    return 1;
}

size_t visited_mark_done(VisitedSet *v, const char *url) {
    if (!v || !url) {
        return 0;
    }
    pthread_mutex_lock(&v->mutex);
    size_t bucket = 0;
    VisitedEntry *entry = find_entry_locked(v, url, &bucket);
    if (entry) {
        if (!entry->completed) {
            entry->completed = 1;
            append_completed_locked(v, url);
        }
    } else {
        VisitedEntry *new_entry = malloc(sizeof(VisitedEntry));
        if (new_entry) {
            new_entry->url = strdup(url);
            if (new_entry->url) {
                new_entry->completed = 1;
                new_entry->next = v->buckets[bucket];
                v->buckets[bucket] = new_entry;
                append_completed_locked(v, url);
            } else {
                free(new_entry);
            }
        }
    }
    size_t total = v->completed_count;
    pthread_mutex_unlock(&v->mutex);
    return total;
}

int visited_contains(VisitedSet *v, const char *url) {
    if (!v || !url) {
        return 0;
    }
    pthread_mutex_lock(&v->mutex);
    int found = (find_entry_locked(v, url, NULL) != NULL);
    pthread_mutex_unlock(&v->mutex);
    return found;
}

size_t visited_completed_count(VisitedSet *v) {
    if (!v) {
        return 0;
    }
    pthread_mutex_lock(&v->mutex);
    size_t count = v->completed_count;
    pthread_mutex_unlock(&v->mutex);
    return count;
}

int visited_snapshot_completed(VisitedSet *v, char ***out_urls,
                               size_t *out_count) {
    if (!v || !out_urls || !out_count) {
        return -1;
    }
    *out_urls = NULL;
    *out_count = 0;

    pthread_mutex_lock(&v->mutex);
    if (v->completed_count == 0) {
        pthread_mutex_unlock(&v->mutex);
        return 0;
    }
    char **urls = malloc(v->completed_count * sizeof(char *));
    if (!urls) {
        pthread_mutex_unlock(&v->mutex);
        return -1;
    }
    for (size_t i = 0; i < v->completed_count; i++) {
        urls[i] = strdup(v->completed_list[i]);
        if (!urls[i]) {
            visited_free_snapshot(urls, i);
            pthread_mutex_unlock(&v->mutex);
            return -1;
        }
    }
    size_t count = v->completed_count;
    pthread_mutex_unlock(&v->mutex);

    *out_urls = urls;
    *out_count = count;
    return 0;
}

void visited_free_snapshot(char **urls, size_t count) {
    if (!urls) {
        return;
    }
    for (size_t i = 0; i < count; i++) {
        free(urls[i]);
    }
    free(urls);
}
