#ifndef QLANG_AST_H
#define QLANG_AST_H

#include <stddef.h>

#include "type.h"
#include "tokens.h"


typedef struct Expr Expr;
typedef union ExprDef ExprDef;
typedef struct ExprArray ExprArray;
typedef struct Statement Statement;
typedef union StatementDef StatementDef;
typedef struct StatementArray StatementArray;
typedef struct TypeExpr TypeExpr;

struct ExprArray {
    Expr *expressions;
    size_t length;
    size_t capacity;
};


struct TypeExpr{
    TokenType baseType;
    ExprArray dimensions;
};

typedef enum {
    INT_LIT,
    BIN_EXPR,
    UNARY_EXPR,
    VARIABLE,
    FUNC_CALL,
    BOOL_LIT,
    CHAR_LIT,
    FLOAT_LIT,
    ARRAY_ACCESS,
    ARRAY_LIT
} ExprType;

typedef enum {
    IF_STATEMENT,
    VARIABLE_DECLARATION_STATEMENT,
    PRINT_STATEMENT,
    VARIABLE_ASSIGNMENT_STATEMENT,
    WHILE_LOOP,
    FUNC_DECLARATION_STATEMENT,
    RETURN_STATEMENT,
    ARRAY_ASSIGNMENT_STATEMENT,
    EXPRESSION_CALL
} StatementType;

typedef struct {
    TypeExpr type;
    const char *name;
    size_t length;
    Expr *defaultValue;
    Type *resolvedType;
} Param;


typedef struct {
    Param *params;
    size_t length;
    size_t capacity;

} ParamArray;





union ExprDef {
    struct {
        const char *start;
        size_t length;
    } IntLiteral;
    struct {
        const char *start;
        size_t length;
    } FloatLiteral;
    struct {
        Expr *left;
        Expr *right;
        TokenType op;
    } BinaryExpr;
    struct {
        TokenType op;
        Expr *value;
    } UnaryExpr;
    struct {
        const char *name;
        size_t length;
    } Variable;
    struct {
        char *name;
        size_t length;
        ExprArray params;

    } FunctionCall;
    struct {
        int boolean;
    } BooleanLiteral;
    struct {
        char character;
    } CharacterLiteral;
    struct {
        const char *name;
        size_t length;
        ExprArray indices;
    } ArrayAccess;
    struct {
        ExprArray arrayitems;
        size_t length;
    } ArrayLiteral;
};

struct Expr {
    ExprType type;
    size_t line;
    Type *resolvedType;
    Type *implicitType;
    ExprDef expression;
};

struct Statement {
    StatementType type;
    size_t line;
    StatementDef *statement;
};

struct StatementArray {
    Statement *statements;
    size_t length;
    size_t capacity;
};



union StatementDef {
    /*Holds definition for ALL statements.*/

    struct {
        Expr *expression;
        StatementArray *body;
        StatementArray *elsebody;
    } IfStatement;
    
    struct {
        Expr *expression;
    } PrintStatement;
    
    struct {
        const char *name;
        size_t length;
        Expr *value;
        TypeExpr var_type;
        Type *resolvedType;
    } VariableDeclarationStatement;
    
    struct {
        const char *name;
        size_t length;
        Expr *value;
    } VariableAssignmentStatement;
    
    struct {
        Expr *expression;
        StatementArray *body;
    } WhileLoop;
    
    struct {
        const char *name;
        size_t length;
        TypeExpr returnType;
        Type *resolvedReturnType;
        ParamArray ParamList;
        StatementArray *body;
    } FunctionDeclarationStatement;
    
    struct {
        Expr *expression;
    } ReturnStatement;
    
    struct {
        const char *name;
        size_t length;
        ExprArray indices;
        Expr *value;
    } ArrayAssignmentStatement;
    struct {
        Expr *expression;
    } ExpressionStatement;

};





/*Dynamic Array of statement nodes.*/
typedef struct {

    Statement *nodes;
    size_t length;
    size_t capacity;

} ASTArray;

int InsertIntoParamArray(ParamArray *, Param);
int InsertIntoASTArray(ASTArray *, Statement);
int InsertIntoStatementArray(StatementArray *, Statement);
int InsertIntoExpressionArray(ExprArray *, Expr);

#endif