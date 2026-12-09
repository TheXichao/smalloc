#include <stddef.h>
#include <sys/mman.h>
#include <stdio.h>
#include "freelist.h"
#include "../include/allocator.h"

typedef enum
{
    ARENA_TINY,
    ARENA_SMALL,
    ARENA_MEDIUM
} arena_kind_t;

// pointer to the head of the list which links to the rest of the free spaces
static block_header_t *list_head_tiny = NULL;
static block_header_t *list_head_small = NULL;
static block_header_t *list_head_medium = NULL;
// initialised once when we have our memory allocated
static void *heap_start_tiny = NULL;
static void *heap_start_small = NULL;
static void *heap_start_medium = NULL;

static arena_kind_t classify_arena(size_t size)
{
    if (size <= 256)
        return ARENA_TINY;
    if (size <= 8192)
        return ARENA_SMALL;
    return ARENA_MEDIUM;
}

// helper function declarations
void *get_mem_block(void *addr, size_t mem_size);

// maps the arena if it hasn't been mapped yet, then initialises its free list
static void init_arena(void **heap_start, block_header_t **list_head)
{
    if (*heap_start != NULL)
        return; // already set up, the list is just full

    void *mem = get_mem_block(NULL, MEM_SIZE / 3);
    if (mem == NULL)
        return;
    *heap_start = mem;
    init_free_list(list_head, mem, MEM_SIZE / 3);
}

void *smalloc(size_t size)
{
    if (size == 0)
        return NULL;

    // pick the free list and heap that serve this size
    block_header_t **list_head = NULL;
    void **heap_start = NULL;
    switch (classify_arena(size))
    {
    case ARENA_TINY:
        list_head = &list_head_tiny;
        heap_start = &heap_start_tiny;
        break;
    case ARENA_SMALL:
        list_head = &list_head_small;
        heap_start = &heap_start_small;
        break;
    case ARENA_MEDIUM:
        list_head = &list_head_medium;
        heap_start = &heap_start_medium;
        break;
    }

    // if we dont have a block of memory for this arena yet get that first
    if (*list_head == NULL)
    {
        init_arena(heap_start, list_head);
        if (*heap_start == NULL)
            return NULL;
    }

    // iterate through the free list and allocate the first block that's large enough
    block_header_t *prev_address;
    block_header_t *block_address = find_first_fit(*list_head, size, &prev_address);
    if (block_address == NULL)
        return NULL; // no free block is large enough
    return allocate_block(list_head, prev_address, block_address, size);
}
static int in_arena(const void *ptr, const void *start)
{
    return start != NULL && (const char *)ptr >= (const char *)start && (const char *)ptr < (const char *)start + MEM_SIZE / 3;
}

void merge(block_header_t *head)
{
    block_header_t *node = head;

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

void sfree(void *ptr)
{
    if (!ptr) // if no cell to free
    {
        fprintf(stderr, "sfree: invalid pointer\n");
        return;
    }

    block_header_t *node = (block_header_t *)((char *)ptr - header_size());

    block_header_t **head;
    if (in_arena(ptr, heap_start_tiny))
        head = &list_head_tiny;
    else if (in_arena(ptr, heap_start_small))
        head = &list_head_small;
    else if (in_arena(ptr, heap_start_medium))
        head = &list_head_medium;
    else
        return;

    // linked-list order insert so that merge works properly
    block_header_t *prev = NULL;
    block_header_t **link = head;

    while (*link != NULL && *link < node)
    {
        prev = *link;
        link = &(*link)->next;
    }
    // basically it used to fail if sfree same ptr twice, so need to check if the loc is actually occupied
    if (*link == node)
        return;
    // Basically check if it is within the freed block, especially important after merging consequtive blocks
    if (prev != NULL && (char *)node < (char *)prev + header_size() + prev->size)
        return;

    node->next = *link; // node points to whatever came next
    *link = node;

    merge(*head);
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
