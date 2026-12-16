#define _POSIX_C_SOURCE 200809L

#include "crawler.h"
#include "html_parser.h"

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void print_usage(const char *prog) {
    printf("Usage: %s [options] <seed_url> [num_threads] [max_pages]\n", prog);
    printf("Options:\n");
    printf("  -t <num>    Number of worker threads (default: %d)\n",
           DEFAULT_THREADS);
    printf("  -m <num>    Max pages to crawl this run (default: 0 = unlimited)\n");
    printf("  -v <file>   Visited URLs file (default: %s)\n",
           DEFAULT_VISITED_FILE);
    printf("  -q <file>   Pending queue file (default: %s)\n",
           DEFAULT_QUEUE_FILE);
    printf("  -c <num>    Checkpoint save interval in pages (default: %d)\n",
           DEFAULT_CHECKPOINT_INTERVAL);
    printf("  -k          Allow insecure/self-signed TLS certificates\n");
    printf("  -h          Show this help message\n");
    printf("\nExamples:\n");
    printf("  %s https://example.com 4 20\n", prog);
    printf("  %s -t 4 -m 10 https://example.com\n", prog);
}

static int parse_int_arg(const char *s, int min_val, int *out) {
    char *end = NULL;
    long val = strtol(s, &end, 10);
    if (!s[0] || (end && *end != '\0') || val < min_val || val > 1000000) {
        return -1;
    }
    *out = (int)val;
    return 0;
}

int main(int argc, char *argv[]) {
    signal(SIGPIPE, SIG_IGN);

    CrawlerConfig cfg = {
        .seed_url = NULL,
        .visited_file = DEFAULT_VISITED_FILE,
        .queue_file = DEFAULT_QUEUE_FILE,
        .num_threads = DEFAULT_THREADS,
        .max_pages = 0,
        .checkpoint_interval = DEFAULT_CHECKPOINT_INTERVAL,
        .insecure_tls = 0,
    };

    const char *positional[3] = {NULL, NULL, NULL};
    int pos_count = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            return 0;
        } else if (strcmp(argv[i], "-k") == 0) {
            cfg.insecure_tls = 1;
        } else if (strcmp(argv[i], "-t") == 0 && i + 1 < argc) {
            if (parse_int_arg(argv[++i], 1, &cfg.num_threads) != 0) {
                fprintf(stderr, "Invalid thread count.\n");
                return 1;
            }
        } else if (strcmp(argv[i], "-m") == 0 && i + 1 < argc) {
            if (parse_int_arg(argv[++i], 0, &cfg.max_pages) != 0) {
                fprintf(stderr, "Invalid max pages value.\n");
                return 1;
            }
        } else if (strcmp(argv[i], "-c") == 0 && i + 1 < argc) {
            if (parse_int_arg(argv[++i], 0, &cfg.checkpoint_interval) != 0) {
                fprintf(stderr, "Invalid checkpoint interval.\n");
                return 1;
            }
        } else if (strcmp(argv[i], "-v") == 0 && i + 1 < argc) {
            cfg.visited_file = argv[++i];
        } else if (strcmp(argv[i], "-q") == 0 && i + 1 < argc) {
            cfg.queue_file = argv[++i];
        } else if (argv[i][0] == '-') {
            fprintf(stderr, "Unknown or incomplete option: %s\n", argv[i]);
            print_usage(argv[0]);
            return 1;
        } else if (pos_count < 3) {
            positional[pos_count++] = argv[i];
        } else {
            fprintf(stderr, "Too many positional arguments.\n");
            print_usage(argv[0]);
            return 1;
        }
    }

    if (pos_count >= 1) {
        cfg.seed_url = positional[0];
    }
    if (pos_count >= 2 &&
        parse_int_arg(positional[1], 1, &cfg.num_threads) != 0) {
        fprintf(stderr, "Invalid thread count: %s\n", positional[1]);
        return 1;
    }
    if (pos_count >= 3 &&
        parse_int_arg(positional[2], 0, &cfg.max_pages) != 0) {
        fprintf(stderr, "Invalid max pages: %s\n", positional[2]);
        return 1;
    }

    if (!cfg.seed_url || !html_is_http_url(cfg.seed_url)) {
        fprintf(stderr, "Error: Please provide a valid http:// or https:// seed URL.\n\n");
        print_usage(argv[0]);
        return 1;
    }

    return run_crawler(&cfg);
}
