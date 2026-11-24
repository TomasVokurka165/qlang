#ifndef QLANG_LEXER_H
#define QLANG_LEXER_H
#include "tokens.h"
#include "errors.h"
ErrorArray Lexer(const char *, TokenArray *);

#endif