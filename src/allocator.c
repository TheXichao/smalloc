#include <stddef.h>
#include <sys/mman.h>
#include "freelist.h"
#include "../include/allocator.h"

// pointer to the head of the list which links to the rest of the free spaces
static block_header_t *list_head = NULL; 
// initialised once when we have our memory allocated
static void *heap_start = NULL;

// helper function declarations
void *get_mem_block(void *addr, size_t mem_size);



// definitions
void init_allocator(size_t region_size){
    // this function is responsible obtaining a chunk of memory using mmap and then initialise the free list acccoridingly
    if (heap_start == NULL){
        void *mem = get_mem_block(NULL, region_size);
        if (mem == NULL) return;                 
        heap_start = mem;
        init_free_list(&list_head, mem, region_size);  
    }
}

void *smalloc(size_t size){
    init_allocator(MEM_SIZE);                    // first call sets up the heap; later calls do nothing
    if (heap_start == NULL) return NULL;         // mmap failed, so there's no heap to allocate from

    return NULL; 
}

void sfree(void *ptr){

}

// utilities used by the tests 
void allocator_list_dump(void) {
}

size_t allocator_free_mem_size(void) {
    return 0; 
}

size_t allocator_req_mem(size_t n) {
    return 0; 
}

void allocator_stats(size_t *N, size_t *F, size_t *L) {
}




// helper funciton implementation


void *get_mem_block(void *addr, size_t mem_size) {
    // obtain memory block code, as provided by materials
    void *h_ptr = mmap(
        addr,                   // starting address hint (NULL lets kernel choose)
        mem_size,               // number of bytes requested
        PROT_READ | PROT_WRITE, // memory should be readable and writable
        MAP_PRIVATE | MAP_ANONYMOUS, // private mapping, not backed by a file
        -1,                     // no file descriptor needed
        0                       // offset must be zero for MAP_ANONYMOUS
    );

    if (h_ptr == MAP_FAILED) {
        return NULL;            // return NULL if mmap fails
    }
    return h_ptr;               // otherwise return the allocated memory
}
