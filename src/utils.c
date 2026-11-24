#include "utils.h"
#include <string.h>
#include <stdlib.h>

char *StringFromSlice(char *start_pointer, size_t length) {
    char *ptr = malloc(length + 1);
    if (ptr == NULL) {
        return NULL;
    }
    memcpy(ptr, start_pointer, length);
    ptr[length] = '\0';
    return ptr;
}