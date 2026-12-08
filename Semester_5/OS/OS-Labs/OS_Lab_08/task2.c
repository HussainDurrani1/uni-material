// Task 2: search a string in a file using N threads.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

static char  *buf; 
static long  *line_start;
static long   nlines;
static const char *needle;

static int found = 0;    
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

struct range { int id; long from, to; };

void *search(void *arg) {
    struct range *r = arg;
    for (long ln = r->from; ln < r->to; ln++) {
        pthread_mutex_lock(&lock);
        int stop = found;
        pthread_mutex_unlock(&lock);
        if (stop) return NULL;          

        char *line = buf + line_start[ln];
        char *p = strstr(line, needle);   
        if (p) {
            pthread_mutex_lock(&lock);
            if (!found) {
                found = 1;
                printf("Thread %d found \"%s\" at line %ld, column %ld\n",
                       r->id, needle, ln + 1, (long)(p - line) + 1);
            }
	    pthread_mutex_unlock(&lock);
            return NULL;
        }
    }
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 4) { fprintf(stderr, "Usage: %s file N string\n", argv[0]); return 1; }
    int n = atoi(argv[2]);
    needle = argv[3];
    if (n < 1 || *needle == '\0') { fprintf(stderr, "Bad N or empty string\n"); return 1; }

    FILE *fp = fopen(argv[1], "rb");
    if (!fp) { perror("fopen"); return 1; }
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    buf = malloc(size + 1);
    if (fread(buf, 1, size, fp) != (size_t)size) { fprintf(stderr, "read error\n"); return 1; }
    buf[size] = '\0';
    fclose(fp);

    nlines = 1;
    for (long i = 0; i < size; i++) if (buf[i] == '\n') nlines++;
    line_start = malloc(nlines * sizeof(long));
    long k = 0;
    line_start[k++] = 0;
    for (long i = 0; i < size; i++) {
        if (buf[i] == '\n') { buf[i] = '\0'; if (k < nlines) line_start[k++] = i + 1; }
    }

    if (n > nlines) n = (int)nlines;
    pthread_t *t = malloc(n * sizeof(pthread_t));
    struct range *r = malloc(n * sizeof(struct range));
    long chunk = nlines / n;

    for (int i = 0; i < n; i++) {
        r[i].id = i;
        r[i].from = i * chunk;
        r[i].to = (i == n - 1) ? nlines : r[i].from + chunk;   /* last thread takes remainder */
        pthread_create(&t[i], NULL, search, &r[i]);
    }
    
    for (int i = 0; i < n; i++) pthread_join(t[i], NULL);

    if (!found) printf("String \"%s\" not found\n", needle);

    free(t); free(r); free(line_start); free(buf);
    return 0;
}
