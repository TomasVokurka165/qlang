#include "tokenPrint.h"

#include <stdio.h>
#include <string.h>


static const MapItem map[] = {
    {SIGNED_INT,    "SIGNED_INT"},
    {INT_LITERAL,   "INT_LITERAL"},
    {SEMICOLON,     "SEMICOLON"},
    {IF,            "IF"},
    {EQUAL_EQUAL,   "EQUAL_EQUAL"},
    {EQUAL,         "EQUAL"},
    {LBRACE,        "LBRACE"},
    {RBRACE,        "RBRACE"},
    {LPAREN,        "LPAREN"},
    {RPAREN,        "RPAREN"},
    {PRINT,         "PRINT"},
    {IDENTIFIER,    "IDENTIFIER"},
    {EOF_TOKEN,     "EOF_TOKEN"},
    {BOOL_EXPR,     "BOOL_EXPR"},
    {PLUS,          "PLUS"},
    {MINUS,         "MINUS"},
    {MULT,          "MULT"},
    {DIV,           "DIV"},
    {GREATER,       "GREATER"},
    {LESS,          "LESS"},
    {GE,            "GE"},
    {LE,            "LE"},
    {WHILE,         "WHILE"},
    {FN,            "FN"},
    {RETURN,        "RETURN"},
    {COMMA,         "COMMA"},
    {BOOL,          "BOOL"},
    {CHAR,          "CHAR"},
    {QUOTE,         "QUOTE"},
    {TRUETYPE,      "TRUE"},
    {FALSETYPE,     "FALSE"},
    {CHAR_LITERAL,  "CHAR_LITERAL"},
    {BOOL_LITERAL,  "BOOL_LITERAL"},
    {ELSE,          "ELSE"},
    {ELF,           "ELF"},
    {FLOAT,         "FLOAT"},
    {FLOAT_LITERAL, "FLOAT_LITERAL"},
    {LBRACKET,      "LBRACKET"},
    {RBRACKET,      "RBRACKET"},
    {AND,           "AND"},
    {OR,            "OR"},
    {XOR,           "XOR"},
    {NOT,           "NOT"},
    {NOT_EQUAL,     "NOT_EQUAL"},
    {UNSIGNED_INT,  "UNSIGNED_INT"},
    {DOUBLE,        "DOUBLE"},
    {UNSIGNED_LONG, "UNSIGNED_LONG"},
    {SIGNED_LONG,   "SIGNED_LONG"},
    {VOID,          "VOID"}
};


#define MAPSIZE (sizeof(map) / sizeof(map[0]))


MapItem ReturnMapItem(TokenType type) {
    for (size_t i = 0; i < MAPSIZE; i++) {
        if (type == map[i].type) {
            return map[i];
        }
    }

    MapItem unknown = {
        type,
        "UNKNOWN"
    };

    return unknown;
}


void print_tokens(const TokenArray *tokenArray) {
    if (tokenArray == NULL) {
        return;
    }

    for (size_t i = 0; i < tokenArray->length; i++) {
        Token currentToken = tokenArray->tokens[i];

        MapItem item =
            ReturnMapItem(currentToken.type);

        printf(
            "Line: %zu | Type: %s",
            currentToken.line,
            item.name
        );

        /*
         * Print the actual source lexeme as well.
         *
         * %.*s lets us print your source slice without
         * requiring it to be null-terminated.
         */
        if (currentToken.length > 0) {
            printf(
                " | Lexeme: '%.*s'",
                (int)currentToken.length,
                currentToken.lexeme_start
            );
        }

        printf("\n");
    }
}