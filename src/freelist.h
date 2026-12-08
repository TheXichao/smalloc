#ifndef FREELIST_H
#define FREELIST_H

#include <stddef.h>

typedef struct block_header
{
    int size;
    struct block_header *next;
} block_header_t;

void init_free_list(block_header_t **head, void *mem, size_t mem_size);
size_t get_free_block_size(block_header_t *block);
void *assign_memory_from_here(block_header_t **head, block_header_t *prev, block_header_t *block, size_t size);

static inline int header_size()
{
    return sizeof(block_header_t);
}

#endif
