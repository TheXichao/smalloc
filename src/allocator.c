#include <stddef.h>
#include <sys/mman.h>
#include <stdio.h>
#include "freelist.h"
#include "../include/allocator.h"

// pointer to the head of the list which links to the rest of the free spaces
static block_header_t *list_head = NULL;
// initialised once when we have our memory allocated
static void *heap_start = NULL;

// helper function declarations
void *get_mem_block(void *addr, size_t mem_size);

// definitions
void init_allocator(size_t region_size)
{
    // this function is responsible obtaining a chunk of memory using mmap and then initialise the free list acccoridingly
    if (heap_start == NULL)
    {
        void *mem = get_mem_block(NULL, region_size);
        if (mem == NULL)
            return;
        heap_start = mem;
        init_free_list(&list_head, mem, region_size);
    }
}

void *smalloc(size_t size)
{
    // if we dont have a block of memory for the process yet get that first
    if (heap_start == NULL)
    {
        init_allocator(MEM_SIZE);
        if (heap_start == NULL)
            return NULL;
    }
    if (size == 0)
        return NULL;

    // iterate through the free list and allocate the first block that's large enough
    block_header_t *prev = NULL;
    block_header_t *current = list_head;
    while (current != NULL)
    {
        if (get_free_block_size(current) >= size)
        {
            return assign_memory_from_here(&list_head, prev, current, size);
        }
        prev = current;
        current = current->next;
    }
    return NULL;
}

void sfree(void *ptr)
{
    if (!ptr) // if no cell to free
    {
        fprintf(stderr, "sfree: invalid pointer\n");
        return;
    }

    block_header_t *node = ptr - header_size(); // byte-wise arithmetic might not work
    // might need to replace with
    // block_header_t *node = (block_header_t *)((char *)ptr - header_size());

    node->next = list_head;
    list_head = node;
}

void merge()
{
    block_header_t *node = list_head;

    while (node && node->next)
    {
        char *node_end = (char *)node + header_size() + node->size;
        if (node_end == (char *)node->next)
        {
            node->size += header_size() + node->next->size;
            node->next = node->next->next;
        }
        else
            node = node->next;
    }
}
// utilities used by the tests
void allocator_list_dump(void)
{
}

size_t allocator_free_mem_size(void)
{
    return 0;
}

size_t allocator_req_mem(size_t n)
{
    return 0;
}

void allocator_stats(size_t *N, size_t *F, size_t *L)
{
}

// helper funciton implementation

void *get_mem_block(void *addr, size_t mem_size)
{
    // obtain memory block code, as provided by materials
    void *h_ptr = mmap(
        addr,                        // starting address hint (NULL lets kernel choose)
        mem_size,                    // number of bytes requested
        PROT_READ | PROT_WRITE,      // memory should be readable and writable
        MAP_PRIVATE | MAP_ANONYMOUS, // private mapping, not backed by a file
        -1,                          // no file descriptor needed
        0                            // offset must be zero for MAP_ANONYMOUS
    );

    if (h_ptr == MAP_FAILED)
    {
        return NULL; // return NULL if mmap fails
    }
    return h_ptr; // otherwise return the allocated memory
}
