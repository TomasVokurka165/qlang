#ifndef Q_LANG_UTILS_H
#define Q_LANG_UTILS_H
#include <stddef.h>
char *StringFromSlice(char *, size_t);
int SlicesEqual(const char *, size_t, const char *, size_t);
#endif