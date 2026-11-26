#include "tokens.h"
#include <stdlib.h>

/*Inserts into the TokenArray probided; resizing if the array is full.*/
int InsertIntoTokenArray(TokenArray *arr, Token token) {
    if (arr->length >= arr->capacity) {

        size_t newCap = arr->capacity == 0 ? 8 : arr->capacity * 2;
        Token *temp = realloc(arr->tokens, sizeof(Token) * newCap);

        if (temp == NULL) {
           return 0;
        }

        arr->capacity = newCap;
        arr->tokens = temp;
        
    }

    arr->tokens[arr->length] = token;
    arr->length++;

    return 1;

}


int TypeComparisonAny(TokenType input, TokenType output[], size_t length_output) {
    for (size_t i = 0; i < length_output; ++i) {
        if (input == output[i]) {
            return 1;
        }
    }
    return 0;
}