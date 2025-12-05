#pragma once

#include "unistd.h"

void *my_malloc(size_t length);
int32_t my_free(void* ptr);