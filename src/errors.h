#ifndef Q_LANG_ERRORS_H
#define Q_LANG_ERRORS_H

#include <stddef.h>
#include "ast.h"

typedef enum {
    LEXER_ERROR,
    PARSER_ERROR,
    SEMANTIC_ERROR,
    CODEGEN_ERROR
} ErrorStage;

typedef enum {
    UNKNOWN_TOKEN,
    UNEXPECTED_EXPRESSION,
    UNEXPECTED_TOKEN,
    MISSING_DELIMITER,
    MISSING_LIMITER,
    INVALID_RETURN_TYPE,
    INVALID_STATEMENT, 
    UNDEFINED_SYMBOL,
    DUPLICATE_SYMBOL,

    TYPE_MISMATCH,
    INVALID_OPERANDS,

    INVALID_ARRAY_INDEX,
    TOO_MANY_INDICES,
    ARRAY_SHAPE_MISMATCH,

    INVALID_CONDITION_TYPE,

    NOT_CALLABLE,
    ARGUMENT_COUNT_MISMATCH,
    ARGUMENT_TYPE_MISMATCH,

    RETURN_OUTSIDE_FUNCTION,
    MISSING_RETURN_VALUE,
    UNEXPECTED_RETURN_VALUE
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
        struct {
            Type typeGotten;
            Type typeExpected;
        } TypeMismatch;
        struct {
            size_t expected;
            size_t gotten;
        } ArgumentCountMismatch;
    };
    size_t line;
} Error;



typedef struct {
    Error *errors;
    size_t length;
    size_t capacity;
} ErrorArray;

int InsertIntoErrorArray(ErrorArray *, Error);
void PrintErrors(
    ErrorArray *array,
    const char *source
);

#endif