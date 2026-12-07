#include <stddef.h>
#include <sys/mman.h>
#include "freelist.h"

// helper function declarations
void *get_mem_block(void *addr, size_t mem_size);
void init_free_list(void *mem, size_t mem_size);


// definitions
void init_allocator(){

};
void * smalloc(size_t size){


}

void sfree(void *ptr){
return;
}




// helper funciton implementation
#define MEM_SIZE (2 * 1024 * 1024) // Total heap size reserved with mmap (example: 2 MB)

void *get_mem_block(void *addr, size_t mem_size) {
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

void init_free_list(void *mem, size_t mem_size) {
    // Initialize the freelist (list_head is assumed to be defined in this scope)
    block_header_t *list_head = (block_header_t *)mem;
    list_head->size = (int)(mem_size - sizeof(block_header_t));
    list_head->next = NULL;
}

