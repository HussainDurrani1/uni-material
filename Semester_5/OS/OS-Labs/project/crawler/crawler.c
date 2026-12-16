#define _POSIX_C_SOURCE 200809L

#include "crawler.h"
#include "html_parser.h"
#include "http_client.h"
#include "logger.h"
#include "persistence.h"
#include "queue.h"
#include "visited.h"

#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    const CrawlerConfig *cfg;
    UrlQueue queue;
    VisitedSet visited;
    pthread_mutex_t stats_mutex;
    int crawled_this_run;
} CrawlerContext;

typedef struct {
    CrawlerContext *ctx;
    int thread_num;
} WorkerArg;

static size_t enqueue_discovered_links(CrawlerContext *ctx,
                                       const LinkList *links,
                                       size_t *out_queue_size) {
    size_t added = 0;
    size_t qsz = queue_size(&ctx->queue);
    for (size_t i = 0; i < links->count; i++) {
        if (visited_try_claim(&ctx->visited, links->urls[i])) {
            if (queue_push(&ctx->queue, links->urls[i], &qsz) == 0) {
                added++;
            }
        }
    }
    if (out_queue_size) {
        *out_queue_size = qsz;
    }
    return added;
}

static void maybe_checkpoint(CrawlerContext *ctx) {
    int should_save = 0;
    pthread_mutex_lock(&ctx->stats_mutex);
    ctx->crawled_this_run++;
    if (ctx->cfg->checkpoint_interval > 0 &&
        (ctx->crawled_this_run % ctx->cfg->checkpoint_interval == 0)) {
        should_save = 1;
    }
    pthread_mutex_unlock(&ctx->stats_mutex);

    if (should_save) {
        size_t v_cnt = 0;
        size_t q_cnt = 0;
        if (persistence_save_all(ctx->cfg->visited_file, ctx->cfg->queue_file,
                                 &ctx->visited, &ctx->queue, &v_cnt,
                                 &q_cnt) == 0) {
            log_saving(ctx->cfg->visited_file, v_cnt, ctx->cfg->queue_file,
                       q_cnt);
        }
    }
}

static void process_url(CrawlerContext *ctx, int thread_num, const char *url,
                        size_t url_id) {
    log_thread_fetching(thread_num, url_id, url);

    HttpResponse resp;
    int fetch_rc = http_fetch_page(url, ctx->cfg->insecure_tls, &resp);

    if (fetch_rc == 0 && resp.ok && resp.body) {
        LinkList links;
        link_list_init(&links);
        html_extract_links(resp.body, resp.effective_url, &links);

        size_t qsz = 0;
        size_t added = enqueue_discovered_links(ctx, &links, &qsz);
        log_thread_links(thread_num, url_id, links.count, added, qsz);
        link_list_free(&links);
    }

    size_t total_visited = visited_mark_done(&ctx->visited, url);
    log_thread_done(thread_num, url_id,
                    (fetch_rc == 0) ? resp.status_code : 0,
                    (fetch_rc == 0 && resp.ok), total_visited);

    http_response_free(&resp);
    maybe_checkpoint(ctx);
}

static void *worker_thread_fn(void *arg) {
    WorkerArg *w = (WorkerArg *)arg;
    CrawlerContext *ctx = w->ctx;
    int thread_num = w->thread_num;

    char *url = NULL;
    size_t url_id = 0;
    while (queue_pop(&ctx->queue, thread_num, &url, &url_id)) {
        process_url(ctx, thread_num, url, url_id);
        free(url);
        url = NULL;
        queue_mark_worker_done(&ctx->queue);
    }

    log_thread_state(thread_num, "Exiting (no more work)");
    return NULL;
}

static void *signal_watcher_fn(void *arg) {
    CrawlerContext *ctx = (CrawlerContext *)arg;
    sigset_t set;
    sigemptyset(&set);
    sigaddset(&set, SIGINT);
    sigaddset(&set, SIGTERM);
    sigaddset(&set, SIGUSR1);

    int sig = 0;
    while (sigwait(&set, &sig) == 0) {
        if (sig == SIGINT || sig == SIGTERM) {
            log_system("Signal %d received. Stopping workers and saving state...",
                       sig);
            queue_request_stop(&ctx->queue);
            break;
        }
        if (sig == SIGUSR1) {
            break;
        }
    }
    return NULL;
}

static void setup_initial_frontier(CrawlerContext *ctx) {
    size_t loaded_visited =
        persistence_load_visited(ctx->cfg->visited_file, &ctx->visited);
    log_system("Loading '%s'... %zu URLs found", ctx->cfg->visited_file,
               loaded_visited);

    size_t loaded_queue = persistence_load_queue(
        ctx->cfg->queue_file, &ctx->queue, &ctx->visited);
    if (loaded_queue > 0) {
        log_system("Loading '%s'... %zu pending URLs restored",
                   ctx->cfg->queue_file, loaded_queue);
    }

    char norm_seed[MAX_URL_LEN];
    if (html_normalize_url(NULL, ctx->cfg->seed_url, norm_seed,
                           sizeof(norm_seed)) != 0) {
        snprintf(norm_seed, sizeof(norm_seed), "%s", ctx->cfg->seed_url);
    }

    if (queue_size(&ctx->queue) == 0 &&
        !visited_contains(&ctx->visited, norm_seed)) {
        if (visited_try_claim(&ctx->visited, norm_seed)) {
            queue_push(&ctx->queue, norm_seed, NULL);
            log_system("Added seed URL to queue: %s", norm_seed);
        }
    } else if (queue_size(&ctx->queue) == 0) {
        log_system("Seed URL already visited and queue is empty.");
    }
}

int run_crawler(const CrawlerConfig *cfg) {
    if (!cfg || !cfg->seed_url) {
        return 1;
    }

    logger_init();

    CrawlerContext ctx;
    ctx.cfg = cfg;
    ctx.crawled_this_run = 0;
    pthread_mutex_init(&ctx.stats_mutex, NULL);

    if (visited_init(&ctx.visited) != 0) {
        pthread_mutex_destroy(&ctx.stats_mutex);
        logger_destroy();
        return 1;
    }

    size_t existing_visited =
        persistence_load_visited(cfg->visited_file, &ctx.visited);
    /* Reinitialize visited cleanly inside setup_initial_frontier after getting start ID */
    visited_destroy(&ctx.visited);
    if (visited_init(&ctx.visited) != 0 ||
        queue_init(&ctx.queue, cfg->max_pages, existing_visited + 1) != 0) {
        visited_destroy(&ctx.visited);
        pthread_mutex_destroy(&ctx.stats_mutex);
        logger_destroy();
        return 1;
    }

    setup_initial_frontier(&ctx);

    sigset_t sigset;
    sigemptyset(&sigset);
    sigaddset(&sigset, SIGINT);
    sigaddset(&sigset, SIGTERM);
    sigaddset(&sigset, SIGUSR1);
    pthread_sigmask(SIG_BLOCK, &sigset, NULL);

    pthread_t sig_thread;
    int sig_thread_ok =
        (pthread_create(&sig_thread, NULL, signal_watcher_fn, &ctx) == 0);

    int n_threads = cfg->num_threads > 0 ? cfg->num_threads : DEFAULT_THREADS;
    log_system("Starting %d worker threads (Max pages this run: %s)",
               n_threads, cfg->max_pages > 0 ? "limited" : "unlimited");
    if (cfg->max_pages > 0) {
        log_system("Page limit for this run: %d", cfg->max_pages);
    }

    pthread_t *threads = calloc((size_t)n_threads, sizeof(pthread_t));
    WorkerArg *args = calloc((size_t)n_threads, sizeof(WorkerArg));
    if (!threads || !args) {
        free(threads);
        free(args);
        if (sig_thread_ok) {
            pthread_kill(sig_thread, SIGUSR1);
            pthread_join(sig_thread, NULL);
        }
        queue_destroy(&ctx.queue);
        visited_destroy(&ctx.visited);
        pthread_mutex_destroy(&ctx.stats_mutex);
        logger_destroy();
        return 1;
    }

    int spawned = 0;
    for (int i = 0; i < n_threads; i++) {
        args[i].ctx = &ctx;
        args[i].thread_num = i + 1;
        if (pthread_create(&threads[i], NULL, worker_thread_fn, &args[i]) == 0) {
            spawned++;
        }
    }

    for (int i = 0; i < spawned; i++) {
        pthread_join(threads[i], NULL);
    }

    if (sig_thread_ok) {
        pthread_kill(sig_thread, SIGUSR1);
        pthread_join(sig_thread, NULL);
    }

    size_t final_visited = 0;
    size_t final_queue = 0;
    if (persistence_save_all(cfg->visited_file, cfg->queue_file, &ctx.visited,
                             &ctx.queue, &final_visited, &final_queue) == 0) {
        log_saving(cfg->visited_file, final_visited, cfg->queue_file,
                   final_queue);
    }

    log_summary(final_visited, final_queue, ctx.crawled_this_run, spawned,
                queue_is_stopped(&ctx.queue));

    free(threads);
    free(args);
    queue_destroy(&ctx.queue);
    visited_destroy(&ctx.visited);
    pthread_mutex_destroy(&ctx.stats_mutex);
    logger_destroy();
    return 0;
}
