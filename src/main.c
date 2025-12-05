#include <stdint.h>
#include <stdio.h>
#include "allocator/allocator.h"
#include "string.h"

#define STRING_LENGTH 4095

int32_t main(void)
{
    char* ptr = my_malloc(STRING_LENGTH);
    strcpy(ptr, "Hello world\n");
    printf(ptr);

    my_free(ptr);

    return 0;
}