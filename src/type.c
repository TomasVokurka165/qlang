#include "type.h"


Type TYPE_INT = {
    .type= PRIMITIVE,
    .primitive = SIGNED_INT
};

Type TYPE_UINT = {
    .type= PRIMITIVE,
    .primitive = UNSIGNED_INT
};

Type TYPE_LONG = {
    .type= PRIMITIVE,
    .primitive = SIGNED_LONG
};
Type TYPE_ULONG = {
    .type= PRIMITIVE,
    .primitive = UNSIGNED_LONG
};

Type TYPE_FLOAT = {
    .type= PRIMITIVE,
    .primitive = FLOAT
};
Type TYPE_DOUBLE = {
    .type= PRIMITIVE,
    .primitive = DOUBLE
};
Type TYPE_CHAR = {
    .type= PRIMITIVE,
    .primitive = CHAR
};
Type TYPE_BOOL = {
    .type= PRIMITIVE,
    .primitive = BOOL
};
Type TYPE_VOID = {
    .type= PRIMITIVE,
    .primitive = VOID
};

Type TYPE_INT_LITERAL = {
    .type = PRIMITIVE,
    .primitive = INT_LITERAL
};
Type TYPE_FLOAT_LITERAL = {
    .type = PRIMITIVE,
    .primitive = FLOAT_LITERAL
};