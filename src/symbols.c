/* Handles the Symbole Table.
Scopes
Variable Table
Function Table
*/
#include "symbols.h"
#include <stddef.h>
#include "utils.h"

int InsertSymbolIntoScope(Scope *scope, Symbol *symbol) {
    if (scope->length >= scope->capacity) {
        size_t newCap = scope->capacity == 0 ? 8 : scope->capacity * 2;
        Symbol **temp = realloc(scope->symbols, sizeof(Symbol *) * newCap);

        if (temp == NULL) {
           return 0;
        }

        scope->capacity = newCap;
        scope->symbols = temp;

    }
    scope->symbols[scope->length] = symbol;
    scope->length++;
    return 1;
}


int InsertSymbol(SemanticContext *context, Symbol *symbol) {
    return InsertSymbolIntoScope(context->currentScope, symbol);

}


Symbol *LookupSymbol(SemanticContext *context, const char *nameStart, size_t length) {
    Scope *current = context->currentScope;

    while (current != NULL) {
        Symbol *sym = LookupSymbolInScope(current, nameStart, length);
        if (sym != NULL) {
            return sym;
        }
        current = current->parent;
    }
    return NULL;
}


Symbol *LookupSymbolInScope(Scope *scope, const char *nameStart, size_t length) {
    
    for (size_t i = 0; i < scope->length; i++) {
        if (SlicesEqual(nameStart, length, scope->symbols[i]->nameStart, scope->symbols[i]->namelength)) {
            return scope->symbols[i];
        }
    }
    return NULL;
}