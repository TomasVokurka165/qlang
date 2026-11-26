
#include "parser.h"
#include "tokens.h"
#include "type.h"
#include "errors.h"
#include "utils.h"
#include <stdlib.h>
#include <stddef.h>

typedef struct {
    TokenArray *tokens;
    size_t pos;
} Parser;

static int ParserPeek(Parser *, Token *);
static int ParserAdvance(Parser *, Token *);
static int ParserConsume(Parser *, TokenType , Token *);
static int ParserArrayLiteral(Parser *, Expr *, ErrorArray *);
static int ParserIdentifier(Parser *, Expr *, ErrorArray *);
static int ParserPrimary(Parser *, Expr * , ErrorArray *);
static int ParserOr(Parser *, Expr *, ErrorArray *);
static int ParserXor(Parser *, Expr *, ErrorArray *);
static int ParserAnd(Parser *, Expr *, ErrorArray *);
static int ParserEquality(Parser *, Expr *, ErrorArray *);
static int ParserComparison(Parser *, Expr *, ErrorArray *);
static int ParserTerm(Parser *, Expr *, ErrorArray *);
static int ParserFactor(Parser *, Expr *, ErrorArray *);
static int ParserUnary(Parser *, Expr *, ErrorArray *);
static int ParserExpression(Parser *, Expr *, ErrorArray *);
static int ParserVariableDeclaration(Parser *, Statement *, ErrorArray *);
static int ParserIfStatement(Parser *, Statement *, ErrorArray *);
static int ParserWhileStatement(Parser *, Statement *, ErrorArray *);
static int ParserVariableAssignment(Parser *, Statement *, ErrorArray *);
static int ParserFunctionDeclaration(Parser *, Statement *, ErrorArray *);
static int ParserTypeExpr(Parser *, TypeExpr *, ErrorArray *);
static int ParserStatement(Parser *, Statement *, ErrorArray *);
static int ParserFunctionCall(Parser *, Statement *, ErrorArray *);

/* Base Parser Operations. */

/* Parser Peek Returns a token without advancing the parser position. Returns an int*/
static int ParserPeek(Parser *parser, Token *result) {
    if (parser->pos >= parser->tokens->length) { return 0; }
    *result = parser->tokens->tokens[parser->pos];
    return 1;
}

/* Parser Advance Returns a token and advances the parser position by 1. Returns an int*/
static int ParserAdvance(Parser *parser, Token *result) {
    Token current;
    if (!ParserPeek(parser, &current)) { return 0; }
    if (result) {
        *result = current;
    }

    parser->pos++;
    return 1;

}

/* Parser Consume Returns a token and advances the parser position only IF the TokenType of Type matches the provided TokenType. Returns an int*/
static int ParserConsume(Parser *parser, TokenType expected_type, Token *result) {
    Token current;
    if (!ParserPeek(parser, &current)) { return 0; }

    if (current.type != expected_type) { ParserPeek(parser, result); return 0; }

    return ParserAdvance(parser, result);
}

/* Expression Functions */
/* The functions below handle all the logic for expressions, especially handling logic presidence*/

/* Parser Primary and Helper Functions*/


static int ParserArrayLiteral(Parser *parser, Expr *result, ErrorArray *errorArray) {
    Token current;
    ParserAdvance(parser, &current);
    ExprArray temp = {0};
    result->type = ARRAY_LIT;
    result->resolvedType = NULL;
    result->implicitType = NULL;
    result->line = current.line;

    /* Rewriting code to better check for invalid array literals.*/
    // Valid array literals: [expr (, expr)* ,?];
    Token peek;
    Expr tempExpr;
    
    // After each expression, next must be , or ] or eof. else another error.

    if (!ParserPeek(parser, &peek)) {return 0;}
    if (peek.type == RBRACKET) {
        ParserAdvance(parser, &current);
        result->expression.ArrayLiteral.arrayitems = temp;
        result->expression.ArrayLiteral.length = temp.length;
        return 1;
    }

    if (!ParserExpression(parser, &tempExpr, errorArray)) {
        if (peek.type == EOF_TOKEN) {
            Error error;
            error.stage = PARSER_ERROR;
            error.type = MISSING_DELIMITER;
            error.message = "Missing ']'";
            error.line = parser->tokens->tokens[parser->pos].line;
            InsertIntoErrorArray(errorArray, error);
            return 0;
        } else {
            Error error;
            error.stage = PARSER_ERROR;
            error.type = UNEXPECTED_EXPRESSION;
            error.message = "Expected Expression, got: ";
            error.line = parser->tokens->tokens[parser->pos].line;
            error.UnexpectedExpression.offendingExpr = peek;
            InsertIntoErrorArray(errorArray, error);
            return 0;
        }
    }
    InsertIntoExpressionArray(&temp, tempExpr);
    while (true) {
        if (!ParserPeek(parser, &peek)) {return 0;}
        if (peek.type == COMMA) {
            ParserAdvance(parser, &current);
            if (!ParserPeek(parser, &peek)) {return 0;}
            if (peek.type == RBRACKET) {
                ParserAdvance(parser, &current);
                break;
            }

            if (!ParserExpression(parser, &tempExpr, errorArray)) {
                
                if (peek.type == EOF_TOKEN) {
                    Error error;
                    error.stage = PARSER_ERROR;
                    error.type = MISSING_DELIMITER;
                    error.message = "Missing ']'";
                    error.line = parser->tokens->tokens[parser->pos].line;
                    InsertIntoErrorArray(errorArray, error);
                    return 0;
                } else {
                    Error error;
                    error.stage = PARSER_ERROR;
                    error.type = UNEXPECTED_EXPRESSION;
                    error.message = "Expected ',' or ']', got: ";
                    error.line = parser->tokens->tokens[parser->pos].line;
                    error.UnexpectedExpression.offendingExpr = peek;
                    InsertIntoErrorArray(errorArray, error);
                    return 0;
                }
            }
            InsertIntoExpressionArray(&temp, tempExpr);
        } else if (peek.type == RBRACKET) {
            ParserAdvance(parser, &current);
            break;
        } else if (peek.type == EOF_TOKEN) {
            Error error;
            error.stage = PARSER_ERROR;
            error.type = MISSING_DELIMITER;
            error.message = "Missing ']'";
            error.line = parser->tokens->tokens[parser->pos].line;
            InsertIntoErrorArray(errorArray, error);
            return 0;

        } else {
            Error error;
            error.stage = PARSER_ERROR;
            error.type = UNEXPECTED_EXPRESSION;
            error.message = "Expected ',' or ']', got: ";
            error.line = parser->tokens->tokens[parser->pos].line;
            error.UnexpectedExpression.offendingExpr = peek;
            InsertIntoErrorArray(errorArray, error);
            return 0;
        }
        
    }
    result->expression.ArrayLiteral.arrayitems = temp;
    result->expression.ArrayLiteral.length = temp.length;
    return 1;
}

static int ParserIdentifier(Parser *parser, Expr *result, ErrorArray *errorArray) {
    Token current;
    ParserAdvance(parser, &current);
    
    Token peek;
    if (!ParserPeek(parser, &peek)) { return 0; }

    switch (peek.type) {
        case LPAREN: {

            result->type = FUNC_CALL;
            result->line = current.line;
            result->resolvedType = NULL;
            result->implicitType = NULL;
            result->expression.FunctionCall.name = current.lexeme_start;
            result->expression.FunctionCall.length = current.length;
            ParserAdvance(parser, &current);

            ExprArray params = {0};
            if (!ParserPeek(parser, &peek)) { return 0; }
            if (peek.type == RPAREN) {
                result->expression.FunctionCall.params = params;
                ParserAdvance(parser, &current);
                return 1;
            }
            if (peek.type == EOF_TOKEN) {
                Error error;
                error.stage = PARSER_ERROR;
                error.type = MISSING_DELIMITER;
                error.message = "Expected ')'";
                error.line = parser->tokens->tokens[parser->pos].line;
                InsertIntoErrorArray(errorArray, error);
                return 0;

            }
            Expr temp;
            if (!(ParserExpression(parser, &temp, errorArray))) {
                Error error;
                error.stage = PARSER_ERROR;
                error.type = UNEXPECTED_TOKEN;
                error.message = "Expected Expression, got: ";
                error.line = parser->tokens->tokens[parser->pos].line;
                error.UnexpectedToken.offendingToken = peek;
                InsertIntoErrorArray(errorArray, error);
                return 0;
            }
            InsertIntoExpressionArray(&params, temp);
            while (true) {
                if (!ParserPeek(parser, &peek)) { return 0; }
                if (peek.type == COMMA) {
                    ParserAdvance(parser, &current);
                    if (!ParserPeek(parser, &peek)) { return 0; }
                    if (peek.type == EOF_TOKEN) {
                        Error error;
                        error.stage = PARSER_ERROR;
                        error.type = MISSING_DELIMITER;
                        error.message = "Expected ')'";
                        error.line = parser->tokens->tokens[parser->pos].line;
                        InsertIntoErrorArray(errorArray, error);
                        return 0;

                    }
                    if (!(ParserExpression(parser, &temp, errorArray))) {
                        Error error;
                        error.stage = PARSER_ERROR;
                        error.type = UNEXPECTED_TOKEN;
                        error.message = "Expected Expression, got: ";
                        error.line = parser->tokens->tokens[parser->pos].line;
                        error.UnexpectedToken.offendingToken = peek;
                        InsertIntoErrorArray(errorArray, error);
                        return 0;
                    }
                    InsertIntoExpressionArray(&params, temp);
                } else if (peek.type == RPAREN) {
                    result->expression.FunctionCall.params = params;
                    ParserAdvance(parser, &current);
                    return 1;
                } else {
                    Error error;
                    error.stage = PARSER_ERROR;
                    error.type = UNEXPECTED_TOKEN;
                    error.message = "Expected ',' or ')', got: ";
                    error.line = parser->tokens->tokens[parser->pos].line;
                    error.UnexpectedToken.offendingToken = peek;
                    InsertIntoErrorArray(errorArray, error);
                    return 0;
                }
            }
        }
        case LBRACKET:{
            result->type = ARRAY_ACCESS;
            result->resolvedType = NULL;
            result->line = current.line;
    result->implicitType = NULL;
            result->expression.ArrayAccess.name = current.lexeme_start;
            result->expression.ArrayAccess.length = current.length;
            ParserAdvance(parser, &current);

            ExprArray indices = {0};
            //next MUST BE expression, then MUST BE ].
            if (!ParserPeek(parser, &peek)) { return 0; }

            while (true) {
                Expr index;
                if (!ParserExpression(parser, &index, errorArray)) {
                    Error error;
                    error.stage = PARSER_ERROR;
                    error.type = UNEXPECTED_TOKEN;
                    error.message = "Expected Expression, got: ";
                    error.line = parser->tokens->tokens[parser->pos].line;
                    error.UnexpectedToken.offendingToken = peek;
                    InsertIntoErrorArray(errorArray, error);
                    return 0;
                }
                InsertIntoExpressionArray(&indices, index);
                if (!ParserConsume(parser, RBRACKET, &peek)) {
                    Error error;
                    error.stage = PARSER_ERROR;
                    error.type = MISSING_DELIMITER;
                    error.message = "Expected ']'";
                    error.line = parser->tokens->tokens[parser->pos].line;
                    InsertIntoErrorArray(errorArray, error);
                    return 0;
                }
                if (!ParserPeek(parser, &peek)) { return 0; }
                if (peek.type == LBRACKET) {
                    ParserAdvance(parser, &current);
                } else {
                    break;
                }

            }
            result->expression.ArrayAccess.indices = indices;
            return 1;
        }

        default: {
            result->type = VARIABLE; // Placeholder for variable handling
            result->line = current.line;
            result->resolvedType = NULL;
             result->implicitType = NULL;
            result->expression.Variable.name = current.lexeme_start; // Placeholder for variable name assignment
            result->expression.Variable.length = current.length; // Placeholder for variable length assignment
            return 1;
        }
        
    }
}


static int ParserPrimary(Parser *parser, Expr *result, ErrorArray *errorArray) {
    Token current;
    if (!ParserPeek(parser, &current)) {
        return 0;
    }
    switch (current.type) {
        case INT_LITERAL: {
            ParserAdvance(parser, &current);
            result->type = INT_LIT;
            result->resolvedType = NULL;
            result->implicitType = NULL;
            result->line = current.line;
            result->expression.IntLiteral.start = current.lexeme_start;
            result->expression.IntLiteral.length = current.length;
            return 1;
        }
        case FLOAT_LITERAL: {
            ParserAdvance(parser, &current);
            result->type = FLOAT_LIT;
            result->resolvedType = NULL;
            result->implicitType = NULL;
            result->line = current.line;
            result->expression.FloatLiteral.start = current.lexeme_start;
            result->expression.FloatLiteral.length = current.length;
            return 1;
        }
        case QUOTE: {
            ParserAdvance(parser, &current);
            ParserAdvance(parser, &current);

            result->type = CHAR_LIT;
            result->resolvedType = NULL;
            result->implicitType = NULL;
            result->line = current.line;
            result->expression.CharacterLiteral.character = *current.lexeme_start;

            if (!ParserConsume(parser, QUOTE, &current)) {
                Error error;
                error.stage = PARSER_ERROR;
                error.type = MISSING_DELIMITER;
                error.message = "Expected ''' ";
                error.line = parser->tokens->tokens[parser->pos].line;
                InsertIntoErrorArray(errorArray, error);
                return 0;
            }
            return 1;
        }
        case TRUETYPE:
        case FALSETYPE: {
            ParserAdvance(parser, &current);
            result->type = BOOL_LIT;
            result->resolvedType = NULL;
            result->implicitType = NULL;
            result->line = current.line;
            result->expression.BooleanLiteral.boolean = current.type == TRUETYPE ? 1 : 0;
            return 1;
        }

        case LPAREN: {
            ParserAdvance(parser, &current);
            if (!ParserExpression(parser, result, errorArray)) {
                return 0;
            }
            if (!ParserConsume(parser, RPAREN, &current)) {
                Error error;
                error.stage = PARSER_ERROR;
                error.type = MISSING_DELIMITER;
                error.message = "Expected ')'";
                error.line = parser->tokens->tokens[parser->pos].line;
                InsertIntoErrorArray(errorArray, error);
                return 0;
            }
            return 1;
        }
        case LBRACKET: {
            return ParserArrayLiteral(parser, result, errorArray);
        }

        case IDENTIFIER: {
            return ParserIdentifier(parser, result, errorArray);
        }

        default: {
            Error error;
            error.stage = PARSER_ERROR;
            error.type = UNEXPECTED_TOKEN;
            error.message = "Unexpected Token: ";
            error.line = parser->tokens->tokens[parser->pos].line;
            error.UnexpectedToken.offendingToken = current;
            InsertIntoErrorArray(errorArray, error);
            return 0;
        }
    }
}



/* Precedence Hierarchy for Expressions */

static int ParserOr(Parser *parser, Expr *result, ErrorArray *errorArray) {
    Expr left;
    
    if (!ParserXor(parser, &left, errorArray)) {return 0;}

    Token peek;
    if (!ParserPeek(parser, &peek)) {return 0;}

    while (peek.type == OR) {
        Token op;
        Expr right;
        if (!ParserAdvance(parser, &op)) {return 0;}
        if (!ParserXor(parser, &right, errorArray)) {return 0;}


        Expr *right_ptr = malloc(sizeof *right_ptr);
        Expr *left_ptr = malloc(sizeof *left_ptr);

        if (left_ptr == NULL || right_ptr == NULL) {
            free(left_ptr);
            free(right_ptr);
            return 0;
        }

        *left_ptr = left;
        *right_ptr = right;

        Expr binary_expr = {.type=BIN_EXPR,
                            .expression.BinaryExpr.left=left_ptr, 
                            .expression.BinaryExpr.right=right_ptr, 
                            .expression.BinaryExpr.op=op.type,
                            };
        left = binary_expr;
        if (!ParserPeek(parser, &peek)) {return 0;}
    }

    *result = left;
    return 1;
    
}

static int ParserXor(Parser *parser, Expr *result, ErrorArray *errorArray) {
    Expr left;
    
    if (!ParserAnd(parser, &left, errorArray)) {return 0;}

    Token peek;
    if (!ParserPeek(parser, &peek)) {return 0;}

    while (peek.type == XOR) {
        Token op;
        Expr right;
        if (!ParserAdvance(parser, &op)) {return 0;}
        if (!ParserAnd(parser, &right, errorArray)) {return 0;}


        Expr *right_ptr = malloc(sizeof *right_ptr);
        Expr *left_ptr = malloc(sizeof *left_ptr);

        if (left_ptr == NULL || right_ptr == NULL) {
            free(left_ptr);
            free(right_ptr);
            return 0;
        }

        *left_ptr = left;
        *right_ptr = right;

        Expr binary_expr = {.type=BIN_EXPR,
                            .expression.BinaryExpr.left=left_ptr, 
                            .expression.BinaryExpr.right=right_ptr, 
                            .expression.BinaryExpr.op=op.type,
                            };
        left = binary_expr;
        if (!ParserPeek(parser, &peek)) {return 0;}
    }

    *result = left;
    return 1;
    
}

static int ParserAnd(Parser *parser, Expr *result, ErrorArray *errorArray) {
    Expr left;
    
    if (!ParserEquality(parser, &left, errorArray)) {return 0;}

    Token peek;
    if (!ParserPeek(parser, &peek)) {return 0;}

    while (peek.type == AND) {
        Token op;
        Expr right;
        if (!ParserAdvance(parser, &op)) {return 0;}
        if (!ParserEquality(parser, &right, errorArray)) {return 0;}


        Expr *right_ptr = malloc(sizeof *right_ptr);
        Expr *left_ptr = malloc(sizeof *left_ptr);

        if (left_ptr == NULL || right_ptr == NULL) {
            free(left_ptr);
            free(right_ptr);
            return 0;
        }

        *left_ptr = left;
        *right_ptr = right;

        Expr binary_expr = {.type=BIN_EXPR,
                            .expression.BinaryExpr.left=left_ptr, 
                            .expression.BinaryExpr.right=right_ptr, 
                            .expression.BinaryExpr.op=op.type,
                            };
        left = binary_expr;
        if (!ParserPeek(parser, &peek)) {return 0;}
    }

    *result = left;
    return 1;
    
}

static int ParserEquality(Parser *parser, Expr *result, ErrorArray *errorArray) {
    Expr left;
    
    if (!ParserComparison(parser, &left, errorArray)) {return 0;}

    Token peek;
    if (!ParserPeek(parser, &peek)) {return 0;}

    TokenType validTypes[] = {EQUAL_EQUAL, NOT_EQUAL};
    while (TypeComparisonAny(peek.type, validTypes, 2)) {
        Token op;
        Expr right;
        if (!ParserAdvance(parser, &op)) {return 0;}
        if (!ParserComparison(parser, &right, errorArray)) {return 0;}


        Expr *right_ptr = malloc(sizeof *right_ptr);
        Expr *left_ptr = malloc(sizeof *left_ptr);

        if (left_ptr == NULL || right_ptr == NULL) {
            free(left_ptr);
            free(right_ptr);
            return 0;
        }

        *left_ptr = left;
        *right_ptr = right;

        Expr binary_expr = {.type=BIN_EXPR,
                            .expression.BinaryExpr.left=left_ptr, 
                            .expression.BinaryExpr.right=right_ptr, 
                            .expression.BinaryExpr.op=op.type,
                            };
        left = binary_expr;
        if (!ParserPeek(parser, &peek)) {return 0;}
    }

    *result = left;
    return 1;
    
}

static int ParserComparison(Parser *parser, Expr *result, ErrorArray *errorArray) {
    Expr left;
    
    if (!ParserTerm(parser, &left, errorArray)) {return 0;}

    Token peek;
    if (!ParserPeek(parser, &peek)) {return 0;}

    TokenType validTypes[] = {GE, GREATER, LE, LESS};
    while (TypeComparisonAny(peek.type, validTypes, 4)) {
        Token op;
        Expr right;
        if (!ParserAdvance(parser, &op)) {return 0;}
        if (!ParserTerm(parser, &right, errorArray)) {return 0;}


        Expr *right_ptr = malloc(sizeof *right_ptr);
        Expr *left_ptr = malloc(sizeof *left_ptr);

        if (left_ptr == NULL || right_ptr == NULL) {
            free(left_ptr);
            free(right_ptr);
            return 0;
        }

        *left_ptr = left;
        *right_ptr = right;

        Expr binary_expr = {.type=BIN_EXPR,
                            .expression.BinaryExpr.left=left_ptr, 
                            .expression.BinaryExpr.right=right_ptr, 
                            .expression.BinaryExpr.op=op.type,
                            };
        left = binary_expr;
        if (!ParserPeek(parser, &peek)) {return 0;}
    }

    *result = left;
    return 1;
    
}

static int ParserTerm(Parser *parser, Expr *result, ErrorArray *errorArray) {
    Expr left;
    
    if (!ParserFactor(parser, &left, errorArray)) {return 0;}

    Token peek;
    if (!ParserPeek(parser, &peek)) {return 0;}

    TokenType validTypes[] = {PLUS, MINUS};
    while (TypeComparisonAny(peek.type, validTypes, 2)) {
        Token op;
        Expr right;
        if (!ParserAdvance(parser, &op)) {return 0;}
        if (!ParserFactor(parser, &right, errorArray)) {return 0;}


        Expr *right_ptr = malloc(sizeof *right_ptr);
        Expr *left_ptr = malloc(sizeof *left_ptr);

        if (left_ptr == NULL || right_ptr == NULL) {
            free(left_ptr);
            free(right_ptr);
            return 0;
        }

        *left_ptr = left;
        *right_ptr = right;

        Expr binary_expr = {.type=BIN_EXPR,
                            .expression.BinaryExpr.left=left_ptr, 
                            .expression.BinaryExpr.right=right_ptr, 
                            .expression.BinaryExpr.op=op.type,
                            };
        left = binary_expr;
        if (!ParserPeek(parser, &peek)) {return 0;}
    }

    *result = left;
    return 1;
    
}

static int ParserFactor(Parser *parser, Expr *result, ErrorArray *errorArray) {
    Expr left;
    
    if (!ParserUnary(parser, &left, errorArray)) {return 0;}

    Token peek;
    if (!ParserPeek(parser, &peek)) {return 0;}

    TokenType validTypes[] = {MULT, DIV};
    while (TypeComparisonAny(peek.type, validTypes, 2)) {
        Token op;
        Expr right;
        if (!ParserAdvance(parser, &op)) {return 0;}
        if (!ParserUnary(parser, &right, errorArray)) {return 0;}


        Expr *right_ptr = malloc(sizeof *right_ptr);
        Expr *left_ptr = malloc(sizeof *left_ptr);

        if (left_ptr == NULL || right_ptr == NULL) {
            free(left_ptr);
            free(right_ptr);
            return 0;
        }

        *left_ptr = left;
        *right_ptr = right;

        Expr binary_expr = {.type=BIN_EXPR,
                            .expression.BinaryExpr.left=left_ptr, 
                            .expression.BinaryExpr.right=right_ptr, 
                            .expression.BinaryExpr.op=op.type,
                            };
        left = binary_expr;
        if (!ParserPeek(parser, &peek)) {return 0;}
    }

    *result = left;
    return 1;
    
}

static int ParserUnary(Parser *parser, Expr *result, ErrorArray *errorArray) {
    Token peek;
    if (!ParserPeek(parser, &peek)) {return 0;}

    TokenType validTypes[] = {MINUS, NOT};
    if (TypeComparisonAny(peek.type, validTypes, 2)) {
        Token op;
        if (!ParserAdvance(parser, &op)) {return 0;}

        Expr *operand = malloc(sizeof(Expr));
        if (operand == NULL) {
            free(operand);
            return 0;
        }

        if (!ParserUnary(parser, operand, errorArray)) {
            free(operand);
            return 0;
        }
        Expr unaryExpr = {.type=UNARY_EXPR, .expression.UnaryExpr.op=op.type,
                          .expression.UnaryExpr.value=operand};
        *result = unaryExpr;
        return 1;
    }
    return ParserPrimary(parser, result, errorArray);
}

static int ParserExpression(Parser *parser, Expr *result, ErrorArray *errorArray) {
    return ParserOr(parser, result, errorArray);
}

/* STATEMENT MANAGEMENT*/

static int ParserVariableDeclaration(Parser *parser, Statement *result, ErrorArray *errorArray) {
    
    Token current;
    StatementDef *statement_def = malloc(sizeof(StatementDef));
    if (statement_def == NULL) {return 0;}
    Token peek;
    
    TypeExpr new;
    if (!ParserTypeExpr(parser, &new, errorArray)) {
        return 0;
    }

    statement_def->VariableDeclarationStatement.var_type = new;
    

    if (!(ParserPeek(parser, &peek))) { return 0; }
    if(!ParserConsume(parser, IDENTIFIER, &current)) {
        Error error;
        error.stage = PARSER_ERROR;
        error.type = UNEXPECTED_TOKEN;
        error.message = "Expected Identifier, got: ";
        error.line = parser->tokens->tokens[parser->pos].line;
        error.UnexpectedToken.offendingToken = peek;
        InsertIntoErrorArray(errorArray, error);
        free(statement_def);
        return 0;
    }
    statement_def->VariableDeclarationStatement.name = current.lexeme_start;
    statement_def->VariableDeclarationStatement.length = current.length;


    if(ParserConsume(parser, EQUAL, &current)) {
        
        Expr *value = malloc(sizeof(Expr));
        if (value == NULL) {
            return 0;
        }
        if (!ParserExpression(parser, value, errorArray)) {
            
            return 0;}

        statement_def->VariableDeclarationStatement.value = value;
    } else {
        statement_def->VariableDeclarationStatement.value = NULL;
    }
    
    if(!ParserConsume(parser, SEMICOLON, &current)) {
        Error error;
        error.stage = PARSER_ERROR;
        error.type = MISSING_DELIMITER;
        error.message = "Expected ;";
        error.line = parser->tokens->tokens[parser->pos].line;
        free(statement_def);
        InsertIntoErrorArray(errorArray, error);
        return 0;
    }

    result->line = current.line;
    result->statement = statement_def;
    result->type = VARIABLE_DECLARATION_STATEMENT;
    return 1;

}

static int ParserIfStatement(Parser *parser, Statement *result, ErrorArray *errorArray) {
    
    Token current;
    StatementDef *statement_def = malloc(sizeof(StatementDef));
    if (statement_def == NULL) {return 0;}
    statement_def->IfStatement.elsebody = NULL;
    if (!ParserConsume(parser, LPAREN, &current)) {
        Error error;
        error.stage = PARSER_ERROR;
        error.type = MISSING_DELIMITER;
        error.message = "Expected '('";
        error.line = parser->tokens->tokens[parser->pos].line;
        InsertIntoErrorArray(errorArray, error);
        return 0;
    }
    
    result->line = current.line;
    statement_def->IfStatement.expression = malloc(sizeof(Expr));
    if (statement_def->IfStatement.expression == NULL) {return 0;}
    if (!ParserExpression(parser, statement_def->IfStatement.expression, errorArray)) {
        free(statement_def->IfStatement.expression);
        free(statement_def);
        return 0;
    }
    if (!ParserConsume(parser, RPAREN, &current)) {
        Error error;
        error.stage = PARSER_ERROR;
        error.type = MISSING_DELIMITER;
        error.message = "Expected ')'";
        error.line = parser->tokens->tokens[parser->pos].line;
        InsertIntoErrorArray(errorArray, error);
        free(statement_def->IfStatement.expression);
        free(statement_def);
        return 0;
    }
    if (!ParserConsume(parser, LBRACE, &current)) {
        Error error;
        error.stage = PARSER_ERROR;
        error.type = MISSING_DELIMITER;
        error.message = "Expected '{'";
        error.line = parser->tokens->tokens[parser->pos].line;
        InsertIntoErrorArray(errorArray, error);
        free(statement_def->IfStatement.expression);
        free(statement_def);
        return 0;
    }
    statement_def->IfStatement.body = calloc(1, sizeof(StatementArray));
    if (statement_def->IfStatement.body == NULL) {
        free(statement_def->IfStatement.expression);
        free(statement_def);
        return 0;
    }
    while (!ParserConsume(parser, RBRACE, &current)) {
        if (current.type == EOF_TOKEN) {
            Error error;
            error.stage = PARSER_ERROR;
            error.type = MISSING_DELIMITER;
            error.message = "Expected '}'";
            error.line = parser->tokens->tokens[parser->pos].line;
            InsertIntoErrorArray(errorArray, error);
            free(statement_def->IfStatement.expression);
            free(statement_def);
            return 0;

        }
        Statement body_stmt;
        if (!ParserStatement(parser, &body_stmt, errorArray)) {
            free(statement_def->IfStatement.expression);
            free(statement_def->IfStatement.body);
            free(statement_def);
            return 0;
        }
        if (!InsertIntoStatementArray(statement_def->IfStatement.body, body_stmt)) {
            free(statement_def->IfStatement.expression);
            free(statement_def->IfStatement.body);
            free(statement_def);
            return 0;
        }
    }
    
    Token peek;
    if (!ParserPeek(parser, &peek)) { return 0;}
    
    switch (peek.type) {
        case ELF: {
            statement_def->IfStatement.elsebody = calloc(1, sizeof(StatementArray));
            if (statement_def->IfStatement.elsebody == NULL) {
                free(statement_def->IfStatement.expression);
                free(statement_def);
                return 0;
            }
            if (!ParserAdvance(parser, NULL)) {return 0;}
            Statement resulting_else;
            if (!ParserIfStatement(parser, &resulting_else, errorArray)) {
                return 0;
            }
            if (!InsertIntoStatementArray(statement_def->IfStatement.elsebody, resulting_else)) {
                free(statement_def->IfStatement.expression);
                free(statement_def->IfStatement.body);
                free(statement_def);
                return 0;
            }
            break;
        }
        case ELSE: {
            ParserAdvance(parser, NULL);
            if (!ParserConsume(parser, LBRACE, &current)) {
                Error error;
                error.stage = PARSER_ERROR;
                error.type = MISSING_DELIMITER;
                error.message = "Expected '{'";
                error.line = parser->tokens->tokens[parser->pos].line;
                InsertIntoErrorArray(errorArray, error);
                free(statement_def->IfStatement.expression);
                free(statement_def);
                return 0;
            }
            statement_def->IfStatement.elsebody = calloc(1, sizeof(StatementArray));
            if (statement_def->IfStatement.elsebody == NULL) {
                free(statement_def->IfStatement.expression);
                free(statement_def);
                return 0;
            }
            while (!ParserConsume(parser, RBRACE, &current)) {
                if (current.type == EOF_TOKEN) {
                    Error error;
                    error.stage = PARSER_ERROR;
                    error.type = MISSING_DELIMITER;
                    error.message = "Expected '}'";
                    error.line = parser->tokens->tokens[parser->pos].line;
                    InsertIntoErrorArray(errorArray, error);
                    free(statement_def->IfStatement.expression);
                    free(statement_def);
                    return 0;

                }
                Statement body_stmt;
                if (!ParserStatement(parser, &body_stmt, errorArray)) {
                    free(statement_def->IfStatement.expression);
                    free(statement_def->IfStatement.body);
                    free(statement_def);
                    return 0;
                }
                if (!InsertIntoStatementArray(statement_def->IfStatement.elsebody, body_stmt)) {
                    free(statement_def->IfStatement.expression);
                    free(statement_def->IfStatement.body);
                    free(statement_def);
                    return 0;
                }
            }
            break;
        }
    }
    result->type = IF_STATEMENT;
    result->statement = statement_def;
    return 1;
}

static int ParserWhileStatement(Parser *parser, Statement *result, ErrorArray *errorArray) {
    Token current;
    StatementDef *statement_def = malloc(sizeof(StatementDef));
    if (statement_def == NULL) {return 0;}
    if (!ParserConsume(parser, LPAREN, &current)) {
        Error error;
        error.stage = PARSER_ERROR;
        error.type = MISSING_DELIMITER;
        error.message = "Expected '('";
        error.line = parser->tokens->tokens[parser->pos].line;
        InsertIntoErrorArray(errorArray, error);
        return 0;
    }
    
    result->line = current.line;
    statement_def->WhileLoop.expression = malloc(sizeof(Expr));
    if (statement_def->WhileLoop.expression == NULL) {return 0;}
    if (!ParserExpression(parser, statement_def->WhileLoop.expression, errorArray)) {
        free(statement_def->WhileLoop.expression);
        free(statement_def);
        return 0;
    }
    if (!ParserConsume(parser, RPAREN, &current)) {
        Error error;
        error.stage = PARSER_ERROR;
        error.type = MISSING_DELIMITER;
        error.message = "Expected ')'";
        error.line = parser->tokens->tokens[parser->pos].line;
        InsertIntoErrorArray(errorArray, error);
        free(statement_def->WhileLoop.expression);
        free(statement_def);
        return 0;
    }
    if (!ParserConsume(parser, LBRACE, &current)) {
        Error error;
        error.stage = PARSER_ERROR;
        error.type = MISSING_DELIMITER;
        error.message = "Expected '{'";
        error.line = parser->tokens->tokens[parser->pos].line;
        InsertIntoErrorArray(errorArray, error);
        free(statement_def->WhileLoop.expression);
        free(statement_def);
        return 0;
    }
    statement_def->WhileLoop.body = calloc(1, sizeof(StatementArray));
    if (statement_def->WhileLoop.body == NULL) {
        free(statement_def->WhileLoop.expression);
        free(statement_def);
        return 0;
    }
    while (!ParserConsume(parser, RBRACE, &current)) {
        if (current.type == EOF_TOKEN) {
            Error error;
            error.stage = PARSER_ERROR;
            error.type = MISSING_DELIMITER;
            error.message = "Expected '}'";
            error.line = parser->tokens->tokens[parser->pos].line;
            InsertIntoErrorArray(errorArray, error);
            free(statement_def->WhileLoop.expression);
            free(statement_def);
            return 0;

        }
        Statement body_stmt;
        if (!ParserStatement(parser, &body_stmt, errorArray)) {
            free(statement_def->WhileLoop.expression);
            free(statement_def->WhileLoop.body);
            free(statement_def);
            return 0;
        }
        if (!InsertIntoStatementArray(statement_def->WhileLoop.body, body_stmt)) {
            free(statement_def->WhileLoop.expression);
            free(statement_def->WhileLoop.body);
            free(statement_def);
            return 0;
        }
    }
    result->type = WHILE_LOOP;
    result->statement = statement_def;
    return 1;
}

static int ParserVariableAssignment(Parser *parser, Statement *result, ErrorArray *errorArray) {
    Token current;
    ParserAdvance(parser, &current);
    result->line = current.line;
    StatementDef *statement_def = malloc(sizeof(StatementDef));
    if (statement_def == NULL) {
        return 0;
    }
    Token peek;
    if (!ParserPeek(parser, &peek)) {return 0;}
    if (peek.type != LBRACKET) {
        statement_def->VariableAssignmentStatement.name = current.lexeme_start;
        statement_def->VariableAssignmentStatement.length = current.length;
        if (!ParserConsume(parser, EQUAL, &current)) {
            Error error;
            error.stage = PARSER_ERROR;
            error.type = UNEXPECTED_TOKEN;
            error.message = "Expected '=', got: ";
            error.line = parser->tokens->tokens[parser->pos].line;
            error.UnexpectedToken.offendingToken = peek;
            InsertIntoErrorArray(errorArray, error);
            return 0;
        }
        statement_def->VariableAssignmentStatement.value = malloc(sizeof(Expr));
        if (statement_def->VariableAssignmentStatement.value == NULL) {
            free(statement_def);
            return 0;
        }
        if (!ParserExpression(parser, statement_def->VariableAssignmentStatement.value, errorArray)) {
            free(statement_def);
            return 0;
        }
        if (!ParserConsume(parser, SEMICOLON, &current)) {
            Error error;
            error.stage = PARSER_ERROR;
            error.type = MISSING_DELIMITER;
            error.message = "Expected ';'";
            error.line = parser->tokens->tokens[parser->pos].line;
            InsertIntoErrorArray(errorArray, error);
            return 0;
        }

        result->type = VARIABLE_ASSIGNMENT_STATEMENT;
        result->statement = statement_def;

        return 1;
    } else {
        ExprArray indexArray = {0};
        statement_def->ArrayAssignmentStatement.name = current.lexeme_start;
        statement_def->ArrayAssignmentStatement.length = current.length;
        ParserAdvance(parser, &current);
        if (!ParserPeek(parser, &peek)) {return 0;}

        while (true) {
            Expr temp;
            if (!ParserExpression(parser, &temp, errorArray)) {
                free(statement_def);
                return 0;
            }
            InsertIntoExpressionArray(&indexArray, temp);
            if (!ParserConsume(parser, RBRACKET, &current)) {
                Error error;
                error.stage = PARSER_ERROR;
                error.type = MISSING_DELIMITER;
                error.message = "Expected ']'";
                error.line = parser->tokens->tokens[parser->pos].line;
                InsertIntoErrorArray(errorArray, error);
                return 0;
            }
            if (!ParserPeek(parser, &peek)) {return 0;}
            if (peek.type != LBRACKET) {
                break;
            } else {
                ParserAdvance(parser, &current);
            }
        }
        statement_def->ArrayAssignmentStatement.indices = indexArray;
        if (!ParserConsume(parser, EQUAL, &current)) {
            Error error;
            error.stage = PARSER_ERROR;
            error.type = UNEXPECTED_TOKEN;
            error.message = "Expected '=', got: ";
            error.line = parser->tokens->tokens[parser->pos].line;
            error.UnexpectedToken.offendingToken = peek;
            InsertIntoErrorArray(errorArray, error);
            return 0;
        }
        statement_def->ArrayAssignmentStatement.value = malloc(sizeof(Expr));
        if (statement_def->ArrayAssignmentStatement.value == NULL) {
            free(statement_def);
            return 0;
        }
        if (!ParserExpression(parser, statement_def->ArrayAssignmentStatement.value, errorArray)) {
            free(statement_def);
            return 0;
        }
        if (!ParserConsume(parser, SEMICOLON, &current)) {
            Error error;
            error.stage = PARSER_ERROR;
            error.type = MISSING_DELIMITER;
            error.message = "Expected ';'";
            error.line = parser->tokens->tokens[parser->pos].line;
            InsertIntoErrorArray(errorArray, error);
            return 0;
        }
        result->type = ARRAY_ASSIGNMENT_STATEMENT;
        result->statement = statement_def;

        return 1;
        
    }
}

static int ParserFunctionDeclaration(Parser *parser, Statement *result, ErrorArray *errorArray) {
    
    Token current;
    Token peek;
    StatementDef *statement_def = malloc(sizeof(StatementDef));
    if (statement_def == NULL) {
        return 0;
    }
    TypeExpr new;
    if (!ParserTypeExpr(parser, &new, errorArray)) {return 0;}
    statement_def->FunctionDeclarationStatement.returnType = new;
    
    if(!ParserConsume(parser, IDENTIFIER, &current)) {
        Error error;
        error.stage = PARSER_ERROR;
        error.type = UNEXPECTED_TOKEN;
        error.message = "Expected Function Name, got: ";
        error.line = parser->tokens->tokens[parser->pos].line;
        error.UnexpectedToken.offendingToken = current;
        InsertIntoErrorArray(errorArray, error);
        free(statement_def);
        return 0;
    }
    statement_def->FunctionDeclarationStatement.name = current.lexeme_start;
    statement_def->FunctionDeclarationStatement.length = current.length;
    
    result->line = current.line;
    if (!ParserConsume(parser, LPAREN, &current)) {
        Error error;
        error.stage = PARSER_ERROR;
        error.type = MISSING_DELIMITER;
        error.message = "Expected '('";
        error.line = parser->tokens->tokens[parser->pos].line;
        InsertIntoErrorArray(errorArray, error);
        free(statement_def);
        return 0;
    }

    ParamArray paramArray = {0};
    if (!ParserPeek(parser, &peek)) {return 0;}
    if (!(peek.type == RPAREN)) {

        while (true) {
            Param tempParam;
            TypeExpr tempType;
            if (!ParserTypeExpr(parser, &tempType, errorArray)) {return 0;}
            if (!ParserConsume(parser, IDENTIFIER, &current)) {
                Error error;
                error.stage = PARSER_ERROR;
                error.type = UNEXPECTED_TOKEN;
                error.message = "Expected Param Name, got: ";
                error.line = parser->tokens->tokens[parser->pos].line;
                error.UnexpectedToken.offendingToken = current;
                InsertIntoErrorArray(errorArray, error);
                free(statement_def);
                return 0;
            }

            tempParam.name = current.lexeme_start;
            tempParam.length = current.length;
            tempParam.type = tempType;
            tempParam.defaultValue = NULL;
            if (!InsertIntoParamArray(&paramArray, tempParam)) {
                free(statement_def);
                return 0;
            }

            if(!ParserPeek(parser, &peek)) {
                return 0;
            }

            if (peek.type == RPAREN) {
                break;
            }
            if (peek.type == EOF_TOKEN) {
                Error error;
                error.stage = PARSER_ERROR;
                error.type = MISSING_DELIMITER;
                error.message = "Expected ')' ";
                error.line = parser->tokens->tokens[parser->pos].line;
                InsertIntoErrorArray(errorArray, error);
                free(statement_def);
                return 0;

            }
            if (!ParserConsume(parser, COMMA, &current)) {
                Error error;
                error.stage = PARSER_ERROR;
                error.type = MISSING_LIMITER;
                error.message = "Expected ',' ";
                error.line = parser->tokens->tokens[parser->pos].line;
                InsertIntoErrorArray(errorArray, error);
                free(statement_def);
                return 0;
            }

        }

    }
    
    statement_def->FunctionDeclarationStatement.ParamList = paramArray;
    if (!ParserConsume(parser, RPAREN, NULL)) {
        Error error;
        error.stage = PARSER_ERROR;
        error.type = MISSING_DELIMITER;
        error.message = "Expected ')' ";
        error.line = parser->tokens->tokens[parser->pos].line;
        InsertIntoErrorArray(errorArray, error);
        free(statement_def);
        return 0;

    }
    
    if (!ParserConsume(parser, LBRACE, &current)) {
        
        Error error;
        error.stage = PARSER_ERROR;
        error.type = MISSING_DELIMITER;
        error.message = "Expected '{'";
        error.line = parser->tokens->tokens[parser->pos].line;
        InsertIntoErrorArray(errorArray, error);
        free(statement_def);
        return 0;
    }


    
    statement_def->FunctionDeclarationStatement.body = calloc(1, sizeof(StatementArray));
    if (statement_def->FunctionDeclarationStatement.body == NULL) {
        free(statement_def);
        return 0;
    }
    while (!ParserConsume(parser, RBRACE, &current)) {
        if (current.type == EOF_TOKEN) {
            Error error;
            error.stage = PARSER_ERROR;
            error.type = MISSING_DELIMITER;
            error.message = "Expected '}'";
            error.line = parser->tokens->tokens[parser->pos].line;
            InsertIntoErrorArray(errorArray, error);
            free(statement_def);
            return 0;

        }
        
        Statement body_stmt;
        
        if (!ParserStatement(parser, &body_stmt, errorArray)) {
            
            free(statement_def);
            return 0;
        }
        if (!InsertIntoStatementArray(statement_def->FunctionDeclarationStatement.body, body_stmt)) {
            free(statement_def);
            return 0;
        }
    }
    result->type = FUNC_DECLARATION_STATEMENT;
    result->statement = statement_def;
    return 1;


}

static int ParserTypeExpr(Parser *parser, TypeExpr *result, ErrorArray *errorArray) {
    Token current;
    TokenType validTokens[] = {BOOL, CHAR, UNSIGNED_INT, SIGNED_INT, UNSIGNED_LONG, SIGNED_LONG, FLOAT, DOUBLE, VOID};
    if (!ParserAdvance(parser, &current)) {return 0;}

    if (!(TypeComparisonAny(current.type, validTokens, 9))) {
        Error error;
        error.stage = PARSER_ERROR;
        error.type = UNEXPECTED_TOKEN;
        error.message = "Expected Type,  got: ";
        error.line = parser->tokens->tokens[parser->pos].line;
        error.UnexpectedToken.offendingToken = current;
        InsertIntoErrorArray(errorArray, error);
        return 0;
    }
    Token peek;
    TokenType declaredType = current.type;

    // Type Creation. Primitive Datatypes should have dimensions be 0.
    TypeExpr new;
    ExprArray array = {0};

    if (!(ParserPeek(parser, &peek))) { return 0; }
    while (peek.type == LBRACKET) {
        ParserAdvance(parser, &current);

        Expr dimension;

        if (!ParserExpression(parser, &dimension, errorArray)) {
            return 0;
        }

        if(!ParserConsume(parser, RBRACKET, &current)) {
            Error error;
            error.stage = PARSER_ERROR;
            error.type = MISSING_DELIMITER;
            error.message = "Expected ']'";
            error.line = parser->tokens->tokens[parser->pos].line;
            InsertIntoErrorArray(errorArray, error);
            return 0;
        }

        if (!InsertIntoExpressionArray(&array, dimension)) {
            return 0;
        }

        if (!(ParserPeek(parser, &peek))) { 
            return 0; 
        }

    }
    new.baseType = declaredType;
    new.dimensions = array;
    *result = new;
    return 1;
}

static int ParserStatement(Parser *parser, Statement *result, ErrorArray *errorArray) {
    Token peeked;
    if (!ParserPeek(parser, &peeked)) {
        return 0;
    }
    TokenType validTokens[] = {BOOL, CHAR, UNSIGNED_INT, SIGNED_INT, UNSIGNED_LONG, SIGNED_LONG, FLOAT, DOUBLE};


    if (TypeComparisonAny(peeked.type, validTokens, 8)) {
        return ParserVariableDeclaration(parser, result, errorArray);
    }
    switch (peeked.type) {
        case IF: {
            if (!ParserAdvance(parser, NULL)) {return 0;}
            return ParserIfStatement(parser, result, errorArray);

        }
        case WHILE: {
            if (!ParserAdvance(parser, NULL)) {return 0;}
            return ParserWhileStatement(parser, result, errorArray);
        }
        case PRINT: {
            Token current;
            StatementDef *statement_def = malloc(sizeof(StatementDef));
            ParserAdvance(parser, &current);
            if (!ParserConsume(parser, LPAREN, &current)) {
                Error error;
                error.stage = PARSER_ERROR;
                error.type = MISSING_DELIMITER;
                error.message = "Expected '('";
                error.line = parser->tokens->tokens[parser->pos].line;
                InsertIntoErrorArray(errorArray, error);
                return 0;
            }
            statement_def->PrintStatement.expression = malloc(sizeof(Expr));
            if (!ParserExpression(parser, statement_def->PrintStatement.expression, errorArray)) {
                return 0;
            }
            if (!ParserConsume(parser, RPAREN, &current)) {
                Error error;
                error.stage = PARSER_ERROR;
                error.type = MISSING_DELIMITER;
                error.message = "Expected ')'";
                error.line = parser->tokens->tokens[parser->pos].line;
                InsertIntoErrorArray(errorArray, error);
                return 0;
            }
            if (!ParserConsume(parser, SEMICOLON, &current)) {
                Error error;
                error.stage = PARSER_ERROR;
                error.type = MISSING_DELIMITER;
                error.message = "Expected ';'";
                error.line = parser->tokens->tokens[parser->pos].line;
                InsertIntoErrorArray(errorArray, error);
                return 0;
            }
            result->type = PRINT_STATEMENT; // Placeholder for print statement type
            result->line = current.line;
            result->statement = statement_def;
            return 1;
        }
        case IDENTIFIER: {
            parser->pos++;
            if (!ParserPeek(parser, &peeked)) {
                return 0;
            }
            parser->pos--;
            if (peeked.type != LPAREN) {
                return ParserVariableAssignment(parser, result, errorArray);
            } else {
                return ParserFunctionCall(parser, result, errorArray);
            }

        }
        case FN: {
            if (!ParserAdvance(parser, NULL)) {return 0;}
            return ParserFunctionDeclaration(parser, result, errorArray);
        }
        case RETURN: {
            Token current;
            StatementDef *statement_def = malloc(sizeof(StatementDef));
            if (statement_def == NULL) {return 0;}
            if (!ParserAdvance(parser, &current)) {return 0;}
            Token peek;
            if (!ParserPeek(parser, &peek)) {return 0;}
            if (peek.type != SEMICOLON) {
                statement_def->ReturnStatement.expression= malloc(sizeof(Expr));
                if (!ParserExpression(parser, statement_def->ReturnStatement.expression, errorArray)) {
                    free(statement_def->ReturnStatement.expression);
                    free(statement_def);
                    return 0;
                }  
            } else {
                statement_def->ReturnStatement.expression = NULL;
            }

            if (!ParserConsume(parser, SEMICOLON, &current)) {
                Error error;
                error.stage = PARSER_ERROR;
                error.type = MISSING_DELIMITER;
                error.message = "Expected ';'";
                error.line = parser->tokens->tokens[parser->pos].line;
                InsertIntoErrorArray(errorArray, error);
                free(statement_def);
                return 0;
            }
            
            result->type = RETURN_STATEMENT; // Placeholder for return statement type
            result->line = current.line;
            result->statement = statement_def;
            return 1;
        }
        default: {
            Error error;
            error.stage = PARSER_ERROR;
            error.type = INVALID_STATEMENT;
            error.message = "Invalid Statement.";
            error.line = parser->tokens->tokens[parser->pos].line;
            InsertIntoErrorArray(errorArray, error);
            return 0;
        }
    }
}

static int ParserFunctionCall(Parser *parser, Statement *result, ErrorArray *errorArray) {
    StatementDef *statement_def = malloc(sizeof(StatementDef)); 
    Expr *temp = malloc(sizeof(Expr));
    result->line = parser->tokens->tokens[parser->pos].line;
    if(!ParserExpression(parser, temp, errorArray)) {
        return 0;
    }
    if (!ParserConsume(parser, SEMICOLON, NULL)) {
        Error error;
        error.stage = PARSER_ERROR;
        error.type = MISSING_DELIMITER;
        error.message = "Expected ';'";
        error.line = parser->tokens->tokens[parser->pos].line;
        InsertIntoErrorArray(errorArray, error);
        free(statement_def);
        return 0;
    }
    statement_def->ExpressionStatement.expression = temp;

    result->statement = statement_def;
    result->type = EXPRESSION_CALL;
    return 1;
}



ErrorArray ParserRun(TokenArray *tokenStream, ASTArray *resultingAST) {
    ErrorArray errorArray = {0};
    Parser parser;
    parser.tokens = tokenStream;
    parser.pos = 0;
    ASTArray astArray = {0};
    while (parser.tokens->tokens[parser.pos].type != EOF_TOKEN) {
        Token before = parser.tokens->tokens[parser.pos];

        Statement temp;
        if (!ParserStatement(&parser, &temp, &errorArray)) {
            Token failed = parser.tokens->tokens[parser.pos];

            while (parser.tokens->tokens[parser.pos].type != SEMICOLON && parser.tokens->tokens[parser.pos].type != EOF_TOKEN) {
                if (parser.tokens->tokens[parser.pos].type == SEMICOLON) {
                    ParserAdvance(&parser, NULL);
                }
            }
        } else {
            

            InsertIntoASTArray(&astArray, temp);

        }
    }

    *resultingAST = astArray;

    return errorArray;
}
