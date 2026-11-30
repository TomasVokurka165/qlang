#include "semantics.h"
#include "ast.h"
#include "tokens.h"
#include "type.h"
#include "utils.h"
#include <stdio.h>
#include "errors.h"

static int AnalyseExpression(SemanticContext *context, Expr *expr, ErrorArray *errorArray);

static int AnalyseStatement(
    SemanticContext *context,
    Statement *statement, ErrorArray *errorArray
);
static Type *GetPrimitiveType(TokenType type);
static int TypesEqual(Type *a, Type *b);
static int CanAssign(Type *expected, Type *actual);
static int ResolveArrayLength(Expr *expr, size_t *result);
static int ResolveTypeExpr(TypeExpr exprType, Type **type);

static int IsNumericType(Type *type) {
    if (type->type == PRIMITIVE) {
        TokenType validTokens[] = {UNSIGNED_INT, SIGNED_INT, UNSIGNED_LONG, SIGNED_LONG, FLOAT, INT_LITERAL};
        if (TypeComparisonAny(type->primitive, validTokens, 6)) {
            return 1;
        }
        else {
            return 0;
        }
    } else {
        return IsNumericType(type->array.elementType);
    }
}

static int IsBoolType(Type *type) {
    if (type->type == PRIMITIVE) {
        if (type->primitive == BOOL) {
            return 1;
        }
        else {
            return 0;
        }
    } else {
        return IsNumericType(type->array.elementType);
    }
}


static int IsIntegerType(Type *type) {
    if (type->type == PRIMITIVE) {
        TokenType validTokens[] = {UNSIGNED_INT, SIGNED_INT, UNSIGNED_LONG, SIGNED_LONG, INT_LITERAL};
        if (TypeComparisonAny(type->primitive, validTokens, 5)) {
            return 1;
        }
        else {
            return 0;
        }
    } else {
        return 0;
    }
}
static int IsFloatingType(Type *type) {
    if (type->type == PRIMITIVE) {
        TokenType validTokens[] = {FLOAT, DOUBLE};
        if (TypeComparisonAny(type->primitive, validTokens, 2)) {
            return 1;
        }
        else {
            return 0;
        }
    } else {
        return 0;
    }
}
static int IsSignedIntegerType(Type *type) {
    if (type->type == PRIMITIVE) {
        TokenType validTokens[] = {SIGNED_INT, SIGNED_LONG};
        if (TypeComparisonAny(type->primitive, validTokens, 2)) {
            return 1;
        }
        else {
            return 0;
        }
    } else {
        return 0;
    }
}

static int IsUnsignedIntegerType(Type *type) {
    if (type->type == PRIMITIVE) {
        TokenType validTokens[] = {UNSIGNED_INT, UNSIGNED_LONG};
        if (TypeComparisonAny(type->primitive, validTokens, 2)) {
            return 1;
        }
        else {
            return 0;
        }
    } else {
        return 0;
    }
}

int NumericRank(Type *type) {
    if (type->type != ARRAY) {
        switch (type->primitive) {
            case INT_LITERAL: {
                return 0;
            }
            case SIGNED_INT: {
                return 1;
            }
            case UNSIGNED_INT: {
                return 1;
            }
            case SIGNED_LONG: {
                return 2;
            }
            case UNSIGNED_LONG: {
                return 2;
            }
            case FLOAT_LITERAL: {
                return 3;
            }
            case FLOAT: {
                return 4;
            }
            case DOUBLE: {
                return 5;
            }
        }
    }
    return -1;
}

Type *GetNextSignedIntegerType(Type *type) {
    if (type->type != ARRAY) {
        switch (type->primitive) {
            case SIGNED_INT: {
                return &TYPE_LONG;
            }
            case UNSIGNED_INT: {
                return &TYPE_LONG;
            }
            case SIGNED_LONG: {
                return NULL;
            }
            case UNSIGNED_LONG: {
                return NULL;
            }
        }
    }
    return NULL;
}


Type *GetCommonNumericType(Type *left, Type *right) {
    if (left->primitive == right->primitive) {
        return left;
    }
    if (left->primitive == INT_LITERAL && IsIntegerType(right)) {
        return right;
    }
    if (right->primitive == INT_LITERAL && IsIntegerType(left)) {
        return left;
    }
    if (IsIntegerType(left) && IsIntegerType(right)) {
        if (IsSignedIntegerType(left) == IsSignedIntegerType(right)) {
            return NumericRank(left) > NumericRank(right) ? left : right;
        }


        if (IsSignedIntegerType(left)) {
            return NumericRank(left) > NumericRank(right) ? left : GetNextSignedIntegerType(right);
        }
        if (IsSignedIntegerType(right)) {
            return NumericRank(left) < NumericRank(right) ? right : GetNextSignedIntegerType(left);
        }
        return NULL;
    }
    else if (IsFloatingType(left) && IsFloatingType(right)) {
        return NumericRank(left) > NumericRank(right) ? left : right;
    }
    return NULL;
    
}

static Type *GetBinaryResultType(TokenType op, Type *left, Type *right) {
    if (left->type == ARRAY || right->type == ARRAY) {
        return NULL;
    }
    switch (op) {
        case MINUS:
        case DIV:
        case MULT:
        case PLUS: {
           return GetCommonNumericType(left, right);
        }
        case GE:
        case LE:
        case GREATER:
        case LESS: {
            if (GetCommonNumericType(left, right) != NULL) {
                return &TYPE_BOOL;
            }
            return NULL;
        }
        case AND:
        case OR:
        case XOR: {
            if (IsBoolType(left) && IsBoolType(right)) {
                return &TYPE_BOOL;
            }
            return NULL;
        }
        case EQUAL_EQUAL:
        case NOT_EQUAL: {
            if (IsBoolType(left) && IsBoolType(right)) {
                return &TYPE_BOOL;
            }
            if (GetCommonNumericType(left, right) != NULL) {
                return &TYPE_BOOL;
            }
            return NULL;
        }
        default: {
            return NULL;
        }
    }

}



static int AnalyseExpression(SemanticContext *context, Expr *expr, ErrorArray *errorArray) {
    if (expr == NULL) {printf("SEMANTIC EXPR: NULL\n"); return 1;}

    switch (expr->type) {
        case INT_LIT: {
            expr->resolvedType = GetPrimitiveType(INT_LITERAL);
            return 1;
        }
        case FLOAT_LIT: {
            expr->resolvedType = GetPrimitiveType(FLOAT_LITERAL);
            return 1;
        }
        case CHAR_LIT: {
            expr->resolvedType = GetPrimitiveType(CHAR_LITERAL);
            return 1;
            
        }
        case BOOL_LIT: {
            expr->resolvedType = GetPrimitiveType(BOOL_LITERAL);
            return 1;
            
        }

        case ARRAY_LIT: {
            if (expr->expression.ArrayLiteral.length == 0) {return 0;}
            Type *EstablishedType = NULL;
            for (size_t i = 0; i < expr->expression.ArrayLiteral.length; i++) {
                if (!AnalyseExpression(context, &expr->expression.ArrayLiteral.arrayitems.expressions[i], errorArray)) {return 0;}
                if (i == 0) {
                    EstablishedType = expr->expression.ArrayLiteral.arrayitems.expressions[i].resolvedType;
                    continue;
                }
                if (!TypesEqual(EstablishedType, expr->expression.ArrayLiteral.arrayitems.expressions[i].resolvedType)) {
                    Error error;
                    error.stage = SEMANTIC_ERROR;
                    error.type = TYPE_MISMATCH;
                    error.message = "Invalid Types.";
                    error.TypeMismatch.typeExpected = *EstablishedType;
                    error.TypeMismatch.typeGotten = *expr->expression.ArrayLiteral.arrayitems.expressions[i].resolvedType;
                    error.line = expr->line;
                    InsertIntoErrorArray(errorArray, error);
                    return 0; // Variable not found.
                }
            }
            Type *newtype = malloc(sizeof(Type));
            if (newtype == NULL) {return 0;}

            newtype->type = ARRAY;
            newtype->array.length = expr->expression.ArrayLiteral.length;
            newtype->array.elementType = EstablishedType;
            expr->resolvedType = newtype;
            return 1;
        }

        case VARIABLE: {
            Symbol *sym = LookupSymbol(context, expr->expression.Variable.name, expr->expression.Variable.length);
            if (sym == NULL) { 
                Error error;
                error.stage = SEMANTIC_ERROR;
                error.type = UNDEFINED_SYMBOL;
                error.message = "Symbol does not exist in current scope (or parents).";
                error.line = expr->line;
                InsertIntoErrorArray(errorArray, error);
                return 0; // Variable not found.
            }
            if (!(sym->kind == SYMBOL_VARIABLE || sym->kind == SYMBOL_PARAM)) {
                Error error;
                error.stage = SEMANTIC_ERROR;
                error.type = UNDEFINED_SYMBOL;
                error.message = "Symbol does not exist in current scope (or parents).";
                error.line = expr->line;
                InsertIntoErrorArray(errorArray, error);
                return 0; // Variable not found.
            }
            expr->resolvedType = &sym->VariableSymbol.variableType;
            return 1;
        }

        case UNARY_EXPR: {
            if (!AnalyseExpression(context, expr->expression.UnaryExpr.value, errorArray)) {return 0;}
            if (expr->expression.UnaryExpr.op == MINUS) {
                if (!IsNumericType(expr->expression.UnaryExpr.value->resolvedType)) {
                    Error error;
                    error.stage = SEMANTIC_ERROR;
                    error.type = INVALID_OPERANDS;
                    error.message = "Invalid Operand Type. Must be Numeric";
                    error.line = expr->line;
                    InsertIntoErrorArray(errorArray, error);
                    return 0; // Variable not found.
                }
                
                expr->resolvedType = expr->expression.UnaryExpr.value->resolvedType; 
            } else {
                if (!IsBoolType(expr->expression.UnaryExpr.value->resolvedType)) {
                    Error error;
                    error.stage = SEMANTIC_ERROR;
                    error.type = INVALID_OPERANDS;
                    error.message = "Invalid Operand Type. Must be Boolean";
                    error.line = expr->line;
                    InsertIntoErrorArray(errorArray, error);
                    return 0; // Variable not found.    
                }
                
                expr->resolvedType = expr->expression.UnaryExpr.value->resolvedType; 
            }
            return 1;
        }

        case BIN_EXPR: {
            if (!AnalyseExpression(context, expr->expression.BinaryExpr.left, errorArray)) {return 0;}
            if (!AnalyseExpression(context, expr->expression.BinaryExpr.right, errorArray)) {return 0;}
            Type *resultingType = GetBinaryResultType(expr->expression.BinaryExpr.op, expr->expression.BinaryExpr.left->resolvedType, expr->expression.BinaryExpr.right->resolvedType);
            if (resultingType == NULL) {
                    Error error;
                    error.stage = SEMANTIC_ERROR;
                    error.type = INVALID_OPERANDS;
                    error.message = "Invalid Operands provided for Binary Expression.";
                    error.line = expr->line;
                    InsertIntoErrorArray(errorArray, error);
                    return 0; // Variable not found.
                return 0;
            }
            if (IsNumericType(expr->expression.BinaryExpr.left->resolvedType) && IsNumericType(expr->expression.BinaryExpr.right->resolvedType)) {
                Type *common = GetCommonNumericType(expr->expression.BinaryExpr.left->resolvedType, expr->expression.BinaryExpr.right->resolvedType);
                if (common == NULL) {
                    Error error;
                    error.stage = SEMANTIC_ERROR;
                    error.type = INVALID_OPERANDS;
                    error.message = "Invalid Operands provided for Binary Expression.";
                    error.line = expr->line;
                    InsertIntoErrorArray(errorArray, error);
                    return 0; // Variable not found.
                }
                if (!TypesEqual(expr->expression.BinaryExpr.left->resolvedType, common)) {
                    expr->expression.BinaryExpr.left->implicitType = common;
                }

                if (!TypesEqual(expr->expression.BinaryExpr.right->resolvedType, common)) {
                    expr->expression.BinaryExpr.right->implicitType = common;
                }
            }
            expr->resolvedType = resultingType;
            return 1;
            
        }


        case ARRAY_ACCESS: {
            Symbol *sym = LookupSymbol(context, expr->expression.ArrayAccess.name, expr->expression.ArrayAccess.length);
            if (sym == NULL) {
                Error error;
                error.stage = SEMANTIC_ERROR;
                error.type = UNDEFINED_SYMBOL;
                error.message = "Symbol does not exist in current scope (or parents).";
                error.line = expr->line;
                InsertIntoErrorArray(errorArray, error);
                return 0; // Variable not found.
            }

            Type *currentType = &sym->VariableSymbol.variableType;
            for (size_t i = 0; i < expr->expression.ArrayAccess.indices.length; i++) {
                if (currentType->type != ARRAY) {
                    Error error;
                    error.stage = SEMANTIC_ERROR;
                    error.type = TOO_MANY_INDICES;
                    error.message = "Too many indices.";
                    error.line = expr->line;
                    InsertIntoErrorArray(errorArray, error);
                    return 0; // Variable not found.
                    return 0; // ERROR! Variable being accessed is NOT an array lol
                }

                if (!AnalyseExpression(context, &expr->expression.ArrayAccess.indices.expressions[i], errorArray)) {return 0;}
                if (!IsIntegerType(expr->expression.ArrayAccess.indices.expressions[i].resolvedType)) {
                    Error error;
                    error.stage = SEMANTIC_ERROR;
                    error.type = INVALID_ARRAY_INDEX;
                    error.message = "Array Index must be Integer Type.";
                    error.line = expr->line;
                    InsertIntoErrorArray(errorArray, error);
                    return 0; //Not an integer lol.
                }

                currentType = currentType->array.elementType;
            }
            printf(
                "SEM: sym=%p returnType=%p kind=%d primitive=%d\n",
                (void *)sym,
                (void *)&sym->FunctionSymbol.returnType,
                sym->FunctionSymbol.returnType.type,
                sym->FunctionSymbol.returnType.primitive
            );
            expr->resolvedType = currentType;
            return 1;
        }

        case FUNC_CALL: {
            Symbol *sym = LookupSymbol(context, expr->expression.FunctionCall.name, expr->expression.FunctionCall.length);
            

            if (sym == NULL) {
                Error error;
                error.stage = SEMANTIC_ERROR;
                error.type = UNDEFINED_SYMBOL;
                error.message = "Symbol does not exist in current scope (or parents).";
                error.line = expr->line;
                InsertIntoErrorArray(errorArray, error);
                return 0; // Variable not found.
            }
            if (sym->kind != SYMBOL_FUNCTION) {
                Error error;
                error.stage = SEMANTIC_ERROR;
                error.type = NOT_CALLABLE;
                error.message = "Symbol is not callable.";
                error.line = expr->line;
                InsertIntoErrorArray(errorArray, error);
                return 0; // Variable not found.
            }

            if (sym->FunctionSymbol.paramCount != expr->expression.FunctionCall.params.length) {
                Error error;
                error.stage = SEMANTIC_ERROR;
                error.type = ARGUMENT_COUNT_MISMATCH;
                error.message = "Parameters do not match Function Signature. Expected: %s, Got: %s";
                error.ArgumentCountMismatch.expected = sym->FunctionSymbol.paramCount;
                error.ArgumentCountMismatch.gotten = expr->expression.FunctionCall.params.length;
                error.line = expr->line;
                InsertIntoErrorArray(errorArray, error);
                return 0; // Variable not found.
            }

            for (size_t i = 0; i < expr->expression.FunctionCall.params.length; i++) {
                if (!AnalyseExpression(context, &expr->expression.FunctionCall.params.expressions[i], errorArray)) {return 0;}

                if (!CanAssign(&sym->FunctionSymbol.params[i],expr->expression.FunctionCall.params.expressions[i].resolvedType)) {
                    Error error;
                    error.stage = SEMANTIC_ERROR;
                    error.type = ARGUMENT_TYPE_MISMATCH;
                    error.TypeMismatch.typeExpected =
                    sym->FunctionSymbol.params[i];
                    
                    error.TypeMismatch.typeGotten =
                    *expr->expression.FunctionCall
                    .params.expressions[i]
                    .resolvedType;
                    error.message = "Parameter does not match type declared in function signature.";
                    error.line = expr->line;
                    InsertIntoErrorArray(errorArray, error);
                    return 0; // Variable not found.
                }
                if (!TypesEqual(expr->expression.FunctionCall.params.expressions[i].resolvedType, &sym->FunctionSymbol.params[i])) {
                    expr->expression.FunctionCall.params.expressions[i].implicitType = &sym->FunctionSymbol.params[i];
                }
            }
            expr -> resolvedType = &sym->FunctionSymbol.returnType;
            return 1;

        }
    }
}

static Type *GetPrimitiveType(TokenType type) {
    switch (type) {
        case INT_LITERAL: {
            return &TYPE_INT_LITERAL;
        }
        case FLOAT_LITERAL: {
            return &TYPE_FLOAT_LITERAL;
        }
        case CHAR:
        case CHAR_LITERAL: {
            return &TYPE_CHAR;

        }
        case UNSIGNED_INT: {
            return &TYPE_UINT;
        }
        case SIGNED_INT: {
            return &TYPE_INT;
        }
        case UNSIGNED_LONG: {
            return &TYPE_ULONG;
        }
        case SIGNED_LONG: {
            return &TYPE_LONG;
        }
        case FLOAT: {
            return &TYPE_FLOAT;
        }
        case DOUBLE: {
            return &TYPE_DOUBLE;
        }
        case BOOL:
        case BOOL_LITERAL: {
            return &TYPE_BOOL;
        }
        case VOID: {
            return &TYPE_VOID;
        }
        default: {
            return NULL;
        }
    }
}


static int ResolveTypeExpr(TypeExpr exprType, Type **type) {

    printf(
        "RT 1: base=%d dimensions=%zu\n",
        exprType.baseType,
        exprType.dimensions.length
    );
    fflush(stdout);
    const Type *base = GetPrimitiveType(exprType.baseType);
    if (base == NULL) {return 0;}

    printf("RT 2: base=%p\n", (void *)base);
    fflush(stdout);
    if (exprType.dimensions.length == 0) {
        printf("RT primitive done\n");
        fflush(stdout);

        *type = base;
        return 1;
    }

    Type *currentType = base;
    for (size_t i = exprType.dimensions.length; i > 0; i--) {
        Type *temp = malloc(sizeof(Type));
        if (temp == NULL) {return 0;}
        temp->array.elementType = currentType;
        size_t length;
        if (!ResolveArrayLength(&exprType.dimensions.expressions[i-1], &length)) {return 0;}
        temp->array.length = length;
        temp->type = ARRAY;
        currentType = temp;
    }
    *type = currentType;
    return 1;

}

static int ResolveArrayLength(Expr *expr, size_t *result) {
    switch (expr->type) {
        case INT_LIT: {
            char *chars = StringFromSlice(expr->expression.IntLiteral.start, expr->expression.IntLiteral.length);
            *result = strtoull(chars, NULL, 10);
            free(chars);
            return 1;
        }
    }
}

static int TypesEqual(Type *a, Type *b) {
    if (a->type != b->type) {
        return 0;
    }

    if (a->type == PRIMITIVE) {
        return a->primitive == b->primitive;
    }

    if (a->type == ARRAY) {
        if (a->array.length != b->array.length) {
            return 0;
        }
        return TypesEqual(a->array.elementType, b->array.elementType);
    }
}

static int CanAssign(Type *expected, Type *actual) {
    if (expected->type != actual->type) {
        return 0;
    }
    if (actual->type == PRIMITIVE) {
        if (actual->primitive == INT_LITERAL) {
            TokenType validTypes[] = {SIGNED_INT, UNSIGNED_INT, UNSIGNED_LONG, SIGNED_LONG};
            if (TypeComparisonAny(expected->primitive, validTypes, 4)) {
                return 1;
            }
            return 0;
        }
        if (actual->primitive == FLOAT_LITERAL) {
            TokenType validTypes[] = {FLOAT, DOUBLE};
            if (TypeComparisonAny(expected->primitive, validTypes, 2)) {
                return 1;
            }
            return 0;
        }
        if (IsNumericType(expected) && IsNumericType(actual)) {
            Type *common = GetCommonNumericType(actual, expected);
            if (common != NULL && TypesEqual(common, expected)) {
                return 1;
            }
            return 0;
        }
        return TypesEqual(expected, actual);
    }

    if (actual->type == ARRAY) {
        if (expected->array.length != actual->array.length) {
            return 0;
        }
        return CanAssign(expected->array.elementType, actual->array.elementType);
    }
}

static int AnalyseStatement(SemanticContext *context, Statement *statement, ErrorArray *errorArray) {
    switch (statement->type) {
        case VARIABLE_DECLARATION_STATEMENT: {
            Type *varExpectedType = NULL;
            if(!ResolveTypeExpr(statement->statement->VariableDeclarationStatement.var_type, &varExpectedType)) {return 0;}
            statement->statement->VariableDeclarationStatement.resolvedType = varExpectedType;
            if (statement->statement->VariableDeclarationStatement.value != NULL) {
                if (!AnalyseExpression(context, statement->statement->VariableDeclarationStatement.value, errorArray)) {return 0;}
                if (!CanAssign(varExpectedType, statement->statement->VariableDeclarationStatement.value->resolvedType)) {
                    Error error;
                    error.stage = SEMANTIC_ERROR;
                    error.type = TYPE_MISMATCH;
                    error.TypeMismatch.typeGotten = *statement->statement->VariableDeclarationStatement.value->resolvedType;
                    error.TypeMismatch.typeExpected = *varExpectedType;
                    error.message = "Invalid Types.";
                    error.line = statement->line;
                    InsertIntoErrorArray(errorArray, error);
                    return 0;
                }
                if (!TypesEqual(varExpectedType, statement->statement->VariableDeclarationStatement.value->resolvedType)) {
                    statement->statement->VariableDeclarationStatement.value->implicitType = varExpectedType;
                }
            }

            if (LookupSymbolInScope(context->currentScope, statement->statement->VariableDeclarationStatement.name, statement->statement->VariableDeclarationStatement.length) != NULL) {
                Error error;
                error.stage = SEMANTIC_ERROR;
                error.type = DUPLICATE_SYMBOL;
                error.message = "Symbol Already Declared in current Scope.";
                error.line = statement->line;
                InsertIntoErrorArray(errorArray, error);
                return 0;
            }
            Symbol *sym = malloc(sizeof(Symbol));
            if (sym == NULL) {return 0;}
            sym->VariableSymbol.isMutable = true;
            sym->VariableSymbol.variableType = *varExpectedType;
            sym->kind = SYMBOL_VARIABLE;
            sym->nameStart = statement->statement->VariableDeclarationStatement.name;
            sym->namelength = statement->statement->VariableDeclarationStatement.length;
            return InsertSymbol(context, sym);
        }
        case VARIABLE_ASSIGNMENT_STATEMENT: {
            Symbol *sym = LookupSymbol(context, statement->statement->VariableAssignmentStatement.name, statement->statement->VariableAssignmentStatement.length);
            if (sym == NULL) { 
                Error error;
                error.stage = SEMANTIC_ERROR;
                error.type = UNDEFINED_SYMBOL;
                error.message = "Symbol does not exist in current scope (or parents).";
                error.line = statement->line;
                InsertIntoErrorArray(errorArray, error);
                return 0; // Variable not found.
            }
            if (sym->kind != SYMBOL_VARIABLE && sym->kind != SYMBOL_PARAM) { 
                Error error;
                error.stage = SEMANTIC_ERROR;
                error.type = UNDEFINED_SYMBOL;
                error.message = "Symbol is not a variable.";
                error.line = statement->line;
                InsertIntoErrorArray(errorArray, error);
                return 0;}
            if (!AnalyseExpression(context, statement->statement->VariableAssignmentStatement.value, errorArray)) {
                return 0;
            }

            if (!CanAssign(&sym->VariableSymbol.variableType, statement->statement->VariableAssignmentStatement.value->resolvedType)) {
                Error error;
                error.stage = SEMANTIC_ERROR;
                error.type = TYPE_MISMATCH;
                error.TypeMismatch.typeGotten = *statement->statement->VariableAssignmentStatement.value->resolvedType;
                error.TypeMismatch.typeExpected = sym->VariableSymbol.variableType;
                error.message = "Invalid Types.";
                error.line = statement->line;
                InsertIntoErrorArray(errorArray, error);
                return 0;
            }
            if (!TypesEqual(&sym->VariableSymbol.variableType, statement->statement->VariableAssignmentStatement.value->resolvedType)) {
                statement->statement->VariableAssignmentStatement.value->implicitType = &sym->VariableSymbol.variableType;
            }
            return 1;
        }
        case ARRAY_ASSIGNMENT_STATEMENT: {
            Symbol *sym = LookupSymbol(context, statement->statement->ArrayAssignmentStatement.name, statement->statement->ArrayAssignmentStatement.length);
            if (sym == NULL) { 
                Error error;
                error.stage = SEMANTIC_ERROR;
                error.type = UNDEFINED_SYMBOL;
                error.message = "Symbol does not exist in current scope (or parents).";
                error.line = statement->line;
                InsertIntoErrorArray(errorArray, error);
                return 0; // Variable not found.
            }
            if (sym->kind != SYMBOL_VARIABLE && sym->kind != SYMBOL_PARAM) {
                 
                Error error;
                error.stage = SEMANTIC_ERROR;
                error.type = UNDEFINED_SYMBOL;
                error.message = "Invalid Symbol for Assignment";
                error.line = statement->line;
                InsertIntoErrorArray(errorArray, error);
                return 0;
            }
            Type *currentType = &sym->VariableSymbol.variableType;
            for (size_t i = 0; i < statement->statement->ArrayAssignmentStatement.indices.length; i++) {
                if (currentType->type != ARRAY) {
                    Error error;
                    error.stage = SEMANTIC_ERROR;
                    error.type = UNDEFINED_SYMBOL;
                    error.message = "Symbol is not indexable.";
                    error.line = statement->line;
                    InsertIntoErrorArray(errorArray, error);
                    return 0; //not an array lol
                }

                if (!AnalyseExpression(context, &statement->statement->ArrayAssignmentStatement.indices.expressions[i], errorArray)) {return 0;}
                if (!IsIntegerType(statement->statement->ArrayAssignmentStatement.indices.expressions[i].resolvedType)) {
                    Error error;
                    error.stage = SEMANTIC_ERROR;
                    error.type = INVALID_ARRAY_INDEX;
                    error.message = "Array Index must be Integer Type.";
                    error.line = statement->line;
                    InsertIntoErrorArray(errorArray, error);
                    return 0; //Not an integer lol.
                }

                currentType = currentType->array.elementType;
            }
            if (!AnalyseExpression(context, statement->statement->ArrayAssignmentStatement.value, errorArray)) {return 0;}

            if (!CanAssign(currentType, statement->statement->ArrayAssignmentStatement.value->resolvedType)) {
                Error error;
                error.stage = SEMANTIC_ERROR;
                error.type = TYPE_MISMATCH;
                error.message = "Invalid Types";
                error.TypeMismatch.typeExpected = *currentType;
                error.TypeMismatch.typeGotten = *statement->statement->ArrayAssignmentStatement.value->resolvedType;
                error.line = statement->line;
                InsertIntoErrorArray(errorArray, error);
                return 0; // Variable not found.

            }

            

            if (!TypesEqual(currentType, statement->statement->ArrayAssignmentStatement.value->resolvedType)) {
                statement->statement->ArrayAssignmentStatement.value->implicitType = currentType;
            }
            return 1;
        }
        case IF_STATEMENT: {
            Scope *previousScope = context->currentScope;
            Scope bodyScope = {0};

            if (!AnalyseExpression(context, statement->statement->IfStatement.expression, errorArray)) {return 0;}
            if (!IsBoolType(statement->statement->IfStatement.expression->resolvedType)) {
                Error error;
                error.stage = SEMANTIC_ERROR;
                error.type = INVALID_CONDITION_TYPE;
                error.message = "Condition must be of type BOOL.";
                error.line = statement->line;
                InsertIntoErrorArray(errorArray, error);
                return 0; //Condition must be Bool.
            }
            bodyScope.parent = context->currentScope;
            context->currentScope = &bodyScope;
            for (size_t i = 0; i < statement->statement->IfStatement.body->length; i++) {
                if (!AnalyseStatement(context, &statement->statement->IfStatement.body->statements[i], errorArray)) {
                        context->currentScope = previousScope;
                        return 0;
                    }
            }
            if (statement->statement->IfStatement.elsebody != NULL) {
                Scope elseScope = {0};
                elseScope.parent = previousScope;
                context->currentScope = &elseScope;
                for (size_t i = 0; i < statement->statement->IfStatement.elsebody->length; i++) {
                    if (!AnalyseStatement(context, &statement->statement->IfStatement.elsebody->statements[i], errorArray)) {
                        context->currentScope = previousScope;
                        return 0;
                    }
                }
            }
            context->currentScope = previousScope;
            return 1;
        }

        case WHILE_LOOP: {
            Scope *previousScope = context->currentScope;
            Scope bodyScope = {0};

            if (!AnalyseExpression(context, statement->statement->WhileLoop.expression, errorArray)) {return 0;}
            if (!IsBoolType(statement->statement->WhileLoop.expression->resolvedType)) {
                Error error;
                error.stage = SEMANTIC_ERROR;
                error.type = INVALID_CONDITION_TYPE;
                error.message = "Condition must be of type BOOL.";
                error.line = statement->line;
                InsertIntoErrorArray(errorArray, error);
                return 0; //Condition must be Bool.
            }
            bodyScope.parent = context->currentScope;
            context->currentScope = &bodyScope;
            for (size_t i = 0; i < statement->statement->WhileLoop.body->length; i++) {
                if (!AnalyseStatement(context, &statement->statement->WhileLoop.body->statements[i], errorArray)) {
                        context->currentScope = previousScope;
                        return 0;
                    }
            }
            context->currentScope = previousScope;
            return 1;

        }

        case FUNC_DECLARATION_STATEMENT: {
            Symbol *function = LookupSymbol(context, statement->statement->FunctionDeclarationStatement.name, statement->statement->FunctionDeclarationStatement.length);
            if (function == NULL) {
                return 0; // Variable not found.
            }
            Scope *previousScope = context->currentScope;
            Symbol *previousFunction = context->currentFunction;
            Scope functionScope = {0};
            functionScope.parent = previousScope;
            context->currentFunction = function;
            context->currentScope = &functionScope;

            for (size_t i = 0; i < function->FunctionSymbol.paramCount; i++) {
                
                Symbol *newSymbol = malloc(sizeof(Symbol));
                if (newSymbol == NULL) {
                    return 0;
                }
                newSymbol->kind = SYMBOL_PARAM;
                newSymbol->nameStart = statement->statement->FunctionDeclarationStatement.ParamList.params[i].name;
                newSymbol->namelength = statement->statement->FunctionDeclarationStatement.ParamList.params[i].length;
                newSymbol->VariableSymbol.isMutable = true;
                newSymbol->VariableSymbol.variableType = function->FunctionSymbol.params[i];
                if (LookupSymbolInScope(&functionScope, newSymbol->nameStart, newSymbol->namelength)) {
                    Error error;
                    error.stage = SEMANTIC_ERROR;
                    error.type = DUPLICATE_SYMBOL;
                    error.message = "Variable already declared.";
                    error.line = statement->line;
                    InsertIntoErrorArray(errorArray, error);

                }
                if (!InsertSymbolIntoScope(&functionScope, newSymbol)) {
                    context->currentScope = previousScope;
                    context->currentFunction = previousFunction;
                    return 0;

                }
            }

            for (size_t i = 0; i < statement->statement->FunctionDeclarationStatement.body->length; i++) {
                if (!AnalyseStatement(context, &statement->statement->FunctionDeclarationStatement.body->statements[i], errorArray)) {
                    context->currentScope = previousScope;
                    context->currentFunction = previousFunction;
                    return 0;
                }
            }
            
            context->currentScope = previousScope;
            context->currentFunction = previousFunction;
            return 1;
        }

        case RETURN_STATEMENT: {
            if (context->currentFunction == NULL) {
                Error error;
                error.stage = SEMANTIC_ERROR;
                error.type = RETURN_OUTSIDE_FUNCTION;
                error.message = "Return found outside of function.";
                error.line = statement->line;
                InsertIntoErrorArray(errorArray, error);
                return 0; // Not in a function.
            }
            Type *ReturnType = NULL;
            if (statement->statement->ReturnStatement.expression == NULL) {
                ReturnType = &TYPE_VOID;
                if (!TypesEqual(ReturnType, &context->currentFunction->FunctionSymbol.returnType)) {
                    Error error;
                    error.stage = SEMANTIC_ERROR;
                    error.type = UNEXPECTED_RETURN_VALUE;
                    error.message = "Unexpected Return Value.";
                    error.line = statement->line;
                    InsertIntoErrorArray(errorArray, error);
                    return 0;
                }
                return 1;
            }
            ReturnType = &context->currentFunction->FunctionSymbol.returnType;
            if (!AnalyseExpression(context, statement->statement->ReturnStatement.expression, errorArray)) {return 0;}

            if (!CanAssign(ReturnType, statement->statement->ReturnStatement.expression->resolvedType)) {
                    Error error;
                    error.stage = SEMANTIC_ERROR;
                    error.type = INVALID_RETURN_TYPE;
                    error.message = "Invalid Return Type.";
                    error.line = statement->line;
                    InsertIntoErrorArray(errorArray, error);
                    return 0;
            }
            if (!TypesEqual(statement->statement->ReturnStatement.expression->resolvedType, ReturnType)) {
                statement->statement->ReturnStatement.expression->implicitType = ReturnType;
            }
            return 1;
        }

        case EXPRESSION_CALL: {
            return AnalyseExpression(context, statement->statement->ExpressionStatement.expression, errorArray);
        }

        case PRINT_STATEMENT: {
            if (!AnalyseExpression(context, statement->statement->PrintStatement.expression, errorArray)) {
                return 0;
            }

            if (TypesEqual(
                    statement->statement
                        ->PrintStatement.expression
                        ->resolvedType,
                    &TYPE_VOID
                )) {
                Error error;
                error.stage = SEMANTIC_ERROR;
                error.type = INVALID_OPERANDS;
                error.message = "Cannot print void expression.";
                error.line = statement->line;
                InsertIntoErrorArray(errorArray, error);
                return 0;
            }

            return 1;
        }
    }
}

static int RegisterFunction(SemanticContext *context, const Statement *statement, ErrorArray *errorArray) {
    
    Symbol *sym = malloc(sizeof(Symbol));
    sym->kind = SYMBOL_FUNCTION;
    sym->nameStart = statement->statement->FunctionDeclarationStatement.name;
    sym->namelength = statement->statement->FunctionDeclarationStatement.length;
    sym->FunctionSymbol.params = malloc(sizeof(Type) * statement->statement->FunctionDeclarationStatement.ParamList.length);
    /* Return Type Resolving*/
    if (sym->FunctionSymbol.params != NULL) {
        Type *returnType = NULL;
        if (!ResolveTypeExpr(statement->statement->FunctionDeclarationStatement.returnType, &returnType)) {return 0;}
        if (LookupSymbolInScope(context->globalScope, statement->statement->FunctionDeclarationStatement.name, statement->statement->FunctionDeclarationStatement.length) != NULL) {
                Error error;
                error.stage = SEMANTIC_ERROR;
                error.type = DUPLICATE_SYMBOL;
                error.message = "Function already declared.";
                error.line = statement->line;
                InsertIntoErrorArray(errorArray, error);
                return 0;
            return 0; 
        } // Function already declared.
        statement->statement->FunctionDeclarationStatement.resolvedReturnType = returnType;

        for (size_t i = 0; i < statement->statement->FunctionDeclarationStatement.ParamList.length; i++) {
            
            Type *resolvedParamType = NULL;

            if (!ResolveTypeExpr(
                    statement->statement
                        ->FunctionDeclarationStatement
                        .ParamList.params[i].type,
                    &resolvedParamType
                )) {
                return 0;
            }

            sym->FunctionSymbol.params[i] = *resolvedParamType;
            statement->statement->FunctionDeclarationStatement.ParamList.params[i].resolvedType = resolvedParamType;
        }

        sym->FunctionSymbol.returnType = *returnType;
        sym->FunctionSymbol.paramCount = statement->statement->FunctionDeclarationStatement.ParamList.length;

        return InsertSymbolIntoScope(context->globalScope, sym);

    }

}


ErrorArray SemanticRun(ASTArray *ast) {
    ErrorArray errorArray = {0};
    SemanticContext context = {0};
    Scope globalScope = {0};
    context.globalScope = &globalScope;
    context.currentScope = &globalScope;
    context.currentFunction = NULL;

    for (size_t i = 0; i < ast->length; i++) {
        printf("GOT PAST FUNC DECLARATION");
        if (ast->nodes[i].type==FUNC_DECLARATION_STATEMENT) {
            if (!RegisterFunction(&context, &ast->nodes[i], &errorArray)) {
                return errorArray;}
        }
    }
    printf("GOT PAST FUNC DECLARATION");
    fflush(stdout);
    size_t i = 0;
    for (size_t i = 0; i < ast->length; i++) {
        printf(
            "SEM: analysing top-level %zu, statement type=%d, line=%zu\n",
            i,
            ast->nodes[i].type,
            ast->nodes[i].line
        );
        int result = AnalyseStatement(
            &context,
            &ast->nodes[i],
            &errorArray
        );

    printf(
        "SEM: result=%d, errors=%zu\n",
        result,
        errorArray.length
    );
    }

    return errorArray;
}