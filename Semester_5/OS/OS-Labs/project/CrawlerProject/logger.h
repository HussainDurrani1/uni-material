#ifndef LOGGER_H
#define LOGGER_H

#include <stddef.h>

void logger_init(void);
void logger_destroy(void);

void format_thread_label(int thread_num, char *buf, size_t buf_size);

void log_system(const char *fmt, ...);
void log_saving(const char *visited_file, size_t visited_count,
                const char *queue_file, size_t queue_count);
void log_thread_fetching(int thread_num, size_t url_id, const char *url);
void log_thread_links(int thread_num, size_t url_id, size_t found_count,
                      size_t added_count, size_t queue_size);
void log_thread_done(int thread_num, size_t url_id, long http_status,
                     int ok, size_t total_visited);
void log_thread_state(int thread_num, const char *state_msg);
void log_summary(size_t visited_total, size_t queue_remaining,
                 int crawled_this_run, int num_threads, int interrupted);

#endif /* LOGGER_H */
