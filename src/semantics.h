#ifndef Q_LANG_SEMANTIC_H
#define Q_LANG_SEMANTIC_H

#include "ast.h"
#include "symbols.h"
#include "errors.h"

ErrorArray SemanticRun(ASTArray *ast);

#endif