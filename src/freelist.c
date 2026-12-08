#include "freelist.h"

void init_free_list(block_header_t **head, void *mem, size_t mem_size) {
    block_header_t *first = (block_header_t *)mem;
    first->size = (int)(mem_size - sizeof(block_header_t)); // usable bytes after the header
    first->next = NULL;                                      // the only free block so far since we just initalised
    *head = first;
}
