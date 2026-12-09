#ifndef FREELIST_H
#define FREELIST_H

#include <stddef.h>

typedef struct block_header
{
    int size;
    struct block_header *next;
} block_header_t;

void init_free_list(block_header_t **head, void *mem, size_t mem_size);
size_t get_block_size(block_header_t *block);
void *allocate_block(block_header_t **head, block_header_t *prev, block_header_t *block, size_t size);
block_header_t *find_first_fit(block_header_t *head, size_t allocation_size, block_header_t **prev_out);

static inline int header_size()
{
    return sizeof(block_header_t);
}

#endif
