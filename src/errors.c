
#include "errors.h"
#include <stdlib.h>
#include <stdio.h>
int InsertIntoErrorArray(ErrorArray *errorArray, Error error) {
    printf(
        "\nINSERT ERROR: type=%d line=%zu\n",
        error.type,
        error.line
    );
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



/* ============================================================
 * Forward declarations
 * ============================================================ */

static const char *ErrorStageName(ErrorStage stage);
static const char *ErrorTypeName(ErrorType type);

static void PrintType(const Type *type);
static void PrintToken(const Token *token);
static void PrintSourceLine(const char *source, size_t line);
static void PrintError(
    const Error *error,
    const char *source
);
/* ============================================================
 * Error names
 * ============================================================ */

static const char *ErrorStageName(ErrorStage stage) {
    switch (stage) {
        case LEXER_ERROR:
            return "Lexer";

        case PARSER_ERROR:
            return "Parser";

        case SEMANTIC_ERROR:
            return "Semantic";

        case CODEGEN_ERROR:
            return "Codegen";

        default:
            return "Unknown";
    }
}


static const char *ErrorTypeName(ErrorType type) {
    switch (type) {
        case UNKNOWN_TOKEN:
            return "Unknown Token";

        case UNEXPECTED_EXPRESSION:
            return "Unexpected Expression";

        case UNEXPECTED_TOKEN:
            return "Unexpected Token";

        case MISSING_DELIMITER:
            return "Missing Delimiter";

        case MISSING_LIMITER:
            return "Missing Limiter";

        case INVALID_RETURN_TYPE:
            return "Invalid Return Type";

        case INVALID_STATEMENT:
            return "Invalid Statement";

        case UNDEFINED_SYMBOL:
            return "Undefined Symbol";

        case DUPLICATE_SYMBOL:
            return "Duplicate Symbol";

        case TYPE_MISMATCH:
            return "Type Mismatch";

        case INVALID_OPERANDS:
            return "Invalid Operands";

        case INVALID_ARRAY_INDEX:
            return "Invalid Array Index";

        case TOO_MANY_INDICES:
            return "Too Many Indices";

        case ARRAY_SHAPE_MISMATCH:
            return "Array Shape Mismatch";

        case INVALID_CONDITION_TYPE:
            return "Invalid Condition Type";

        case NOT_CALLABLE:
            return "Not Callable";

        case ARGUMENT_COUNT_MISMATCH:
            return "Argument Count Mismatch";

        case ARGUMENT_TYPE_MISMATCH:
            return "Argument Type Mismatch";

        case RETURN_OUTSIDE_FUNCTION:
            return "Return Outside Function";

        case MISSING_RETURN_VALUE:
            return "Missing Return Value";

        case UNEXPECTED_RETURN_VALUE:
            return "Unexpected Return Value";

        default:
            return "Unknown Error";
    }
}


/* ============================================================
 * Type printer
 * ============================================================ */

static void PrintPrimitiveType(TokenType type) {
    switch (type) {
        case SIGNED_INT:
            printf("int");
            break;

        case UNSIGNED_INT:
            printf("uint");
            break;

        case SIGNED_LONG:
            printf("long");
            break;

        case UNSIGNED_LONG:
            printf("ulong");
            break;

        case FLOAT:
            printf("float");
            break;

        case DOUBLE:
            printf("double");
            break;

        case BOOL:
            printf("bool");
            break;

        case CHAR:
            printf("char");
            break;

        case VOID:
            printf("void");
            break;

        /*
         * Internal semantic literal types.
         */
        case INT_LITERAL:
            printf("integer literal");
            break;

        case FLOAT_LITERAL:
            printf("float literal");
            break;

        case CHAR_LITERAL:
            printf("char");
            break;

        default:
            printf("<unknown primitive %d>", type);
            break;
    }
}


static void PrintType(const Type *type) {
    if (type == NULL) {
        printf("<unknown>");
        return;
    }

    if (type->type == PRIMITIVE) {
        PrintPrimitiveType(type->primitive);
        return;
    }

    if (type->type == ARRAY) {
        /*
         * Find the primitive/base type first.
         *
         * int[2][3] is represented:
         *
         * ARRAY(2)
         *   -> ARRAY(3)
         *        -> INT
         */
        const Type *base = type;

        while (
            base != NULL &&
            base->type == ARRAY
        ) {
            base = base->array.elementType;
        }

        if (base == NULL) {
            printf("<invalid array type>");
            return;
        }

        PrintType(base);

        /*
         * Then print dimensions in outer-to-inner order.
         */
        const Type *current = type;

        while (
            current != NULL &&
            current->type == ARRAY
        ) {
            printf(
                "[%zu]",
                current->array.length
            );

            current =
                current->array.elementType;
        }

        return;
    }

    printf("<unknown type>");
}


/* ============================================================
 * Token printer
 * ============================================================ */

static void PrintToken(const Token *token) {
    if (token == NULL) {
        printf("<unknown>");
        return;
    }

    if (
        token->lexeme_start == NULL ||
        token->length == 0
    ) {
        printf("<token %d>", token->type);
        return;
    }

    printf(
        "'%.*s'",
        (int)token->length,
        token->lexeme_start
    );
}


/* ============================================================
 * Individual error
 * ============================================================ */

static void PrintSourceLine(const char *source, size_t line) {
    if (source == NULL || line == 0) {
        return;
    }

    const char *lineStart = source;
    size_t currentLine = 1;

    /*
     * Find the beginning of the requested line.
     */
    while (*lineStart != '\0' && currentLine < line) {
        if (*lineStart == '\n') {
            currentLine++;
        }

        lineStart++;
    }

    /*
     * The requested line doesn't exist.
     */
    if (currentLine != line) {
        return;
    }

    /*
     * Find the end of the line.
     */
    const char *lineEnd = lineStart;

    while (
        *lineEnd != '\0' &&
        *lineEnd != '\n' &&
        *lineEnd != '\r'
    ) {
        lineEnd++;
    }

    printf(
        "  %4zu | %.*s\n",
        line,
        (int)(lineEnd - lineStart),
        lineStart
    );
}

static void PrintError(
    const Error *error,
    const char *source
) {
    if (error == NULL) {
        return;
    }

    printf(
        "%s Error",
        ErrorStageName(error->stage)
    );

    if (error->line > 0) {
        printf(
            " [line %zu]",
            error->line
        );
    }

    printf(
        ": %s\n",
        ErrorTypeName(error->type)
    );

    /*
     * Show the actual offending source line.
     */
    if (error->line > 0) {
        PrintSourceLine(
            source,
            error->line
        );
    }

    /*
     * Print the specific structured diagnostic.
     */
    switch (error->type) {

        /* ----------------------------------------------------
         * Lexer
         * ---------------------------------------------------- */

        case UNKNOWN_TOKEN: {
            printf(
                "  Unknown character: '%c'\n",
                error->UnknownTokenInfo
                    .offendingChar
            );

            break;
        }


        /* ----------------------------------------------------
         * Parser
         * ---------------------------------------------------- */

        case UNEXPECTED_EXPRESSION: {
            if (error->message != NULL) {
                printf(
                    "  %s",
                    error->message
                );
            }
            else {
                printf(
                    "  Unexpected expression: "
                );
            }

            PrintToken(
                &error->UnexpectedExpression
                    .offendingExpr
            );

            printf("\n");

            break;
        }


        case UNEXPECTED_TOKEN: {
            if (error->message != NULL) {
                printf(
                    "  %s",
                    error->message
                );
            }
            else {
                printf(
                    "  Unexpected token: "
                );
            }

            PrintToken(
                &error->UnexpectedToken
                    .offendingToken
            );

            printf("\n");

            break;
        }


        case MISSING_DELIMITER:
        case MISSING_LIMITER:
        case INVALID_STATEMENT: {
            if (error->message != NULL) {
                printf(
                    "  %s\n",
                    error->message
                );
            }

            break;
        }


        /* ----------------------------------------------------
         * Type errors
         * ---------------------------------------------------- */

        case TYPE_MISMATCH:
        case INVALID_RETURN_TYPE:
        case ARGUMENT_TYPE_MISMATCH: {
            if (error->message != NULL) {
                printf(
                    "  %s\n",
                    error->message
                );
            }

            printf(
                "  Expected: "
            );

            PrintType(
                &error->TypeMismatch
                    .typeExpected
            );

            printf(
                "\n  Got:      "
            );

            PrintType(
                &error->TypeMismatch
                    .typeGotten
            );

            printf("\n");

            break;
        }


        case INVALID_OPERANDS: {
            if (error->message != NULL) {
                printf(
                    "  %s\n",
                    error->message
                );
            }
            else {
                printf(
                    "  Operator cannot be used "
                    "with these operand types.\n"
                );
            }

            break;
        }


        /* ----------------------------------------------------
         * Arrays
         * ---------------------------------------------------- */

        case INVALID_ARRAY_INDEX: {
            if (error->message != NULL) {
                printf(
                    "  %s\n",
                    error->message
                );
            }
            else {
                printf(
                    "  Array index must have "
                    "an integer type.\n"
                );
            }

            break;
        }


        case TOO_MANY_INDICES: {
            if (error->message != NULL) {
                printf(
                    "  %s\n",
                    error->message
                );
            }
            else {
                printf(
                    "  Value is indexed beyond "
                    "its array dimensions.\n"
                );
            }

            break;
        }


        case ARRAY_SHAPE_MISMATCH: {
            if (error->message != NULL) {
                printf(
                    "  %s\n",
                    error->message
                );
            }
            else {
                printf(
                    "  Array dimensions do not match.\n"
                );
            }

            break;
        }


        /* ----------------------------------------------------
         * Conditions
         * ---------------------------------------------------- */

        case INVALID_CONDITION_TYPE: {
            if (error->message != NULL) {
                printf(
                    "  %s\n",
                    error->message
                );
            }
            else {
                printf(
                    "  Condition must have type 'bool'.\n"
                );
            }

            break;
        }


        /* ----------------------------------------------------
         * Symbols
         * ---------------------------------------------------- */

        case UNDEFINED_SYMBOL: {
            if (error->message != NULL) {
                printf(
                    "  %s\n",
                    error->message
                );
            }
            else {
                printf(
                    "  Symbol could not be resolved.\n"
                );
            }

            break;
        }


        case DUPLICATE_SYMBOL: {
            if (error->message != NULL) {
                printf(
                    "  %s\n",
                    error->message
                );
            }
            else {
                printf(
                    "  Symbol is already declared "
                    "in this scope.\n"
                );
            }

            break;
        }


        /* ----------------------------------------------------
         * Functions / calls
         * ---------------------------------------------------- */

        case NOT_CALLABLE: {
            if (error->message != NULL) {
                printf(
                    "  %s\n",
                    error->message
                );
            }
            else {
                printf(
                    "  Symbol is not callable.\n"
                );
            }

            break;
        }


        case ARGUMENT_COUNT_MISMATCH: {
            if (error->message != NULL) {
                printf(
                    "  %s\n",
                    error->message
                );
            }

            printf(
                "  Expected arguments: %zu\n"
                "  Got arguments:      %zu\n",
                error->ArgumentCountMismatch.expected,
                error->ArgumentCountMismatch.gotten
            );

            break;
        }


        /* ----------------------------------------------------
         * Return
         * ---------------------------------------------------- */

        case RETURN_OUTSIDE_FUNCTION: {
            if (error->message != NULL) {
                printf(
                    "  %s\n",
                    error->message
                );
            }
            else {
                printf(
                    "  Return statement is not "
                    "inside a function.\n"
                );
            }

            break;
        }


        case MISSING_RETURN_VALUE: {
            if (error->message != NULL) {
                printf(
                    "  %s\n",
                    error->message
                );
            }
            else {
                printf(
                    "  Function requires a return value.\n"
                );
            }

            break;
        }


        case UNEXPECTED_RETURN_VALUE: {
            if (error->message != NULL) {
                printf(
                    "  %s\n",
                    error->message
                );
            }
            else {
                printf(
                    "  Void function cannot return a value.\n"
                );
            }

            break;
        }


        default: {
            if (error->message != NULL) {
                printf(
                    "  %s\n",
                    error->message
                );
            }

            break;
        }
    }
}


/* ============================================================
 * Public error printer
 * ============================================================ */
void PrintErrors(
    ErrorArray *array,
    const char *source
) {
    if (array == NULL) {
        return;
    }

    if (array->length == 0) {
        return;
    }

    printf(
        "\n"
        "========================================\n"
        "            QLANG ERRORS\n"
        "========================================\n"
    );

    for (
        size_t i = 0;
        i < array->length;
        i++
    ) {
        PrintError(
            &array->errors[i],
            source
        );

        if (i + 1 < array->length) {
            printf("\n");
        }
    }

    printf(
        "========================================\n"
        "Total errors: %zu\n"
        "========================================\n",
        array->length
    );
}