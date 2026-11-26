#include "ast.h"
#include "type.h"
#include "tokens.h"

#include <stdio.h>


/* ============================================================
 * Forward declarations
 * ============================================================ */

static void PrintStatement(
    const Statement *statement,
    int indent
);

static void PrintExpression(
    const Expr *expr
);

static void PrintStatementArray(
    const StatementArray *array,
    int indent
);

static void PrintExprArray(
    const ExprArray *array
);

static void PrintTypeExpr(
    const TypeExpr *type
);

static void PrintResolvedType(
    const Type *type
);

static void PrintTokenType(
    TokenType type
);

static void PrintIndent(
    int indent
);


/* ============================================================
 * Basic utilities
 * ============================================================ */

static void PrintIndent(int indent) {
    for (int i = 0; i < indent; i++) {
        printf("    ");
    }
}


static void PrintSlice(
    const char *start,
    size_t length
) {
    if (start == NULL) {
        printf("<null>");
        return;
    }

    printf(
        "%.*s",
        (int)length,
        start
    );
}


/* ============================================================
 * Token / primitive names
 * ============================================================ */

static void PrintTokenType(TokenType type) {
    switch (type) {

        case INT_LITERAL:
            printf("int_literal");
            break;

        case FLOAT_LITERAL:
            printf("float_literal");
            break;


        case SIGNED_INT:
            printf("int");
            break;

        case UNSIGNED_INT:
            printf("uint");
            break;

        case SIGNED_LONG:
            printf("long");
            break;

        case UNSIGNED_LONG:
            printf("ulong");
            break;

        case FLOAT:
            printf("float");
            break;

        case DOUBLE:
            printf("double");
            break;

        case BOOL:
            printf("bool");
            break;

        case CHAR:
            printf("char");
            break;

        case VOID:
            printf("void");
            break;


        /* Arithmetic */

        case PLUS:
            printf("+");
            break;

        case MINUS:
            printf("-");
            break;

        case MULT:
            printf("*");
            break;

        case DIV:
            printf("/");
            break;


        /* Comparison */

        case GREATER:
            printf(">");
            break;

        case LESS:
            printf("<");
            break;

        case GE:
            printf(">=");
            break;

        case LE:
            printf("<=");
            break;


        /* Equality */

        case EQUAL_EQUAL:
            printf("==");
            break;

        case NOT_EQUAL:
            printf("!=");
            break;


        /* Logical */

        case AND:
            printf("&&");
            break;

        case OR:
            printf("||");
            break;

        case XOR:
            printf("^^");
            break;

        case NOT:
            printf("!");
            break;


        default:
            printf("TOKEN_%d", type);
            break;
    }
}


/* ============================================================
 * Parsed TypeExpr
 * ============================================================ */

static void PrintTypeExpr(
    const TypeExpr *type
) {
    if (type == NULL) {
        printf("<null-type-expr>");
        return;
    }

    PrintTokenType(
        type->baseType
    );

    for (
        size_t i = 0;
        i < type->dimensions.length;
        i++
    ) {
        printf("[");

        PrintExpression(
            &type->dimensions.expressions[i]
        );

        printf("]");
    }
}


/* ============================================================
 * Resolved semantic Type
 * ============================================================ */

static void PrintResolvedType(
    const Type *type
) {
    if (type == NULL) {
        printf("<unresolved>");
        return;
    }

    if (type->type == PRIMITIVE) {
        PrintTokenType(
            type->primitive
        );

        return;
    }

    if (type->type == ARRAY) {
        /*
         * Your semantic representation is:
         *
         * ARRAY(length)
         *     -> elementType
         *
         * but we print it in normal QLang notation:
         *
         * int[2][3]
         */

        const Type *current = type;

        /*
         * Find the primitive base first.
         */
        while (
            current != NULL &&
            current->type == ARRAY
        ) {
            current =
                current->array.elementType;
        }

        if (current == NULL) {
            printf("<invalid-array-type>");
            return;
        }

        PrintResolvedType(current);

        /*
         * Now print the dimensions from
         * outermost to innermost.
         */
        current = type;

        while (
            current != NULL &&
            current->type == ARRAY
        ) {
            printf(
                "[%zu]",
                current->array.length
            );

            current =
                current->array.elementType;
        }

        return;
    }

    printf("<unknown-type>");
}


/* ============================================================
 * Semantic expression annotation
 * ============================================================ */

static void PrintExprSemanticInfo(
    const Expr *expr
) {
    printf(" : ");

    PrintResolvedType(
        expr->resolvedType
    );

    if (expr->implicitType != NULL) {
        printf(" -> ");

        PrintResolvedType(
            expr->implicitType
        );
    }
}


/* ============================================================
 * ExprArray
 * ============================================================ */

static void PrintExprArray(
    const ExprArray *array
) {
    if (array == NULL) {
        return;
    }

    for (
        size_t i = 0;
        i < array->length;
        i++
    ) {
        if (i > 0) {
            printf(", ");
        }

        PrintExpression(
            &array->expressions[i]
        );
    }
}


/* ============================================================
 * Expressions
 * ============================================================ */

static void PrintExpression(
    const Expr *expr
) {
    if (expr == NULL) {
        printf("NULL");
        return;
    }

    switch (expr->type) {

        /* ----------------------------------------------------
         * Integer literal
         * ---------------------------------------------------- */

        case INT_LIT: {
            printf("INT(");

            PrintSlice(
                expr->expression
                    .IntLiteral
                    .start,

                expr->expression
                    .IntLiteral
                    .length
            );

            printf(")");

            PrintExprSemanticInfo(expr);

            break;
        }


        /* ----------------------------------------------------
         * Float literal
         * ---------------------------------------------------- */

        case FLOAT_LIT: {
            printf("FLOAT(");

            PrintSlice(
                expr->expression
                    .FloatLiteral
                    .start,

                expr->expression
                    .FloatLiteral
                    .length
            );

            printf(")");

            PrintExprSemanticInfo(expr);

            break;
        }


        /* ----------------------------------------------------
         * Boolean literal
         * ---------------------------------------------------- */

        case BOOL_LIT: {
            printf(
                "BOOL(%s)",
                expr->expression
                        .BooleanLiteral
                        .boolean
                    ? "true"
                    : "false"
            );

            PrintExprSemanticInfo(expr);

            break;
        }


        /* ----------------------------------------------------
         * Character literal
         * ---------------------------------------------------- */

        case CHAR_LIT: {
            printf(
                "CHAR('%c')",
                expr->expression
                    .CharacterLiteral
                    .character
            );

            PrintExprSemanticInfo(expr);

            break;
        }


        /* ----------------------------------------------------
         * Variable
         * ---------------------------------------------------- */

        case VARIABLE: {
            printf("VAR(");

            PrintSlice(
                expr->expression.Variable.name,
                expr->expression.Variable.length
            );

            printf(")");

            PrintExprSemanticInfo(expr);

            break;
        }


        /* ----------------------------------------------------
         * Binary
         * ---------------------------------------------------- */

        case BIN_EXPR: {
            printf("(");

            PrintExpression(
                expr->expression
                    .BinaryExpr
                    .left
            );

            printf(" ");

            PrintTokenType(
                expr->expression
                    .BinaryExpr
                    .op
            );

            printf(" ");

            PrintExpression(
                expr->expression
                    .BinaryExpr
                    .right
            );

            printf(")");

            PrintExprSemanticInfo(expr);

            break;
        }


        /* ----------------------------------------------------
         * Unary
         * ---------------------------------------------------- */

        case UNARY_EXPR: {
            printf("UNARY(");

            PrintTokenType(
                expr->expression
                    .UnaryExpr
                    .op
            );

            printf(" ");

            PrintExpression(
                expr->expression
                    .UnaryExpr
                    .value
            );

            printf(")");

            PrintExprSemanticInfo(expr);

            break;
        }


        /* ----------------------------------------------------
         * Function call
         * ---------------------------------------------------- */

        case FUNC_CALL: {
            printf("CALL(");

            PrintSlice(
                expr->expression
                    .FunctionCall
                    .name,

                expr->expression
                    .FunctionCall
                    .length
            );

            printf("(");

            PrintExprArray(
                &expr->expression
                    .FunctionCall
                    .params
            );

            printf("))");

            PrintExprSemanticInfo(expr);

            break;
        }


        /* ----------------------------------------------------
         * Array access
         * ---------------------------------------------------- */

        case ARRAY_ACCESS: {
            printf("ARRAY_ACCESS(");

            PrintSlice(
                expr->expression
                    .ArrayAccess
                    .name,

                expr->expression
                    .ArrayAccess
                    .length
            );

            for (
                size_t i = 0;
                i < expr->expression
                    .ArrayAccess
                    .indices
                    .length;
                i++
            ) {
                printf("[");

                PrintExpression(
                    &expr->expression
                        .ArrayAccess
                        .indices
                        .expressions[i]
                );

                printf("]");
            }

            printf(")");

            PrintExprSemanticInfo(expr);

            break;
        }


        /* ----------------------------------------------------
         * Array literal
         * ---------------------------------------------------- */

        case ARRAY_LIT: {
            printf("ARRAY_LIT([");

            PrintExprArray(
                &expr->expression
                    .ArrayLiteral
                    .arrayitems
            );

            printf("])");

            PrintExprSemanticInfo(expr);

            break;
        }


        default: {
            printf(
                "UNKNOWN_EXPR(%d)",
                expr->type
            );

            break;
        }
    }
}


/* ============================================================
 * Statement array
 * ============================================================ */

static void PrintStatementArray(
    const StatementArray *array,
    int indent
) {
    if (array == NULL) {
        return;
    }

    for (
        size_t i = 0;
        i < array->length;
        i++
    ) {
        PrintStatement(
            &array->statements[i],
            indent
        );
    }
}


/* ============================================================
 * Statements
 * ============================================================ */

static void PrintStatement(
    const Statement *statement,
    int indent
) {
    if (
        statement == NULL ||
        statement->statement == NULL
    ) {
        PrintIndent(indent);
        printf("NULL_STATEMENT\n");
        return;
    }

    const StatementDef *def =
        statement->statement;

    switch (statement->type) {

        /* ----------------------------------------------------
         * Variable declaration
         * ---------------------------------------------------- */

        case VARIABLE_DECLARATION_STATEMENT: {
            PrintIndent(indent);

            printf(
                "VAR_DECLARE [line %zu] (",
                statement->line
            );

            PrintTypeExpr(
                &def->VariableDeclarationStatement
                    .var_type
            );

            printf(" ");

            PrintSlice(
                def->VariableDeclarationStatement
                    .name,

                def->VariableDeclarationStatement
                    .length
            );

            if (
                def->VariableDeclarationStatement
                    .value != NULL
            ) {
                printf(" = ");

                PrintExpression(
                    def->VariableDeclarationStatement
                        .value
                );
            }

            printf(")\n");

            break;
        }


        /* ----------------------------------------------------
         * Variable assignment
         * ---------------------------------------------------- */

        case VARIABLE_ASSIGNMENT_STATEMENT: {
            PrintIndent(indent);

            printf(
                "VAR_ASSIGN [line %zu] (",
                statement->line
            );

            PrintSlice(
                def->VariableAssignmentStatement
                    .name,

                def->VariableAssignmentStatement
                    .length
            );

            printf(" = ");

            PrintExpression(
                def->VariableAssignmentStatement
                    .value
            );

            printf(")\n");

            break;
        }


        /* ----------------------------------------------------
         * Array assignment
         * ---------------------------------------------------- */

        case ARRAY_ASSIGNMENT_STATEMENT: {
            PrintIndent(indent);

            printf(
                "ARRAY_ASSIGN [line %zu] (",
                statement->line
            );

            PrintSlice(
                def->ArrayAssignmentStatement.name,
                def->ArrayAssignmentStatement.length
            );

            for (
                size_t i = 0;
                i < def->ArrayAssignmentStatement
                    .indices.length;
                i++
            ) {
                printf("[");

                PrintExpression(
                    &def->ArrayAssignmentStatement
                        .indices
                        .expressions[i]
                );

                printf("]");
            }

            printf(" = ");

            PrintExpression(
                def->ArrayAssignmentStatement.value
            );

            printf(")\n");

            break;
        }


        /* ----------------------------------------------------
         * Print
         * ---------------------------------------------------- */

        case PRINT_STATEMENT: {
            PrintIndent(indent);

            printf(
                "PRINT [line %zu] (",
                statement->line
            );

            PrintExpression(
                def->PrintStatement.expression
            );

            printf(")\n");

            break;
        }


        /* ----------------------------------------------------
         * Return
         * ---------------------------------------------------- */

        case RETURN_STATEMENT: {
            PrintIndent(indent);

            printf(
                "RETURN [line %zu] (",
                statement->line
            );

            if (
                def->ReturnStatement.expression ==
                NULL
            ) {
                printf("VOID");
            }
            else {
                PrintExpression(
                    def->ReturnStatement.expression
                );
            }

            printf(")\n");

            break;
        }


        /* ----------------------------------------------------
         * While
         * ---------------------------------------------------- */

        case WHILE_LOOP: {
            PrintIndent(indent);

            printf(
                "WHILE [line %zu] (",
                statement->line
            );

            PrintExpression(
                def->WhileLoop.expression
            );

            printf(") {\n");

            PrintStatementArray(
                def->WhileLoop.body,
                indent + 1
            );

            PrintIndent(indent);
            printf("}\n");

            break;
        }


        /* ----------------------------------------------------
         * If / elf / else
         * ---------------------------------------------------- */

        case IF_STATEMENT: {
            PrintIndent(indent);

            printf(
                "IF [line %zu] (",
                statement->line
            );

            PrintExpression(
                def->IfStatement.expression
            );

            printf(") {\n");

            PrintStatementArray(
                def->IfStatement.body,
                indent + 1
            );

            PrintIndent(indent);
            printf("}");

            if (
                def->IfStatement.elsebody != NULL
            ) {
                printf(" ELSE {\n");

                PrintStatementArray(
                    def->IfStatement.elsebody,
                    indent + 1
                );

                PrintIndent(indent);
                printf("}");
            }

            printf("\n");

            break;
        }


        /* ----------------------------------------------------
         * Function declaration
         * ---------------------------------------------------- */

        case FUNC_DECLARATION_STATEMENT: {
            PrintIndent(indent);

            printf(
                "FUNCTION_DECLARE [line %zu] (",
                statement->line
            );

            PrintTypeExpr(
                &def->FunctionDeclarationStatement
                    .returnType
            );

            printf(" ");

            PrintSlice(
                def->FunctionDeclarationStatement
                    .name,

                def->FunctionDeclarationStatement
                    .length
            );

            printf("(");

            const ParamArray *params =
                &def->FunctionDeclarationStatement
                    .ParamList;

            for (
                size_t i = 0;
                i < params->length;
                i++
            ) {
                if (i > 0) {
                    printf(", ");
                }

                PrintTypeExpr(
                    &params->params[i].type
                );

                printf(" ");

                PrintSlice(
                    params->params[i].name,
                    params->params[i].length
                );

                if (
                    params->params[i]
                        .defaultValue != NULL
                ) {
                    printf(" = ");

                    PrintExpression(
                        params->params[i]
                            .defaultValue
                    );
                }
            }

            printf(") {\n");

            PrintStatementArray(
                def->FunctionDeclarationStatement.body,
                indent + 1
            );

            PrintIndent(indent);
            printf("})\n");

            break;
        }


        /* ----------------------------------------------------
         * Expression statement
         * ---------------------------------------------------- */

        case EXPRESSION_CALL: {
            PrintIndent(indent);

            printf(
                "EXPR_STATEMENT [line %zu] (",
                statement->line
            );

            PrintExpression(
                def->ExpressionStatement.expression
            );

            printf(")\n");

            break;
        }


        default: {
            PrintIndent(indent);

            printf(
                "UNKNOWN_STATEMENT(%d)"
                " [line %zu]\n",
                statement->type,
                statement->line
            );

            break;
        }
    }
}


/* ============================================================
 * Public AST printer
 * ============================================================ */

void PrintAST(
    const ASTArray *ast
) {
    if (ast == NULL) {
        printf("NULL_AST\n");
        return;
    }

    printf(
        "========================================\n"
    );

    printf(
        "          QLANG ANNOTATED AST\n"
    );

    printf(
        "========================================\n"
    );

    for (
        size_t i = 0;
        i < ast->length;
        i++
    ) {
        PrintStatement(
            &ast->nodes[i],
            0
        );
    }

    printf(
        "========================================\n"
    );
}