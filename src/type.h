#ifndef Q_LANG_TYPE_H
#define Q_LANG_TYPE_H
#include <stdlib.h>
#include "tokens.h"

typedef struct Type Type;


typedef enum {
    PRIMITIVE,
    ARRAY,
} TypeDef;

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

extern Type TYPE_INT;
extern Type TYPE_UINT;
extern Type TYPE_LONG;
extern Type TYPE_ULONG;
extern Type TYPE_FLOAT;
extern Type TYPE_DOUBLE;
extern Type TYPE_BOOL;
extern Type TYPE_CHAR;
extern Type TYPE_VOID;

extern Type TYPE_INT_LITERAL;
extern Type TYPE_FLOAT_LITERAL;




#endif