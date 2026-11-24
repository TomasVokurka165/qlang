
#include "errors.h"
#include <stdlib.h>
#include <stdio.h>
int InsertIntoErrorArray(ErrorArray *errorArray, Error error) {

    if (errorArray->length >= errorArray->capacity) {

        size_t newCap = errorArray->capacity == 0 ? 8 : errorArray->capacity * 2;
        Error *temp = realloc(errorArray->errors, sizeof(Error) * newCap);

        if (temp == NULL) {
            return 0;
        }

        errorArray->capacity = newCap;
        errorArray->errors = temp;
        
    }

    errorArray->errors[errorArray->length] = error;
    errorArray->length++;

    return 1;

}



void PrintErrors(ErrorArray *errorArray) {
    for (size_t i = 0; i < errorArray->length;i++) {
        switch (errorArray->errors[i].type) {
            case UNKNOWN_TOKEN: {
                printf("file:%d: Lexer Error! %s '%c'\n", errorArray->errors[i].line, errorArray->errors[i].message, errorArray->errors[i].UnknownTokenInfo.offendingChar);
                break;
            }
            default: {
                printf("UNKNOWN ERROR\n");
                break;
            }
        }
    }
}