#ifndef HTML_PARSER_H
#define HTML_PARSER_H

#include <stddef.h>

typedef struct {
    char **urls;
    size_t count;
    size_t capacity;
} LinkList;

void link_list_init(LinkList *list);
void link_list_free(LinkList *list);

int html_is_http_url(const char *url);
int html_normalize_url(const char *base_url, const char *raw_href,
                       char *out_url, size_t out_size);
int html_extract_links(const char *html, const char *base_url,
                       LinkList *out_links);

#endif /* HTML_PARSER_H */
