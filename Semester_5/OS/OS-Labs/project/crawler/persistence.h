#ifndef PERSISTENCE_H
#define PERSISTENCE_H

#include "queue.h"
#include "visited.h"
#include <stddef.h>

size_t persistence_load_visited(const char *path, VisitedSet *visited);
size_t persistence_load_queue(const char *path, UrlQueue *queue,
                              VisitedSet *visited);
int persistence_save_all(const char *visited_path, const char *queue_path,
                         VisitedSet *visited, UrlQueue *queue,
                         size_t *out_visited_count, size_t *out_queue_count);

#endif /* PERSISTENCE_H */
