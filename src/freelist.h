#ifndef FREELIST_H
#define FREELIST_H

#include <stddef.h>

typedef struct block_header {
    int size;
    struct block_header* next;
} block_header_t;

void init_free_list(block_header_t **head, void *mem, size_t mem_size);

#endif
