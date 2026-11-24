#ifndef Q_LANG_PARSER_H
#define Q_LANG_PARSER_H

#include "ast.h"
#include "tokens.h"
#include "errors.h"

ErrorArray ParserRun(TokenArray *tokenstream, ASTArray *result);

#endif