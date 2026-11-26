#ifndef QLANG_TOKENS_H
#define QLANG_TOKENS_H

#include <stddef.h>
#include <stdbool.h>


typedef enum {
    SIGNED_INT,
    INT_LITERAL,
    SEMICOLON,
    IF,
    EQUAL_EQUAL,
    EQUAL,
    LBRACE,
    RBRACE,
    LPAREN,
    RPAREN,
    PRINT,
    IDENTIFIER,
    EOF_TOKEN,
    BOOL_EXPR,
    PLUS,
    MINUS,
    MULT,
    DIV,
    GREATER,
    LESS,
    GE,
    LE,
    WHILE,
    FN,
    RETURN,
    COMMA,
    BOOL,
    CHAR,
    QUOTE,
    TRUETYPE,
    FALSETYPE,
    CHAR_LITERAL,
    BOOL_LITERAL,
    ELSE,
    ELF,
    FLOAT,
    FLOAT_LITERAL,
    LBRACKET,
    RBRACKET,
    AND,
    OR,
    XOR,
    NOT,
    NOT_EQUAL,
    UNSIGNED_INT,
    DOUBLE,
    UNSIGNED_LONG,
    SIGNED_LONG,
    VOID,
} TokenType;

typedef struct {
    TokenType type;
    const char *lexeme_start;
    size_t length;
    size_t line;
} Token;


typedef struct {
    Token *tokens;
    size_t length;
    size_t capacity;
} TokenArray;


int InsertIntoTokenArray(TokenArray *, Token);
int TypeComparisonAny(TokenType, TokenType[], size_t);

#endif