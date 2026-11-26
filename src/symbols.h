#ifndef Q_LANG_SYMBOLS_H
#define Q_LANG_SYMBOLS_H
#include <stddef.h>
#include "ast.h"
#include "type.h"
#include <stdbool.h>

typedef struct Scope Scope;
typedef struct Symbol Symbol;
typedef struct SemanticContext SemanticContext;


typedef enum {
    SYMBOL_VARIABLE,
    SYMBOL_FUNCTION,
    SYMBOL_PARAM
} SymbolKind;

struct Symbol {
    const char *nameStart;
    size_t namelength;

    SymbolKind kind;

    union {
        struct {
            Type variableType;
            bool isMutable; //Boolean
        } VariableSymbol;
        struct {
            Type *params;
            size_t paramCount;
            Type returnType;
        } FunctionSymbol;
    };
};

/*
 * A Scope owns every Symbol* inserted into it.
 * Symbol addresses remain stable even if Scope.symbols is reallocated.
 */
struct Scope {
    Symbol **symbols;
    size_t length;
    size_t capacity;
    Scope *parent;
};

struct SemanticContext {
    Scope *globalScope;
    Scope *currentScope;

    Symbol *currentFunction;
};

int InsertSymbolIntoScope(Scope *, Symbol *);
int InsertSymbol(SemanticContext *, Symbol *);
Symbol *LookupSymbol(SemanticContext *, const char *, size_t);
Symbol *LookupSymbolInScope(Scope *, const char *, size_t);

#endif
