#define _POSIX_C_SOURCE 200809L

#include "http_client.h"
#include "crawler.h"

#include <errno.h>
#include <fcntl.h>
#include <spawn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/wait.h>
#include <unistd.h>

extern char **environ;

#define MAX_RESPONSE_BYTES (2 * 1024 * 1024)
#define META_MARKER "\n__CRAWLER_META__:"

static int read_all_fd(int fd, char **out_buf, size_t *out_len) {
    size_t cap = 16384;
    size_t len = 0;
    char *buf = malloc(cap);
    if (!buf) {
        return -1;
    }

    while (len < MAX_RESPONSE_BYTES) {
        if (len + 4096 + 1 > cap) {
            size_t new_cap = cap * 2;
            if (new_cap > MAX_RESPONSE_BYTES + 1) {
                new_cap = MAX_RESPONSE_BYTES + 1;
            }
            char *tmp = realloc(buf, new_cap);
            if (!tmp) {
                free(buf);
                return -1;
            }
            buf = tmp;
            cap = new_cap;
        }
        size_t to_read = cap - len - 1;
        if (to_read == 0) {
            break;
        }
        ssize_t n = read(fd, buf + len, to_read);
        if (n > 0) {
            len += (size_t)n;
        } else if (n == 0) {
            break;
        } else if (errno != EINTR) {
            free(buf);
            return -1;
        }
    }

    buf[len] = '\0';
    *out_buf = buf;
    *out_len = len;
    return 0;
}

static void parse_meta_footer(char *buf, size_t *len, HttpResponse *resp) {
    size_t marker_len = strlen(META_MARKER);
    if (*len < marker_len) {
        return;
    }
    char *pos = NULL;
    for (size_t i = *len - marker_len + 1; i > 0; i--) {
        if (memcmp(buf + i - 1, META_MARKER, marker_len) == 0) {
            pos = buf + i - 1;
            break;
        }
    }
    if (!pos) {
        return;
    }

    *pos = '\0';
    *len = (size_t)(pos - buf);

    char *meta = pos + marker_len;
    char *sep1 = strchr(meta, '|');
    if (!sep1) {
        return;
    }
    *sep1 = '\0';
    resp->status_code = strtol(meta, NULL, 10);

    char *ct = sep1 + 1;
    char *sep2 = strchr(ct, '|');
    if (sep2) {
        *sep2 = '\0';
        snprintf(resp->effective_url, sizeof(resp->effective_url), "%s",
                 sep2 + 1);
    }
    snprintf(resp->content_type, sizeof(resp->content_type), "%s", ct);
}

static int is_html_content_type(const char *ct) {
    if (!ct || ct[0] == '\0') {
        return 1;
    }
    return (strncasecmp(ct, "text/html", 9) == 0 ||
            strncasecmp(ct, "application/xhtml+xml", 21) == 0);
}

int http_fetch_page(const char *url, int insecure_tls, HttpResponse *out_resp) {
    if (!url || !out_resp) {
        return -1;
    }
    memset(out_resp, 0, sizeof(*out_resp));
    snprintf(out_resp->effective_url, sizeof(out_resp->effective_url), "%s",
             url);

    int pipefd[2];
    if (pipe(pipefd) != 0) {
        return -1;
    }

    posix_spawn_file_actions_t actions;
    posix_spawn_file_actions_init(&actions);
    posix_spawn_file_actions_addclose(&actions, pipefd[0]);
    posix_spawn_file_actions_adddup2(&actions, pipefd[1], STDOUT_FILENO);
    posix_spawn_file_actions_addclose(&actions, pipefd[1]);
    posix_spawn_file_actions_addopen(&actions, STDERR_FILENO, "/dev/null",
                                     O_WRONLY, 0);

    char *argv[18];
    int argc = 0;
    argv[argc++] = "curl";
    argv[argc++] = "-sS";
    argv[argc++] = "-L";
    argv[argc++] = "--max-redirs";
    argv[argc++] = "5";
    argv[argc++] = "--connect-timeout";
    argv[argc++] = "5";
    argv[argc++] = "--max-time";
    argv[argc++] = "12";
    argv[argc++] = "-A";
    argv[argc++] = "OSLabCrawler/1.0";
    if (insecure_tls) {
        argv[argc++] = "-k";
    }
    argv[argc++] = "-w";
    argv[argc++] = "\n__CRAWLER_META__:%{http_code}|%{content_type}|%{url_effective}";
    argv[argc++] = "--";
    argv[argc++] = (char *)url;
    argv[argc] = NULL;

    pid_t pid = 0;
    int spawn_rc = posix_spawnp(&pid, "curl", &actions, NULL, argv, environ);
    posix_spawn_file_actions_destroy(&actions);
    close(pipefd[1]);

    if (spawn_rc != 0) {
        close(pipefd[0]);
        return -1;
    }

    char *raw = NULL;
    size_t raw_len = 0;
    int read_rc = read_all_fd(pipefd[0], &raw, &raw_len);
    close(pipefd[0]);

    int status = 0;
    while (waitpid(pid, &status, 0) < 0 && errno == EINTR) {
    }

    if (read_rc != 0 || !raw) {
        free(raw);
        return -1;
    }

    parse_meta_footer(raw, &raw_len, out_resp);
    out_resp->body = raw;
    out_resp->body_len = raw_len;

    if (out_resp->status_code >= 200 && out_resp->status_code < 400 &&
        is_html_content_type(out_resp->content_type)) {
        out_resp->ok = 1;
    } else {
        out_resp->ok = 0;
    }
    return 0;
}

void http_response_free(HttpResponse *resp) {
    if (!resp) {
        return;
    }
    free(resp->body);
    resp->body = NULL;
    resp->body_len = 0;
}
