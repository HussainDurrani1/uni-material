#ifndef CRAWLER_H
#define CRAWLER_H

#define _POSIX_C_SOURCE 200809L

#include <stddef.h>

#define MAX_URL_LEN 2048
#define DEFAULT_THREADS 4
#define DEFAULT_VISITED_FILE "visited.txt"
#define DEFAULT_QUEUE_FILE "queue.txt"
#define DEFAULT_CHECKPOINT_INTERVAL 5

typedef struct {
    const char *seed_url;
    const char *visited_file;
    const char *queue_file;
    int num_threads;
    int max_pages;           /* 0 = unlimited until queue empties */
    int checkpoint_interval; /* Save progress every N completed pages */
    int insecure_tls;        /* 1 = pass -k to curl (for self-signed tests) */
} CrawlerConfig;

int run_crawler(const CrawlerConfig *cfg);
void crawler_request_stop(void);

#endif /* CRAWLER_H */
