#define _POSIX_C_SOURCE 200809L

#include "persistence.h"
#include "crawler.h"

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static pthread_mutex_t g_save_mutex = PTHREAD_MUTEX_INITIALIZER;

static void trim_line(char *line) {
    size_t len = strlen(line);
    while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r' ||
                       line[len - 1] == ' ' || line[len - 1] == '\t')) {
        line[--len] = '\0';
    }
}

static int write_lines_atomic(const char *path, char **lines, size_t count) {
    char tmp_path[4096];
    snprintf(tmp_path, sizeof(tmp_path), "%s.tmp", path);

    FILE *fp = fopen(tmp_path, "w");
    if (!fp) {
        return -1;
    }
    for (size_t i = 0; i < count; i++) {
        if (fprintf(fp, "%s\n", lines[i]) < 0) {
            fclose(fp);
            remove(tmp_path);
            return -1;
        }
    }
    if (fclose(fp) != 0) {
        remove(tmp_path);
        return -1;
    }
    if (rename(tmp_path, path) != 0) {
        remove(tmp_path);
        return -1;
    }
    return 0;
}

size_t persistence_load_visited(const char *path, VisitedSet *visited) {
    FILE *fp = fopen(path, "r");
    if (!fp) {
        return 0;
    }
    char line[MAX_URL_LEN];
    size_t loaded = 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        trim_line(line);
        if (line[0] == '\0') {
            continue;
        }
        if (visited_add_completed(visited, line) > 0) {
            loaded++;
        }
    }
    fclose(fp);
    return loaded;
}

size_t persistence_load_queue(const char *path, UrlQueue *queue,
                              VisitedSet *visited) {
    FILE *fp = fopen(path, "r");
    if (!fp) {
        return 0;
    }
    char line[MAX_URL_LEN];
    size_t loaded = 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        trim_line(line);
        if (line[0] == '\0') {
            continue;
        }
        if (visited_try_claim(visited, line)) {
            if (queue_push(queue, line, NULL) == 0) {
                loaded++;
            }
        }
    }
    fclose(fp);
    return loaded;
}

int persistence_save_all(const char *visited_path, const char *queue_path,
                         VisitedSet *visited, UrlQueue *queue,
                         size_t *out_visited_count, size_t *out_queue_count) {
    char **visited_urls = NULL;
    size_t visited_count = 0;
    char **queue_urls = NULL;
    size_t queue_count = 0;

    if (visited_snapshot_completed(visited, &visited_urls, &visited_count) != 0) {
        return -1;
    }
    if (queue_snapshot(queue, &queue_urls, &queue_count) != 0) {
        visited_free_snapshot(visited_urls, visited_count);
        return -1;
    }

    pthread_mutex_lock(&g_save_mutex);
    int err1 = write_lines_atomic(visited_path, visited_urls, visited_count);
    int err2 = write_lines_atomic(queue_path, queue_urls, queue_count);
    pthread_mutex_unlock(&g_save_mutex);

    visited_free_snapshot(visited_urls, visited_count);
    queue_free_snapshot(queue_urls, queue_count);

    if (out_visited_count) {
        *out_visited_count = visited_count;
    }
    if (out_queue_count) {
        *out_queue_count = queue_count;
    }
    return (err1 == 0 && err2 == 0) ? 0 : -1;
}
