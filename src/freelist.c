typedef struct block_header {
    int size;
    struct block_header* next;
} block_header_t;

void init_free_list()