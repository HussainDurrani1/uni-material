#ifndef HTTP_CLIENT_H
#define HTTP_CLIENT_H

#include <stddef.h>

typedef struct {
    char *body;
    size_t body_len;
    long status_code;
    char content_type[128];
    char effective_url[2048];
    int ok;
} HttpResponse;

int http_fetch_page(const char *url, int insecure_tls, HttpResponse *out_resp);
void http_response_free(HttpResponse *resp);

#endif /* HTTP_CLIENT_H */
