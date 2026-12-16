#define _POSIX_C_SOURCE 200809L

#include "html_parser.h"
#include "crawler.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

typedef struct {
    char scheme[16];
    char authority[512];
    char path[MAX_URL_LEN];
} ParsedUrl;

void link_list_init(LinkList *list) {
    if (!list) {
        return;
    }
    list->urls = NULL;
    list->count = 0;
    list->capacity = 0;
}

void link_list_free(LinkList *list) {
    if (!list) {
        return;
    }
    for (size_t i = 0; i < list->count; i++) {
        free(list->urls[i]);
    }
    free(list->urls);
    list->urls = NULL;
    list->count = 0;
    list->capacity = 0;
}

static int link_list_add_unique(LinkList *list, const char *url) {
    for (size_t i = 0; i < list->count; i++) {
        if (strcmp(list->urls[i], url) == 0) {
            return 0;
        }
    }
    if (list->count == list->capacity) {
        size_t new_cap = (list->capacity == 0) ? 16 : list->capacity * 2;
        char **tmp = realloc(list->urls, new_cap * sizeof(char *));
        if (!tmp) {
            return -1;
        }
        list->urls = tmp;
        list->capacity = new_cap;
    }
    char *copy = strdup(url);
    if (!copy) {
        return -1;
    }
    list->urls[list->count++] = copy;
    return 1;
}

int html_is_http_url(const char *url) {
    if (!url) {
        return 0;
    }
    return (strncasecmp(url, "http://", 7) == 0 ||
            strncasecmp(url, "https://", 8) == 0);
}

static void lowercase_str(char *s) {
    for (; *s; s++) {
        *s = (char)tolower((unsigned char)*s);
    }
}

static int parse_url(const char *url, ParsedUrl *out) {
    if (!url || !out || !html_is_http_url(url)) {
        return -1;
    }
    memset(out, 0, sizeof(*out));

    const char *scheme_end = strstr(url, "://");
    if (!scheme_end) {
        return -1;
    }
    size_t slen = (size_t)(scheme_end - url);
    if (slen == 0 || slen >= sizeof(out->scheme)) {
        return -1;
    }
    memcpy(out->scheme, url, slen);
    out->scheme[slen] = '\0';
    lowercase_str(out->scheme);

    const char *auth_start = scheme_end + 3;
    const char *path_start = strpbrk(auth_start, "/?#");
    size_t alen = path_start ? (size_t)(path_start - auth_start)
                             : strlen(auth_start);
    if (alen == 0 || alen >= sizeof(out->authority)) {
        return -1;
    }
    memcpy(out->authority, auth_start, alen);
    out->authority[alen] = '\0';
    lowercase_str(out->authority);

    if (!path_start || path_start[0] == '#') {
        snprintf(out->path, sizeof(out->path), "/");
    } else if (path_start[0] == '?') {
        snprintf(out->path, sizeof(out->path), "/%s", path_start);
    } else {
        snprintf(out->path, sizeof(out->path), "%s", path_start);
    }

    char *frag = strchr(out->path, '#');
    if (frag) {
        *frag = '\0';
    }
    return 0;
}

static void normalize_dot_segments(const char *in_path, char *out_path,
                                   size_t out_size) {
    const char *query = strchr(in_path, '?');
    size_t path_only_len = query ? (size_t)(query - in_path) : strlen(in_path);

    char work[MAX_URL_LEN];
    if (path_only_len >= sizeof(work)) {
        path_only_len = sizeof(work) - 1;
    }
    memcpy(work, in_path, path_only_len);
    work[path_only_len] = '\0';

    const char *segs[256];
    int seg_count = 0;
    int trailing_slash = (path_only_len > 1 && work[path_only_len - 1] == '/');

    char *saveptr = NULL;
    char *tok = strtok_r(work, "/", &saveptr);
    while (tok) {
        if (strcmp(tok, ".") == 0 || tok[0] == '\0') {
            /* skip */
        } else if (strcmp(tok, "..") == 0) {
            if (seg_count > 0) {
                seg_count--;
            }
        } else if (seg_count < 256) {
            segs[seg_count++] = tok;
        }
        tok = strtok_r(NULL, "/", &saveptr);
    }

    size_t pos = 0;
    out_path[pos++] = '/';
    for (int i = 0; i < seg_count; i++) {
        size_t slen = strlen(segs[i]);
        if (pos + slen + 2 >= out_size) {
            break;
        }
        memcpy(out_path + pos, segs[i], slen);
        pos += slen;
        if (i + 1 < seg_count || trailing_slash) {
            out_path[pos++] = '/';
        }
    }
    out_path[pos] = '\0';

    if (query && pos + strlen(query) + 1 < out_size) {
        memcpy(out_path + pos, query, strlen(query) + 1);
    }
}

static int has_non_http_scheme(const char *href) {
    for (const char *p = href; *p; p++) {
        if (*p == ':') {
            return (p != href);
        }
        if (!isalnum((unsigned char)*p) && *p != '+' && *p != '-' && *p != '.') {
            return 0;
        }
    }
    return 0;
}

int html_normalize_url(const char *base_url, const char *raw_href,
                       char *out_url, size_t out_size) {
    if (!raw_href || !out_url || out_size == 0) {
        return -1;
    }

    while (*raw_href && isspace((unsigned char)*raw_href)) {
        raw_href++;
    }
    size_t len = strlen(raw_href);
    while (len > 0 && isspace((unsigned char)raw_href[len - 1])) {
        len--;
    }
    if (len == 0 || len >= MAX_URL_LEN) {
        return -1;
    }

    char clean[MAX_URL_LEN];
    memcpy(clean, raw_href, len);
    clean[len] = '\0';

    char *frag = strchr(clean, '#');
    if (frag) {
        *frag = '\0';
    }
    if (clean[0] == '\0') {
        return -1;
    }

    if (html_is_http_url(clean)) {
        ParsedUrl p;
        if (parse_url(clean, &p) != 0) {
            return -1;
        }
        char norm_path[MAX_URL_LEN];
        normalize_dot_segments(p.path, norm_path, sizeof(norm_path));
        snprintf(out_url, out_size, "%s://%s%s", p.scheme, p.authority,
                 norm_path);
        return 0;
    }

    if (has_non_http_scheme(clean) || !base_url) {
        return -1;
    }

    ParsedUrl base;
    if (parse_url(base_url, &base) != 0) {
        return -1;
    }

    char combined[MAX_URL_LEN * 2];
    if (strncmp(clean, "//", 2) == 0) {
        int n = snprintf(combined, sizeof(combined), "%s:%s", base.scheme, clean);
        if (n < 0 || (size_t)n >= sizeof(combined)) {
            return -1;
        }
        return html_normalize_url(NULL, combined, out_url, out_size);
    }

    char raw_path[MAX_URL_LEN * 2];
    int rn = 0;
    if (clean[0] == '/') {
        rn = snprintf(raw_path, sizeof(raw_path), "%s", clean);
    } else if (clean[0] == '?') {
        char *q = strchr(base.path, '?');
        size_t base_len = q ? (size_t)(q - base.path) : strlen(base.path);
        rn = snprintf(raw_path, sizeof(raw_path), "%.*s%s", (int)base_len,
                      base.path, clean);
    } else {
        char *q = strchr(base.path, '?');
        size_t base_len = q ? (size_t)(q - base.path) : strlen(base.path);
        const char *last_slash = NULL;
        for (size_t i = 0; i < base_len; i++) {
            if (base.path[i] == '/') {
                last_slash = base.path + i;
            }
        }
        size_t dir_len = last_slash ? (size_t)(last_slash - base.path + 1) : 1;
        rn = snprintf(raw_path, sizeof(raw_path), "%.*s%s", (int)dir_len,
                      base.path, clean);
    }
    if (rn < 0 || (size_t)rn >= sizeof(raw_path)) {
        return -1;
    }

    char norm_path[MAX_URL_LEN];
    normalize_dot_segments(raw_path, norm_path, sizeof(norm_path));
    int fn = snprintf(out_url, out_size, "%s://%s%s", base.scheme,
                      base.authority, norm_path);
    return (fn >= 0 && (size_t)fn < out_size) ? 0 : -1;
}

static const char *find_anchor_tag(const char *p) {
    while (*p) {
        if (p[0] == '<' && (p[1] == 'a' || p[1] == 'A') &&
            (isspace((unsigned char)p[2]) || p[2] == '>')) {
            return p + 2;
        }
        p++;
    }
    return NULL;
}

int html_extract_links(const char *html, const char *base_url,
                       LinkList *out_links) {
    if (!html || !base_url || !out_links) {
        return -1;
    }

    const char *p = html;
    while ((p = find_anchor_tag(p)) != NULL) {
        const char *tag_end = strchr(p, '>');
        if (!tag_end) {
            break;
        }

        const char *cursor = p;
        while (cursor < tag_end) {
            if ((cursor + 4 < tag_end) &&
                strncasecmp(cursor, "href", 4) == 0 &&
                (cursor == p || isspace((unsigned char)cursor[-1]))) {
                const char *eq = cursor + 4;
                while (eq < tag_end && isspace((unsigned char)*eq)) {
                    eq++;
                }
                if (eq < tag_end && *eq == '=') {
                    eq++;
                    while (eq < tag_end && isspace((unsigned char)*eq)) {
                        eq++;
                    }
                    const char *val_start = eq;
                    const char *val_end = NULL;
                    if (eq < tag_end && (*eq == '"' || *eq == '\'')) {
                        char quote = *eq;
                        val_start = eq + 1;
                        val_end = memchr(val_start, quote,
                                         (size_t)(tag_end - val_start));
                    } else {
                        val_end = val_start;
                        while (val_end < tag_end &&
                               !isspace((unsigned char)*val_end)) {
                            val_end++;
                        }
                    }

                    if (val_end && val_end > val_start) {
                        size_t hlen = (size_t)(val_end - val_start);
                        if (hlen < MAX_URL_LEN) {
                            char raw_href[MAX_URL_LEN];
                            char resolved[MAX_URL_LEN];
                            memcpy(raw_href, val_start, hlen);
                            raw_href[hlen] = '\0';
                            if (html_normalize_url(base_url, raw_href, resolved,
                                                   sizeof(resolved)) == 0) {
                                link_list_add_unique(out_links, resolved);
                            }
                        }
                    }
                    break;
                }
            }
            cursor++;
        }
        p = tag_end + 1;
    }
    return 0;
}
