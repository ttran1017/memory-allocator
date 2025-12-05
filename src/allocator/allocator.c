#include <sys/mman.h>
#include "stddef.h"
#include "unistd.h"
#include "stdint.h"
#include "stdio.h"
#include "allocator.h"

typedef struct {
    size_t length;
} header_t;

void* my_malloc(size_t length) {
    void* ptr = NULL;
    size_t page_size = getpagesize();
    size_t alloc_size = ((length + page_size - 1) / page_size) * page_size;
    printf("page_size: %lu, alloc_size: %lu\n", page_size, alloc_size);
    
    ptr = mmap(NULL, alloc_size, PROT_READ | PROT_WRITE, MAP_ANON | MAP_PRIVATE, -1, 0);
    if(ptr == MAP_FAILED){
        return NULL;
    }

    header_t* header = (header_t*)ptr;
    header->length = alloc_size;
    ptr = (void*)(header + 1);
    
    return ptr;
}

int32_t my_free(void* ptr){
    if(!ptr){
        return -1;
    }

    header_t* header = (header_t *)ptr - 1;
    return munmap((void *)header, header->length);
}