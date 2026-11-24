#ifndef Q_LANG_ERRORS_H
#define Q_LANG_ERRORS_H

#include <stddef.h>
#include "ast.h"

typedef enum {
    LEXER_ERROR,
    PARSER_ERROR,
    TYPE_ERROR,
    CODEGEN_ERROR
} ErrorStage;

typedef enum {
    UNKNOWN_TOKEN,
    UNEXPECTED_EXPRESSION,
    UNEXPECTED_TOKEN,
    MISSING_DELIMITER,
    MISSING_LIMITER,
    INVALID_RETURN_TYPE,
    INVALID_STATEMENT
} ErrorType;

typedef struct {
    ErrorStage stage;
    ErrorType type;

    const char *message;
    union {
        struct {
            char offendingChar;
        } UnknownTokenInfo;
        struct {
            Token offendingExpr;
        } UnexpectedExpression;
        struct {
            Token offendingToken;
        } UnexpectedToken;
    };
    size_t line;
} Error;



typedef struct {
    Error *errors;
    size_t length;
    size_t capacity;
} ErrorArray;

int InsertIntoErrorArray(ErrorArray *, Error);
void PrintErrors(ErrorArray *);

#endif