#include "allocator.h"
#include "stddef.h"
#include "stdint.h"
#include "stdio.h"
#include "unistd.h"
#include <sys/mman.h>

#define ROUND_NEAREST_16(x) (x + 15) & ~15

typedef struct block_t {
    size_t size;
    struct block_t *next;
} block_t;

static block_t *free_list = NULL;

void *my_malloc(size_t size) {
    size = ROUND_NEAREST_16(size);

    block_t** current = &free_list;
    while(*current){
        if((*current)->size >= size){
            block_t *block = *current;
            *current = block->next;
            return (void *)(block + 1);
        }
        current = &(*current)->next;
    }

    void *ptr = NULL;

    size_t page_size = getpagesize();
    size_t alloc_size = ((sizeof(block_t) + size + page_size - 1) / page_size) * page_size;
    printf("page_size: %lu, alloc_size: %lu\n", page_size, alloc_size);

    ptr = mmap(NULL, alloc_size, PROT_READ | PROT_WRITE, MAP_ANON | MAP_PRIVATE,
               -1, 0);
    if (ptr == MAP_FAILED) {
        return NULL;
    }

    block_t *block = (block_t *) ptr;
    block->size = alloc_size - sizeof(block_t);
    ptr = (void *) (block + 1);

    return ptr;
}

void my_free(void *ptr) {
    if (!ptr) {
        return;
    }

    block_t *block = ((block_t *)ptr) - 1;
    block->next = free_list;
    free_list = block;
}