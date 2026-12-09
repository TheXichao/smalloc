#include "freelist.h"

void init_free_list(block_header_t **head, void *mem, size_t mem_size) {
    block_header_t *first = (block_header_t *)mem;
    first->size = (int)(mem_size - sizeof(block_header_t)); // usable bytes after the header
    first->next = NULL;                                      // the only free block so far since we just initalised
    *head = first;
}

size_t get_block_size(block_header_t *block) {
    return (size_t)block->size;
}

block_header_t *find_first_fit(block_header_t *head, size_t allocation_size, block_header_t **prev_out){
    block_header_t *prev = NULL;
    block_header_t *current = head;
    while (current != NULL)
    {
        if (get_block_size(current) >= allocation_size)
        {
            *prev_out = prev;
            return current;
        }
        prev = current;
        current = current->next;
    }
    *prev_out = NULL;
    return NULL;
}

block_header_t *find_best_fit(block_header_t *head, size_t allocation_size, block_header_t **prev_out){
    block_header_t *prev = NULL;
    block_header_t *current = head;

    block_header_t *best_prev = NULL;
    block_header_t *best = NULL;
        
    while (current != NULL)
    {
        if(get_block_size(current) >= allocation_size && (best == NULL ||get_block_size(current) < get_block_size(best))){
            best_prev = prev;
            best = current;
        }
        prev = current;
        current = current->next;

    } 
    *prev_out = best_prev;
    return best;
}



void *allocate_block(block_header_t **head, block_header_t *prev, block_header_t *block, size_t size) {
    block_header_t *replacement;

    // split only if the leftover can hold its own header plus at least 1 byte
    if (get_block_size(block) >= size + sizeof(block_header_t) + 1) {
        block_header_t *remainder = (block_header_t *)((char *)block + sizeof(block_header_t) + size);
        remainder->size = (int)(get_block_size(block) - size - sizeof(block_header_t));
        remainder->next = block->next;
        replacement = remainder;
        block->size = (int)size;
    } else {
        // too small to split: hand out the whole block (size stays as is)
        replacement = block->next;
    }

    // unlink block from the list, putting the remainder (if any) in its place
    if (prev == NULL) {
        *head = replacement;
    } else {
        prev->next = replacement;
    }

    block->next = NULL;
    return (char *)block + sizeof(block_header_t);
}
