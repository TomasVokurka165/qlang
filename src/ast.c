#include "ast.h"
#include <stdlib.h>


/*Inserts into the ParamArray provided; resizing if the array is full.*/
int InsertIntoParamArray(ParamArray *paramArray, Param param) {

    if (paramArray->length >= paramArray->capacity) {

        size_t newCap = paramArray->capacity == 0 ? 8 : paramArray->capacity * 2;
        Param *temp = realloc(paramArray->params, sizeof(Param) * newCap);

        if (temp == NULL) {
            return 0;
        }

        paramArray->capacity = newCap;
        paramArray->params = temp;
        
    }

    paramArray->params[paramArray->length] = param;
    paramArray->length++;

    return 1;

}

/*Inserts into the ASTArray provided; resizing if the array is full.*/
int InsertIntoASTArray(ASTArray *astArray, Statement statement) {

    if (astArray->length >= astArray->capacity) {

        size_t newCap = astArray->capacity == 0 ? 8 : astArray->capacity * 2;
        Statement *temp = realloc(astArray->nodes, sizeof(Statement) * newCap);

        if (temp == NULL) {
            return 0;
        }

        astArray->capacity = newCap;
        astArray->nodes = temp;
        
    }

    astArray->nodes[astArray->length] = statement;
    astArray->length++;
    
    return 1;

}


int InsertIntoStatementArray(StatementArray *statementArray, Statement statement) {

    if (statementArray->length >= statementArray->capacity) {

        size_t newCap = statementArray->capacity == 0 ? 8 : statementArray->capacity * 2;
        Statement *temp = realloc(statementArray->statements, sizeof(Statement) * newCap);

        if (temp == NULL) {
            return 0;
        }

        statementArray->capacity = newCap;
        statementArray->statements = temp;
        
    }

    statementArray->statements[statementArray->length] = statement;
    statementArray->length++;

    return 1;
}

int InsertIntoExpressionArray(ExprArray *exprArray, Expr expr) {

    if (exprArray->length >= exprArray->capacity) {

        size_t newCap = exprArray->capacity == 0 ? 8 : exprArray->capacity * 2;
        Expr *temp = realloc(exprArray->expressions, sizeof(Expr) * newCap);

        if (temp == NULL) {
            return 0;
        }

        exprArray->capacity = newCap;
        exprArray->expressions = temp;
        
    }

    exprArray->expressions[exprArray->length] = expr;
    exprArray->length++;
    
    return 1;
}