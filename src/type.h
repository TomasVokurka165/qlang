#ifndef Q_LANG_TYPE_H
#define Q_LANG_TYPE_H
#include <stdlib.h>
#include "tokens.h"
typedef enum {
    PRIMITIVE,
    ARRAY,
} TypeDef;


typedef struct Type Type;


struct Type {
    TypeDef type;

    union {
        TokenType primitive;

        struct {
            Type *elementType;
            size_t length;
        } array;
    };
};
#endif