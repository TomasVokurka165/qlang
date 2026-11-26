#include "lexer.h"
#include "errors.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static TokenType DetermineIdentifierType(const char *, const size_t);
static int IsValidIdentifier(const char, const bool);


typedef struct {
    const char *name;
    const TokenType type;
} Keyword;

#define KEYWORD_NUM (sizeof(keywords) / sizeof(keywords[0]))


Keyword static keywords[] = {
    {"if", IF},
    {"print", PRINT},
    {"int", SIGNED_INT},
    {"while", WHILE},
    {"fn", FN},
    {"return", RETURN},
    {"bool", BOOL},
    {"char", CHAR},
    {"false", FALSETYPE},
    {"true", TRUETYPE},
    {"else", ELSE},
    {"elf", ELF},
    {"float", FLOAT},
    {"uint", UNSIGNED_INT},
    {"double", DOUBLE},
    {"long", SIGNED_LONG},
    {"ulong", UNSIGNED_LONG},
    {"void", VOID}
};

ErrorArray Lexer(const char *src, TokenArray *LexerResult) {
    /* Variables */
    size_t i = 0;
    size_t line = 1;

    /* Declaring tokenArray */
    TokenArray tokenArray = {0};
    ErrorArray errorArray = {0};

    /* Loops through each letter in the provided source until the end of the string is reached. */
    while (src[i] != '\0') {
        printf(
            "LEX: i=%zu line=%zu char='%c' (%d)\n",
            i,
            line,
            src[i],
            (unsigned char)src[i]
        );
        fflush(stdout);
        /* Skip blank spaces and comments */

        if (isblank(src[i]) || src[i] == '\r') {
            i++;
        } else if ((src[i] == '/') && (src[i + 1] == '*')) {
            i+=2;
            while (src[i] != '\n' && src[i] != '\0') {
                i ++;
                continue;
            }

        } else if (isdigit(src[i])) {
            /* 
            Checks for INT_LITERAL and FLOAT_LITERAL.
            Scans through src[i] until it reaches a non-digit character.
            If that character is '.', continue until another non-digit character is reached - Float.
            Else output Int.
            Stores the start of the lexeme and length of it.
            */

            const char *lexeme_start = &src[i];
            size_t start = i;

            while (isdigit(src[i])) {
                i++;
            }

            if (src[i] == '.') {
                i++;
                
                while (isdigit(src[i])) {
                    i++;
                }

                Token new = {FLOAT_LITERAL, lexeme_start, i - start, line};
                InsertIntoTokenArray(&tokenArray, new);

            } else {
                
                Token new = {INT_LITERAL, lexeme_start, i - start, line};
                InsertIntoTokenArray(&tokenArray, new);

            }
            
            
        } else if (IsValidIdentifier(src[i], true)) {
            /*
            Checks for IDENTIFIERs and CHAR_LITERALS.
            Checks if the character after i is ['], and decides between identifiers and chars.
            If i + 1 is ['], then it is a character. return new token with CHAR_LITERAL type.
            Else, scan through src[i] until the character is not a valid identifier character
            and check the type for any possible keywords.  
            */

                const char *lexeme_start = &src[i];
                size_t start = i;

                printf("IDENT START i=%zu char=%c\n", i, src[i]);

                while (IsValidIdentifier(src[i], false)) {
                    printf("  IDENT LOOP i=%zu char=%c\n", i, src[i]);
                    i++;
                }

                printf("IDENT END i=%zu char=%c\n", i, src[i]);
                printf("BEFORE DETERMINE\n");
                Token new = {DetermineIdentifierType(lexeme_start, i-start), lexeme_start, i - start, line};
                printf("AFTER DETERMINE: type=%d\n", new.type);
                printf(
                    "BEFORE INSERT: length=%zu capacity=%zu\n",
                    tokenArray.length,
                    tokenArray.capacity
                );
                int success = InsertIntoTokenArray(&tokenArray, new);
                printf(
                    "AFTER INSERT: success=%d length=%zu capacity=%zu\n",
                    success,
                    tokenArray.length,
                    tokenArray.capacity
                );
        } else if (src[i] == '\n') {
            /* Update line */
            line++;
            i++;
        } else {
            /* Switch through all tokens that arent Identifiers, Chars, Floats and Ints*/
            switch (src[i]) {
                Token new;
                case '=': {
                    if (src[i+1] == '=') {

                        Token new =  {EQUAL_EQUAL, &src[i], 2, line};
                        InsertIntoTokenArray(&tokenArray, new);
                        
                        i++; // i++ to account for the extra character.

                    } else {

                        Token new = {EQUAL, &src[i], 1, line};
                        InsertIntoTokenArray(&tokenArray, new);

                    }

                    break;

                }

                case '{': {

                    new.length = 1;
                    new.lexeme_start = &src[i];
                    new.type = LBRACE;
                    new.line = line;

                    InsertIntoTokenArray(&tokenArray, new);
                    
                    break;

                }

                case ',': {

                    new.length = 1;
                    new.lexeme_start = &src[i];
                    new.type = COMMA;
                    new.line = line;

                    InsertIntoTokenArray(&tokenArray, new);
                    
                    break;

                }

                case '[': {

                    new.length = 1;
                    new.lexeme_start = &src[i];
                    new.type = LBRACKET;
                    new.line = line;

                    InsertIntoTokenArray(&tokenArray, new);
                    
                    break;

                }

                case ']': {
                    new.length = 1;
                    new.lexeme_start = &src[i];
                    new.type = RBRACKET;
                    new.line = line;

                    InsertIntoTokenArray(&tokenArray, new);

                    break;

                }

                case '\'': {

                    new.length = 1;
                    new.lexeme_start = &src[i];
                    new.type = QUOTE;
                    new.line = line;
                    i++;

                    InsertIntoTokenArray(&tokenArray, new);
                
                    const char *lexeme_start = &src[i];

                    Token new = {CHAR_LITERAL, lexeme_start, 1, line};
                    InsertIntoTokenArray(&tokenArray, new);

                    i++;
                    
                    new.length = 1;
                    new.lexeme_start = &src[i];
                    new.type = QUOTE;
                    new.line = line;

                    InsertIntoTokenArray(&tokenArray, new);
                    break;

                }

                case '}': {

                    new.length = 1;
                    new.lexeme_start = &src[i];
                    new.type = RBRACE;
                    new.line = line;

                    InsertIntoTokenArray(&tokenArray, new);
                    
                    break;

                }

                case '(': {

                    new.length = 1;
                    new.lexeme_start = &src[i];
                    new.type = LPAREN;
                    new.line = line;

                    InsertIntoTokenArray(&tokenArray, new);
                    
                    break;

                }

                case ')': {

                    new.length = 1;
                    new.lexeme_start = &src[i];
                    new.type = RPAREN;
                    new.line = line;

                    InsertIntoTokenArray(&tokenArray, new);
                    
                    break;

                }

                case ';': {

                    new.length = 1;
                    new.lexeme_start = &src[i];
                    new.type = SEMICOLON;
                    new.line = line;

                    InsertIntoTokenArray(&tokenArray, new);
                    
                    break;

                }

                case '*': {

                    new.length = 1;
                    new.lexeme_start = &src[i];
                    new.type = MULT;
                    new.line = line;

                    InsertIntoTokenArray(&tokenArray, new);
                    
                    break;
                
                }

                case '/': {

                    new.length = 1;
                    new.lexeme_start = &src[i];
                    new.type = DIV;
                    new.line = line;

                    InsertIntoTokenArray(&tokenArray, new);
                    
                    break;

                }

                case '+': {

                    new.length = 1;
                    new.lexeme_start = &src[i];
                    new.type = PLUS;
                    new.line = line;

                    InsertIntoTokenArray(&tokenArray, new);
                    
                    break;

                }

                case '-': {

                    new.length = 1;
                    new.lexeme_start = &src[i];
                    new.type = MINUS;
                    new.line = line;

                    InsertIntoTokenArray(&tokenArray, new);
                    
                    break;

                }
                case '&': {
                    if (src[i+1] == '&') {
                        new.length = 2;
                        new.lexeme_start = &src[i];
                        new.type = AND;
                        new.line = line;

                        InsertIntoTokenArray(&tokenArray, new);
                        i++;
                    }

                    break;

                }
                case '|': {
                    if (src[i+1] == '|') {
                        new.length = 2;
                        new.lexeme_start = &src[i];
                        new.type = OR;
                        new.line = line;

                        InsertIntoTokenArray(&tokenArray, new);
                        i++;

                    }
                    
                    break;

                }
                case '^': {
                    if (src[i+1] == '^') {
                        new.length = 2;
                        new.lexeme_start = &src[i];
                        new.type = XOR;
                        new.line = line;

                        InsertIntoTokenArray(&tokenArray, new);
                        i++;
                    }
                    
                    break;

                }
                case '!': {
                    if (src[i+1] == '=') {
                        new.length = 2;
                        new.lexeme_start = &src[i];
                        new.type = NOT_EQUAL;
                        new.line = line;

                        InsertIntoTokenArray(&tokenArray, new);
                        i++;

                    } else {
                        new.length = 1;
                        new.lexeme_start = &src[i];
                        new.type = NOT;
                        new.line = line;

                        InsertIntoTokenArray(&tokenArray, new);

                    }
                    break;

                }

                case '>': {
                    if (src[i+1] == '=') {
                        new.length = 2;
                        new.lexeme_start = &src[i];
                        new.type = GE;
                        new.line = line;

                        InsertIntoTokenArray(&tokenArray, new);
                        i++;

                    } else {

                        new.length = 1;
                        new.lexeme_start = &src[i];
                        new.type = GREATER;
                        new.line = line;

                        InsertIntoTokenArray(&tokenArray, new);
                        
                    }

                    break;

                }

                case '<': {

                    if (src[i+1] == '=') {
                        new.length = 2;
                        new.lexeme_start = &src[i];
                        new.type = LE;
                        new.line = line;
                        
                        InsertIntoTokenArray(&tokenArray, new);
                        i++;

                    } else {
                        new.length = 1;
                        new.lexeme_start = &src[i];
                        new.type = LESS;
                        new.line = line;

                        InsertIntoTokenArray(&tokenArray, new);
                        
                    }

                    break;

                }

                default: {
                    Error error;
                    error.line = line;
                    error.stage = LEXER_ERROR;
                    error.type = UNKNOWN_TOKEN;
                    error.message = "UNIDENTIFIED TOKEN";
                    error.UnknownTokenInfo.offendingChar = src[i];
                    InsertIntoErrorArray(&errorArray, error);
                    break;
                }
            }
            i++;
        }
    }
    /*Add EOF Token to symbolise the end of file (Helps with Parsing later.)*/
    Token new = {EOF_TOKEN, &src[i], 0, line};
    InsertIntoTokenArray(&tokenArray, new);
    *LexerResult = tokenArray;
    return errorArray;
}

/*
Function to Determine the type of identifier.
Loops through different keywords and checks the string provided (built from lexeme_start and length)
to see if its a keyword or identifier.
*/
static TokenType DetermineIdentifierType(const char *lexeme_start, const size_t length) {
    for (size_t i = 0; i < KEYWORD_NUM; i++) {
        if (strlen(keywords[i].name) == length) {
            if (strncmp(lexeme_start, keywords[i].name, length) == 0) {
                
                return keywords[i].type;
            }
        }
    }
    return IDENTIFIER;
}

/*
Function to determine whether the provided character is in a valid Identifier. 
Start tells the function whether the function is at the start of the Identifier.
*/
static int IsValidIdentifier(const char c, const bool start) {
    if (isalpha(c) || c == '_') {
        return 1;
    }
    if (isdigit(c) && !start) {
        return 1;
    }
    return 0;
}