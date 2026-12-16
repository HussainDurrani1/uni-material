#include "logger.h"

#include <pthread.h>
#include <stdarg.h>
#include <stdio.h>

static pthread_mutex_t g_log_mutex = PTHREAD_MUTEX_INITIALIZER;

void logger_init(void) {
    pthread_mutex_init(&g_log_mutex, NULL);
}

void logger_destroy(void) {
    pthread_mutex_destroy(&g_log_mutex);
}

void format_thread_label(int thread_num, char *buf, size_t buf_size) {
    if (thread_num >= 1 && thread_num <= 26) {
        snprintf(buf, buf_size, "Thread %c (#%d)", 'A' + (thread_num - 1),
                 thread_num);
    } else {
        snprintf(buf, buf_size, "Thread %d (#%d)", thread_num, thread_num);
    }
}

void log_system(const char *fmt, ...) {
    va_list args;
    pthread_mutex_lock(&g_log_mutex);
    printf("[SYSTEM] ");
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);
    printf("\n");
    fflush(stdout);
    pthread_mutex_unlock(&g_log_mutex);
}

void log_saving(const char *visited_file, size_t visited_count,
                const char *queue_file, size_t queue_count) {
    pthread_mutex_lock(&g_log_mutex);
    printf("[SAVING] Progress saved -> '%s' (%zu visited) | '%s' (%zu pending)\n",
           visited_file, visited_count, queue_file, queue_count);
    fflush(stdout);
    pthread_mutex_unlock(&g_log_mutex);
}

void log_thread_fetching(int thread_num, size_t url_id, const char *url) {
    char label[32];
    format_thread_label(thread_num, label, sizeof(label));
    pthread_mutex_lock(&g_log_mutex);
    printf("[%s] [URL #%zu] Fetching %s\n", label, url_id, url);
    fflush(stdout);
    pthread_mutex_unlock(&g_log_mutex);
}

void log_thread_links(int thread_num, size_t url_id, size_t found_count,
                      size_t added_count, size_t queue_size) {
    char label[32];
    format_thread_label(thread_num, label, sizeof(label));
    pthread_mutex_lock(&g_log_mutex);
    printf("[%s] [URL #%zu] Found %zu links (%zu new added to queue | Queue: %zu)\n",
           label, url_id, found_count, added_count, queue_size);
    fflush(stdout);
    pthread_mutex_unlock(&g_log_mutex);
}

void log_thread_done(int thread_num, size_t url_id, long http_status,
                     int ok, size_t total_visited) {
    char label[32];
    format_thread_label(thread_num, label, sizeof(label));
    pthread_mutex_lock(&g_log_mutex);
    if (ok) {
        printf("[%s] [URL #%zu] Page done (HTTP %ld). Marking as visited (Total visited: %zu)\n",
               label, url_id, http_status, total_visited);
    } else {
        printf("[%s] [URL #%zu] Fetch failed (HTTP %ld). Marking as visited (Total visited: %zu)\n",
               label, url_id, http_status, total_visited);
    }
    fflush(stdout);
    pthread_mutex_unlock(&g_log_mutex);
}

void log_thread_state(int thread_num, const char *state_msg) {
    char label[32];
    format_thread_label(thread_num, label, sizeof(label));
    pthread_mutex_lock(&g_log_mutex);
    printf("[%s] %s\n", label, state_msg);
    fflush(stdout);
    pthread_mutex_unlock(&g_log_mutex);
}

void log_summary(size_t visited_total, size_t queue_remaining,
                 int crawled_this_run, int num_threads, int interrupted) {
    pthread_mutex_lock(&g_log_mutex);
    printf("\n============================================================\n");
    printf("[SUMMARY] Status: %s\n",
           interrupted ? "Interrupted (state saved for resume)" : "Completed");
    printf("[SUMMARY] Crawled this run : %d\n", crawled_this_run);
    printf("[SUMMARY] Total visited    : %zu\n", visited_total);
    printf("[SUMMARY] Pending in queue : %zu\n", queue_remaining);
    printf("[SUMMARY] Worker threads   : %d\n", num_threads);
    printf("============================================================\n");
    fflush(stdout);
    pthread_mutex_unlock(&g_log_mutex);
}
