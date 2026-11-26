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

int SlicesEqual(const char *start1, size_t length1, const char *start2, size_t length2) {
    if (length1 != length2) {
        return 0;
    }

    return memcmp(start1, start2, length1) == 0;
}