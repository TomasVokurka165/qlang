#ifndef QLANG_TOKEN_PRINT_H
#define QLANG_TOKEN_PRINT_H

#include "tokens.h"


typedef struct {
    TokenType type;
    const char *name;
} MapItem;


MapItem ReturnMapItem(TokenType type);

void print_tokens(
    const TokenArray *tokenArray
);


#endif